// FrogsLevel.cs (director) + FrogsLevelShort/Tall: orquesta los patrones de Ribby & Croaks.
// Fases implementadas: Main y Roll (Normal). La fase final (Morph) se agrega aparte.
use super::consts::*;
use super::firefly::Firefly;
use super::rand::*;
use super::sched::Sched;
use super::short::*;
use super::tall::*;
use crate::math::{cosf, sinf};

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
    pub rolling: bool,
    roll_t0: f32,
    roll_dur: f32,
    roll_x0: f32,
    roll_x1: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct TallFrog {
    pub sched: Sched,
    pub x: f32,
    pub anim: u8,
    pub fan_t_end: f32,
    pub fan_on: bool,
    pub first_fan: bool,
    move_t0: f32,
    move_dur: f32,
    move_dx: f32,
    move_x0: f32,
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
    pub final_form: bool,
    pub time: f32,
    pat_idx: usize,
    cur_short: bool, // el patron en curso usa la rana baja
    cur_tall: bool,
    roll_stage: u8, // 0 espera ranas, 1 rodando, 2 patron de roll
    fan_gap: f32, // espera antes del siguiente abanico en Roll (-1 = sin esperar)
}

impl FrogsSim {
    pub fn new(seed: u32) -> Self {
        let mut rng = seed;
        let pat_idx = rand_int(&mut rng, 0, state_patterns(State::Main).len() as i32) as usize;
        FrogsSim {
            rng,
            hp: FROGS_HP,
            state: State::Main,
            short: ShortFrog { sched: Sched::new(), x: SHORT_POS.0, y: SHORT_POS.1, facing_right: false, hidden: false, anim: SA_IDLE, rolling: false, roll_t0: 0.0, roll_dur: 1.0, roll_x0: 0.0, roll_x1: 0.0 },
            tall: TallFrog { sched: Sched::new(), x: TALL_POS.0, anim: TA_IDLE, fan_t_end: 0.0, fan_on: false, first_fan: true, move_t0: 0.0, move_dur: 0.5, move_dx: 0.0, move_x0: 0.0 },
            fireballs: [Fireball::default(); MAX_FIREBALLS],
            claps: [ClapBullet::default(); MAX_CLAPS],
            fireflies: [Firefly::default(); MAX_FIREFLIES],
            fan_force: 0.0,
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

    fn short_world(&self, lx: f32, ly: f32) -> (f32, f32) {
        let s = if self.short.facing_right { -1.0 } else { 1.0 };
        (self.short.x + lx * s, self.short.y + ly)
    }

    fn start_rage(&mut self) {
        build_rage(&mut self.short.sched, &mut self.rng);
    }
    fn start_clap(&mut self) {
        build_clap(&mut self.short.sched, &mut self.rng);
    }
    fn start_roll(&mut self) {
        let x = self.short.x;
        build_roll(&mut self.short.sched, x);
        self.short.roll_x0 = x;
    }
    fn start_fan(&mut self) {
        let first = self.tall.first_fan;
        self.tall.first_fan = false;
        self.tall.fan_t_end = build_fan(&mut self.tall.sched, &mut self.rng, first);
        self.tall.fan_on = true;
    }
    fn start_fireflies(&mut self) {
        build_fireflies(&mut self.tall.sched, &mut self.rng);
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
                K_ANIM => self.short.anim = e.a as u8,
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
            let e = 1.0 - cosf(v * 1.570_796_3); // easeInSine
            self.short.x = self.short.roll_x0 + (self.short.roll_x1 - self.short.roll_x0) * e;
        }
    }

    fn step_tall(&mut self, dt: f32) {
        self.tall.sched.advance(dt);
        while let Some(e) = self.tall.sched.pop_due() {
            match e.kind {
                K_T_ANIM => self.tall.anim = e.a as u8,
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
            self.tall.x = self.tall.move_x0 + self.tall.move_dx * (1.0 - cosf(v * 1.570_796_3));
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
            if c.vy > 0.0 && c.y >= CEILING_Y {
                c.vy = -c.vy;
                c.bounced += 1;
            } else if c.vy < 0.0 && c.y <= GROUND_Y {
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
        self.step_short(dt);
        self.step_tall(dt);
        self.step_bullets(dt, px, py);
        self.update_state();
        self.direct(dt);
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

#[cfg(test)]
mod tests {
    use super::*;

    fn run(sim: &mut FrogsSim, secs: f32) {
        let mut t = 0.0;
        while t < secs {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            t += 1.0 / 60.0;
        }
    }

    #[test]
    fn main_phase_alternates_rage_and_fireflies() {
        let mut sim = FrogsSim::new(42);
        let mut saw_fireball = false;
        let mut saw_firefly = false;
        for _ in 0..(60 * 60) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            saw_fireball |= sim.fireballs.iter().any(|f| f.alive);
            saw_firefly |= sim.fireflies.iter().any(|f| f.alive);
        }
        assert!(saw_fireball && saw_firefly);
    }

    #[test]
    fn only_short_takes_damage_in_main() {
        let mut sim = FrogsSim::new(1);
        sim.damage_tall(10.0);
        assert_eq!(sim.hp, FROGS_HP);
        sim.damage_short(10.0);
        assert_eq!(sim.hp, FROGS_HP - 10.0);
    }

    #[test]
    fn roll_phase_starts_at_76_percent_and_short_rolls_across_screen() {
        let mut sim = FrogsSim::new(9);
        sim.damage_short(FROGS_HP * 0.25);
        sim.step(1.0 / 60.0, 0.0, 0.0);
        assert_eq!(sim.state, State::Roll);
        let mut min_x = sim.short.x;
        let mut flipped = false;
        for _ in 0..(60 * 40) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            min_x = min_x.min(sim.short.x);
            flipped |= sim.short.facing_right;
        }
        assert!(min_x < -700.0, "rodo hasta -783: {}", min_x);
        assert!(flipped);
        sim.damage_tall(1.0); // en Roll el alto tambien recibe dano
        assert!(sim.hp < FROGS_HP * 0.76);
    }

    #[test]
    fn fan_pushes_player_left_during_roll_phase() {
        let mut sim = FrogsSim::new(5);
        sim.damage_short(FROGS_HP * 0.25);
        let mut min_force: f32 = 0.0;
        for _ in 0..(60 * 60) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            min_force = min_force.min(sim.fan_force);
        }
        assert!((min_force - TALL_FAN.power).abs() < 1.0);
    }

    #[test]
    fn clap_bullets_bounce_off_ground_and_ceiling() {
        let mut sim = FrogsSim::new(3);
        sim.damage_short(FROGS_HP * 0.25);
        let mut bounces = 0;
        for _ in 0..(60 * 60) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            bounces = bounces.max(sim.claps.iter().map(|c| c.bounced).max().unwrap_or(0));
            assert!(sim.claps.iter().filter(|c| c.alive).all(|c| c.y >= GROUND_Y - 80.0 && c.y <= CEILING_Y + 80.0));
        }
        assert!(bounces >= 1);
    }

    #[test]
    fn sim_runs_long_without_panicking() {
        let mut sim = FrogsSim::new(77);
        run(&mut sim, 120.0);
    }
}
