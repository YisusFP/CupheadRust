// FrogsLevel.cs (director) + FrogsLevelShort/Tall: orquesta los patrones de Ribby & Croaks.
// Estados Main, Roll y Morph con las propiedades del modo (props.rs: Simple / Normal / Experto).
use super::anim::*;
use super::assist::*;
use super::consts::*;
use super::firefly::Firefly;
use super::flash::{FL_FIREFLY, FL_MORPHED, FL_SHORT, FL_TALL, Flashes};
use super::fx::{Fx, MAX_FX};
use super::morph::*;
use super::props::{ModeProps, StateProps, mode_props};
use super::rand::*;
use super::sched::{Sched, UNITY_DT, uwait};
use super::short::*;
use super::tall::*;
use crate::levels::hit_pause;
use crate::math::{cosf, sinf};

mod attacks;

mod director;

/// Cuadros entre el sonido grabado y el cambio de viento en el motor (ver assist.rs).
pub const FAN_ASSIST_LEAD: f32 = 0.0;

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
    rage_speed: f32, // ShortRage.shotSpeed del rage en curso (p se lee al empezar rage_cr)
    clap_speed: f32, // ShortClap.bulletSpeed del clap en curso
}

impl ShortFrog {
    pub fn set_anim(&mut self, a: u8) {
        self.anim = a;
        self.anim_seq = self.anim_seq.wrapping_add(1);
        self.anim_t = 0.0;
    }

    /// La corrutina espera a que el Animator acabe un clip: con el apagado no avanza (hit_pause.rs).
    fn waits_for_clip(&self) -> bool {
        let next = self.sched.next();
        match self.anim {
            SA_IDLE => matches!(next, Some((K_ANIM, a)) if a != SA_CLAP_SHOOT as f32 && a != SA_CLAP_END as f32),
            SA_RAGE_START | SA_RAGE_ANTIC_END | SA_ROLLING_START => true,
            SA_CLAP_SHOOT | SA_CLAP_END => matches!(next, Some((K_CLAP, _))),
            _ => false,
        }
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
    pub fan_power: f32, // TallFan.power del abanico en curso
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

    fn waits_for_clip(&self) -> bool {
        match self.anim {
            TA_IDLE => self.sched.next() == Some((K_T_ANIM, TA_SPIT_START as f32)),
            TA_SPIT_START | TA_SPIT_BUILDUP | TA_SPIT_DELAY_END | TA_SPIT_SHOOT | TA_SPIT_REPEAT => true,
            _ => false,
        }
    }
}

#[derive(Clone, Copy, Debug)]
pub struct FrogsSim {
    pub rng: u32,
    pub mode: u8, // DIFF_EASY / DIFF_NORMAL / DIFF_HARD (LevelProperties.Frogs.GetMode)
    pub hp: f32,
    pub state: State,
    pub short: ShortFrog,
    pub tall: TallFrog,
    pub fireballs: [Fireball; MAX_FIREBALLS],
    pub claps: [ClapBullet; MAX_CLAPS],
    pub fireflies: [Firefly; MAX_FIREFLIES],
    pub fx: [Fx; MAX_FX], // efectos visuales (chispas, destellos, rebotes)
    pub flash: Flashes,   // HitFlash de cada objetivo (flash.rs)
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
    morph_idle_w: f32, // espera de Idle antes del Roll de morphRoll_cr
    pub final_form: bool,
    pub time: f32,
    pat_idx: usize,
    roll_idx: usize, // patternIndex del estado Roll (Random.Range al construir el estado)
    cur_short: bool, // el patron en curso usa la rana baja
    cur_tall: bool,
    roll_stage: u8, // 0 espera ranas, 1 rodando, 2 patron de roll
    pub held: [u8; 3], // hit_pause.rs: Ribby, Croaks y la tragamonedas
    fan_gap: f32,   // espera antes del siguiente abanico en Roll (-1 = sin esperar)
}

impl FrogsSim {
    pub fn new(seed: u32) -> Self {
        Self::new_mode(seed, crate::types::DIFF_NORMAL)
    }

    pub fn new_mode(seed: u32, mode: u8) -> Self {
        let mut rng = seed;
        let p = mode_props(mode);
        let pat_idx = rand_int(&mut rng, 0, p.main_patterns.len() as i32) as usize;
        // Roll de un solo patron (Normal) no consume RNG: Regular queda igual que antes.
        let roll_idx =
            if p.roll_patterns.len() > 1 { rand_int(&mut rng, 0, p.roll_patterns.len() as i32) as usize } else { 0 };
        FrogsSim {
            rng,
            mode,
            hp: p.hp,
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
                rage_speed: 0.0,
                clap_speed: 0.0,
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
                fan_power: 0.0,
                move_t0: 0.0,
                move_dur: 0.5,
                move_dx: 0.0,
                move_x0: 0.0,
            },
            fireballs: [Fireball::default(); MAX_FIREBALLS],
            claps: [ClapBullet::default(); MAX_CLAPS],
            fireflies: [Firefly::default(); MAX_FIREFLIES],
            fx: [Fx::default(); MAX_FX],
            flash: Flashes::new(),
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
            morph_idle_w: 0.0,
            final_form: false,
            time: 0.0,
            pat_idx,
            roll_idx,
            cur_short: false,
            cur_tall: false,
            roll_stage: 0,
            held: [0; 3],
            fan_gap: -1.0,
        }
    }

    pub fn props(&self) -> &'static ModeProps {
        mode_props(self.mode)
    }

    /// Propiedades del estado actual (properties.CurrentState.*).
    pub fn sp(&self) -> &'static StateProps {
        let p = self.props();
        if self.state == State::Main { &p.main } else { &p.roll }
    }

    pub fn short_ready(&self) -> bool {
        !self.short.sched.running()
    }
    pub fn tall_ready(&self) -> bool {
        !self.tall.sched.running()
    }

    /// FrogsLevelShort/Tall.OnDamageTaken. HitFlash escucha al DamageReceiver, asi que destella aunque el dano
    /// no cuente (FINAL_FORM, o la alta en Main).
    pub fn damage_short(&mut self, d: f32) {
        self.flash.hit(FL_SHORT);
        if !self.final_form {
            self.hp -= d;
        }
    }
    pub fn damage_tall(&mut self, d: f32) {
        self.flash.hit(FL_TALL);
        if !self.final_form && self.state != State::Main {
            self.hp -= d;
        }
    }

    /// Dano a la maquina de la fase final (solo cuando esta abierta al ataque).
    pub fn damage_morphed(&mut self, d: f32) {
        if self.morphed.damageable {
            self.flash.hit(FL_MORPHED); // el DamageReceiver solo esta activo durante el ataque
            self.hp -= d;
        }
    }

    /// FrogsLevelTallFirefly.OnDamageTaken (con el collider activo).
    pub fn damage_firefly(&mut self, i: usize, d: f32) {
        if self.fireflies[i].collidable() {
            self.flash.hit(FL_FIREFLY + i);
        }
        self.fireflies[i].damage(d);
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
        super::fx::step(&mut self.fx, dt);
        // Una super apaga el Animator de la rana que toca; su corrutina sigue si esta contando segundos.
        let [short_off, tall_off] = [0, 1].map(|i| hit_pause::step(&mut self.held[i]));
        self.short.anim_t += if short_off { 0.0 } else { dt };
        self.tall.anim_t += if tall_off { 0.0 } else { dt };
        self.step_short(if short_off && self.short.waits_for_clip() { 0.0 } else { dt });
        self.step_tall(if tall_off && self.tall.waits_for_clip() { 0.0 } else { dt });
        self.step_bullets(dt, px, py);
        self.update_state();
        self.direct(dt);
        self.step_morph(dt, px, py);
        self.morphed.step(dt, px, py, &mut self.rng, self.hp);
    }
}
