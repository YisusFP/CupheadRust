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

mod attacks;

mod director;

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
}
