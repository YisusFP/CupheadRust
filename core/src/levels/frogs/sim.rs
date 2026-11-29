// FrogsLevel.cs (director) + FrogsLevelShort/Tall: orquesta los patrones de Ribby & Croaks.
// Fases implementadas: Main y Roll (Normal). La fase final (Morph) se agrega aparte.
use super::anim::*;
use super::consts::*;
use super::firefly::Firefly;
use super::morph::*;
use super::rand::*;
use super::sched::Sched;
use super::short::*;
use super::tall::*;
use crate::math::{cosf, sinf};

pub const TA_MORPH: u8 = 11;
pub const TA_MORPH_CONTINUE: u8 = 12;

pub const MAX_FIREBALLS: usize = 16;
pub const MAX_CLAPS: usize = 8;
pub const MAX_FIREFLIES: usize = 10;

#[derive(Clone, Copy, Default, Debug)]
pub struct Fireball {
    pub alive: bool,
    pub parry: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
}

#[derive(Clone, Copy, Default, Debug)]
pub struct ClapBullet {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub bounced: u8,
}

#[derive(Clone, Copy, Debug)]
pub struct ShortFrog {
    pub sched: Sched,
    pub x: f32,
    pub y: f32,
    pub facing_right: bool, // scale -1 tras rodar
    pub hidden: bool,
    pub anim: u8,
    pub anim_seq: u8, // sube en cada Play()/SetTrigger: reinicia el clip aunque sea el mismo
    pub anim_t: f32,  // segundos desde que se pidio `anim`
    pub rolling: bool,
    roll_t0: f32,
    roll_dur: f32,
    roll_x0: f32,
    roll_x1: f32,
}

impl ShortFrog {
    pub fn set_anim(&mut self, a: u8) {
        self.anim = a;
        self.anim_seq = self.anim_seq.wrapping_add(1);
        self.anim_t = 0.0;
    }
}

#[derive(Clone, Copy, Debug)]
pub struct TallFrog {
    pub sched: Sched,
    pub x: f32,
    pub anim: u8,
    pub anim_seq: u8,
    pub anim_t: f32,
    pub fan_t_end: f32,
    pub fan_on: bool,
    pub first_fan: bool,
    move_t0: f32,
    move_dur: f32,
    move_dx: f32,
    move_x0: f32,
}

impl TallFrog {
    pub fn set_anim(&mut self, a: u8) {
        self.anim = a;
        self.anim_seq = self.anim_seq.wrapping_add(1);
        self.anim_t = 0.0;
    }
}

#[derive(Clone, Copy, Debug)]
pub struct FrogsSim {
    pub rng: u32,
    pub hp: f32,
    pub state: State,
    pub short: ShortFrog,
    pub tall: TallFrog,
    pub fireballs: [Fireball; MAX_FIREBALLS],
    pub claps: [ClapBullet; MAX_CLAPS],
    pub fireflies: [Firefly; MAX_FIREFLIES],
    pub fan_force: f32,
    pub morphed: Morphed,
    pub demon_alive: bool, // FrogsLevelDemonTrigger todavia sin golpear
    pub tall_hidden: bool,
    pub shake: f32,      // StartShake: temblor continuo (0 = EndShake)
    pub shake_once: f32, // Shake(x, 0.6) de un solo golpe; game.rs lo consume
    pub morph_stage: u8, // 0 no, 1 espera ranas, 2 transformando, 3 maquina activa
    morph_t: f32,
    morph_roll_x0: f32,
    morph_roll_y0: f32,
    morph_tall_x0: f32,
    pub final_form: bool,
    pub time: f32,
    pat_idx: usize,
    cur_short: bool, // el patron en curso usa la rana baja
    cur_tall: bool,
    roll_stage: u8, // 0 espera ranas, 1 rodando, 2 patron de roll
    fan_gap: f32,   // espera antes del siguiente abanico en Roll (-1 = sin esperar)
}

impl FrogsSim {
    pub fn new(seed: u32) -> Self {
        let mut rng = seed;
        let pat_idx = rand_int(&mut rng, 0, state_patterns(State::Main).len() as i32) as usize;
        FrogsSim {
            rng,
            hp: FROGS_HP,
            state: State::Main,
            short: ShortFrog {
                sched: Sched::new(),
                x: SHORT_POS.0,
                y: SHORT_POS.1,
                facing_right: false,
                hidden: false,
                anim: SA_INTRO_INIT,
                anim_seq: 0,
                anim_t: 0.0,
                rolling: false,
                roll_t0: 0.0,
                roll_dur: 1.0,
                roll_x0: 0.0,
                roll_x1: 0.0,
            },
            tall: TallFrog {
                sched: Sched::new(),
                x: TALL_POS.0,
                anim: TA_INTRO_INIT,
                anim_seq: 0,
                anim_t: 0.0,
                fan_t_end: 0.0,
                fan_on: false,
                first_fan: true,
                move_t0: 0.0,
                move_dur: 0.5,
                move_dx: 0.0,
                move_x0: 0.0,
            },
            fireballs: [Fireball::default(); MAX_FIREBALLS],
            claps: [ClapBullet::default(); MAX_CLAPS],
            fireflies: [Firefly::default(); MAX_FIREFLIES],
            fan_force: 0.0,
            morphed: Morphed::new(),
            demon_alive: true,
            tall_hidden: false,
            shake: 0.0,
            shake_once: 0.0,
            morph_stage: 0,
            morph_t: 0.0,
            morph_roll_x0: 0.0,
            morph_roll_y0: 0.0,
            morph_tall_x0: 0.0,
            final_form: false,
            time: 0.0,
            pat_idx,
            cur_short: false,
            cur_tall: false,
            roll_stage: 0,
            fan_gap: -1.0,
        }
    }

    pub fn short_ready(&self) -> bool {
        !self.short.sched.running()
    }
    pub fn tall_ready(&self) -> bool {
        !self.tall.sched.running()
    }

    /// FrogsLevelShort/Tall.OnDamageTaken
    pub fn damage_short(&mut self, d: f32) {
        if !self.final_form {
            self.hp -= d;
        }
    }
    pub fn damage_tall(&mut self, d: f32) {
        if !self.final_form && self.state != State::Main {
            self.hp -= d;
        }
    }

    /// Dano a la maquina de la fase final (solo cuando esta abierta al ataque).
    pub fn damage_morphed(&mut self, d: f32) {
        if self.morphed.damageable {
            self.hp -= d;
        }
    }

    /// Un disparo toco el DEMONTRIGGER: la maquina usara el patron del demonio.
    pub fn hit_demon_trigger(&mut self) {
        if self.demon_alive && self.state != State::Morph {
            self.demon_alive = false;
        }
    }

    pub fn demon_triggered(&self) -> bool {
        !self.demon_alive
    }

    fn short_world(&self, lx: f32, ly: f32) -> (f32, f32) {
        let s = if self.short.facing_right { -1.0 } else { 1.0 };
        (self.short.x + lx * s, self.short.y + ly)
    }

    fn start_rage(&mut self) {
        let w = short_idle_wait(self.short.anim, self.short.anim_t);
        build_rage(&mut self.short.sched, &mut self.rng, w);
    }
    fn start_clap(&mut self) {
        let w = short_idle_wait(self.short.anim, self.short.anim_t);
        build_clap(&mut self.short.sched, &mut self.rng, w);
    }
    fn start_roll(&mut self) {
        let x = self.short.x;
        let w = short_idle_wait(self.short.anim, self.short.anim_t);
        build_roll(&mut self.short.sched, x, w);
        self.short.roll_x0 = x;
    }
    fn start_fan(&mut self) {
        let first = self.tall.first_fan;
        self.tall.first_fan = false;
        self.tall.fan_t_end = build_fan(&mut self.tall.sched, &mut self.rng, first);
        self.tall.fan_on = true;
    }
    fn start_fireflies(&mut self) {
        let w = tall_idle_wait(self.tall.anim, self.tall.anim_t);
        build_fireflies(&mut self.tall.sched, &mut self.rng, w);
    }

    fn spawn_fireball(&mut self, root: usize, parry: bool) {
        let (x, y) = self.short_world(RAGE_ROOTS[root].0, RAGE_ROOTS[root].1);
        let dir = if self.short.facing_right { 1.0 } else { -1.0 };
        if let Some(f) = self.fireballs.iter_mut().find(|f| !f.alive) {
            *f = Fireball { alive: true, parry, x, y, vx: SHORT_RAGE.shot_speed * dir };
        }
    }

    fn spawn_clap(&mut self, angle_deg: f32, down: bool) {
        let (x, y) = self.short_world(CLAP_ROOT.0, CLAP_ROOT.1);
        let a = angle_deg * 0.017_453_292;
        let (vx, vy) = (cosf(a) * SHORT_CLAP.bullet_speed, sinf(a) * SHORT_CLAP.bullet_speed);
        let x_dir = if self.short.facing_right { vx } else { -vx };
        if let Some(c) = self.claps.iter_mut().find(|c| !c.alive) {
            *c = ClapBullet { alive: true, x, y, vx: x_dir, vy: if down { -vy } else { vy }, bounced: 0 };
        }
    }

    fn spawn_firefly(&mut self, root: usize) {
        let (rx, ry) = (self.tall.x + FIREFLY_ROOTS[root].0, TALL_POS.1 + FIREFLY_ROOTS[root].1);
        let sx = if rand_bool(&mut self.rng) { 1.0 } else { -1.0 };
        let sy = if rand_bool(&mut self.rng) { 1.0 } else { -1.0 };
        let (vx, vy) = (rand01(&mut self.rng) * sx, rand01(&mut self.rng) * sy);
        let l = crate::math::sqrtf(vx * vx + vy * vy).max(0.0001);
        let r = FIREFLY_ROOT_RADIUS * rand01(&mut self.rng);
        let (tx, ty) = (rx + vx / l * r, ry + vy / l * r);
        let (px, py) = (self.tall.x + SPIT_ROOT.0, TALL_POS.1 + SPIT_ROOT.1);
        if let Some(f) = self.fireflies.iter_mut().find(|f| !f.alive) {
            *f = Firefly::spawn(px, py, tx, ty);
        }
    }

    fn step_short(&mut self, dt: f32) {
        self.short.sched.advance(dt);
        while let Some(e) = self.short.sched.pop_due() {
            match e.kind {
                K_ANIM => {
                    self.short.set_anim(e.a as u8);
                    self.short.anim_t = self.short.sched.t - e.t;
                }
                K_SHAKE => self.shake = e.a,
                K_FIREBALL => self.spawn_fireball(e.a as usize, e.b > 0.5),
                K_CLAP => self.spawn_clap(e.a, e.b > 0.5),
                K_HIDE => {
                    self.short.hidden = true;
                    self.short.rolling = false;
                }
                K_FLIP_RIGHT => {
                    self.short.hidden = false;
                    self.short.facing_right = true;
                    self.short.x = e.b;
                }
                K_ROLL_MOVE => {
                    self.short.rolling = true;
                    self.short.roll_t0 = e.t;
                    self.short.roll_dur = e.a;
                    self.short.roll_x1 = e.b;
                }
                _ => {}
            }
        }
        if self.short.rolling {
            let v = ((self.short.sched.t - self.short.roll_t0) / self.short.roll_dur).clamp(0.0, 1.0);
            let e = 1.0 - cosf(v * core::f32::consts::FRAC_PI_2); // easeInSine
            self.short.x = self.short.roll_x0 + (self.short.roll_x1 - self.short.roll_x0) * e;
        }
    }

    fn step_tall(&mut self, dt: f32) {
        self.tall.sched.advance(dt);
        while let Some(e) = self.tall.sched.pop_due() {
            match e.kind {
                K_T_ANIM => {
                    self.tall.set_anim(e.a as u8);
                    self.tall.anim_t = self.tall.sched.t - e.t;
                }
                K_T_FIREFLY => self.spawn_firefly(e.a as usize),
                K_T_MOVE_X => {
                    self.tall.move_t0 = e.t;
                    self.tall.move_dx = e.a;
                    self.tall.move_dur = e.b;
                    self.tall.move_x0 = self.tall.x;
                }
                _ => {}
            }
        }
        if self.tall.move_dx != 0.0 {
            let v = ((self.tall.sched.t - self.tall.move_t0) / self.tall.move_dur).clamp(0.0, 1.0);
            self.tall.x = self.tall.move_x0 + self.tall.move_dx * (1.0 - cosf(v * core::f32::consts::FRAC_PI_2));
            if v >= 1.0 {
                self.tall.move_dx = 0.0;
            }
        }
        self.fan_force = if self.tall.fan_on { fan_force(self.tall.sched.t, self.tall.fan_t_end) } else { 0.0 };
        if self.tall.fan_on && !self.tall.sched.running() && self.tall.sched.t > self.tall.fan_t_end + FAN_DECEL_TIME {
            self.tall.fan_on = false;
        }
    }

    fn step_bullets(&mut self, dt: f32, px: f32, py: f32) {
        for f in self.fireballs.iter_mut().filter(|f| f.alive) {
            f.x += f.vx * dt;
            if f.x.abs() > 900.0 {
                f.alive = false;
            }
        }
        for c in self.claps.iter_mut().filter(|c| c.alive) {
            c.x += c.vx * dt;
            c.y += c.vy * dt;
            if (c.vy > 0.0 && c.y >= CEILING_Y) || (c.vy < 0.0 && c.y <= GROUND_Y) {
                c.vy = -c.vy;
                c.bounced += 1;
            }
            if c.x > 740.0 || c.x < -1000.0 {
                c.alive = false;
            }
        }
        for f in self.fireflies.iter_mut().filter(|f| f.alive) {
            f.step(dt, px, py);
            if f.collidable() && (f.y <= GROUND_Y || f.y >= CEILING_Y) {
                f.kill();
            }
        }
    }

    /// Avanza un paso. (px, py) = centro del jugador mas cercano.
    pub fn step(&mut self, dt: f32, px: f32, py: f32) {
        self.time += dt;
        self.short.anim_t += dt;
        self.tall.anim_t += dt;
        self.step_short(dt);
        self.step_tall(dt);
        self.step_bullets(dt, px, py);
        self.update_state();
        self.direct(dt);
        self.step_morph(dt, px, py);
        self.morphed.step(dt, px, py, &mut self.rng, self.hp);
    }

    fn update_state(&mut self) {
        let frac = self.hp / FROGS_HP;
        let next = match self.state {
            State::Main if frac <= ROLL_TRIGGER => Some(State::Roll),
            State::Roll if frac <= MORPH_TRIGGER => Some(State::Morph),
            _ => None,
        };
        if let Some(n) = next {
            self.state = n;
            self.cur_short = false;
            self.cur_tall = false;
            self.pat_idx = 0;
            self.roll_stage = 0;
            self.fan_gap = -1.0;
            if n == State::Morph {
                self.final_form = true;
            }
        }
    }

    fn direct(&mut self, dt: f32) {
        match self.state {
            State::Main => {
                if self.cur_short && self.short_ready() {
                    self.cur_short = false;
                }
                if self.cur_tall && self.tall_ready() {
                    self.cur_tall = false;
                }
                if !self.cur_short && !self.cur_tall && self.short_ready() && self.tall_ready() {
                    let pats = state_patterns(State::Main);
                    self.pat_idx = (self.pat_idx + 1) % pats.len();
                    match pats[self.pat_idx] {
                        Pattern::ShortRage => {
                            self.start_rage();
                            self.cur_short = true;
                        }
                        _ => {
                            self.start_fireflies();
                            self.cur_tall = true;
                        }
                    }
                }
            }
            State::Roll => self.direct_roll(dt),
            State::Morph => {}
        }
    }

    fn step_morph(&mut self, dt: f32, _px: f32, _py: f32) {
        if self.state != State::Morph {
            return;
        }
        if self.morph_stage == 0 {
            self.morph_stage = 1;
        }
        if self.morph_stage == 1 {
            // waitForFrogs_cr: ambas ranas libres
            if self.short_ready() && self.tall_ready() {
                self.morph_stage = 2;
                self.morph_t = 0.0;
                self.short.sched.clear();
                self.tall.sched.clear();
                self.tall.fan_on = false;
                self.fan_force = 0.0;
                self.short.rolling = false;
                self.short.set_anim(SA_IDLE);
                self.tall.set_anim(TA_MORPH);
                self.morph_roll_x0 = self.short.x;
                self.morph_roll_y0 = self.short.y;
                self.morph_tall_x0 = self.tall.x;
            }
            return;
        }
        if self.morph_stage != 2 {
            return;
        }
        let t0 = self.morph_t;
        self.morph_t += dt;
        let t = self.morph_t;
        // morphRoll_cr: Play("Idle") + OnRoll (sale de Idle al final de su vuelta), espera a que termine Roll y 1.5 s
        let idle_len = short_idle_wait(SA_IDLE, 0.0);
        if t0 < idle_len && t >= idle_len {
            self.short.set_anim(SA_ROLL_START);
        }
        let roll_go = idle_len + D_ROLL_START + 1.5;
        if t0 < roll_go && t >= roll_go {
            self.short.set_anim(SA_ROLLING_START);
        }
        if t0 < roll_go && t >= roll_go {
            self.shake = 4.0;
        }
        if t >= roll_go {
            let v = ((t - roll_go) / 1.0).clamp(0.0, 1.0);
            let end = (self.tall.x + SHORT_MORPH_ROOT.0, TALL_POS.1 + SHORT_MORPH_ROOT.1);
            self.short.x = self.morph_roll_x0 + (end.0 - self.morph_roll_x0) * v;
            self.short.y = self.morph_roll_y0 + (end.1 - self.morph_roll_y0) * v;
        }
        let cont = roll_go + 1.0; // la rana baja llega y la alta continua
        if t0 < cont && t >= cont {
            self.short.hidden = true;
            self.shake = 0.0;
            self.tall.set_anim(TA_MORPH_CONTINUE);
        }
        if t >= cont {
            let v = ((t - cont) / 1.0).clamp(0.0, 1.0);
            let e = 0.5 - 0.5 * cosf(v * core::f32::consts::PI); // easeInOutSine
            self.tall.x = self.morph_tall_x0 + (TALL_MORPH_END.0 - self.morph_tall_x0) * e;
        }
        let enable_at = cont + D_MORPH_END;
        if t0 < enable_at && t >= enable_at {
            let demon = !self.demon_alive;
            self.tall_hidden = true;
            self.shake_once = 20.0; // CupheadLevelCamera.Shake(20, 0.6)
            self.morph_stage = 3;
            self.morphed.enable(demon, &mut self.rng);
        }
    }

    fn direct_roll(&mut self, dt: f32) {
        match self.roll_stage {
            0 => {
                if self.short_ready() && self.tall_ready() {
                    self.start_roll();
                    self.roll_stage = 1;
                }
            }
            1 => {
                if self.short_ready() {
                    self.roll_stage = 2;
                    self.fan_gap = 1.0; // rollFan_cr: espera 1 s tras terminar el roll
                }
            }
            _ => {
                if self.short_ready() {
                    self.start_clap(); // unico patron de Roll (Normal): ShortClap
                }
                if self.tall_ready() {
                    if self.fan_gap > 0.0 {
                        self.fan_gap -= dt;
                    } else {
                        self.start_fan();
                        self.fan_gap = TALL_FAN.hesitate as f32;
                    }
                }
            }
        }
    }
}
