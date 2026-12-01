// FrogsLevelMorphed.cs + Slots + FrogsLevelMorphedSlot/Switch/Coin + balas de la tragamonedas.
// Fase final de Ribby & Croaks: la maquina escupe monedas, se activa la palanca (parry) y lanza un ataque.
use super::consts::*;
use super::ease::*;
use super::rand::*;
use crate::math::{atan2f, cosf, sinf};

mod bullets;
pub use self::bullets::{Coin, SlotBullet};

mod machine;

// posiciones de mundo: Frog_Morphed (594,-274) escala 0.9 + locales de la escena
pub const MORPH_POS: (f32, f32) = (594.0, -274.0);
// Switch_Root mientras el brazo esta abajo (clip arm_down_loop: local (-677.5, 330)); en reposo esta
// arriba en (-444.8, 588.1), fuera del alcance, pero la palanca solo se activa con el brazo abajo.
pub const SWITCH_POS: (f32, f32) = (594.0 - 677.5 * 0.9, -274.0 + 330.0 * 0.9);
pub const COIN_ROOT: (f32, f32) = (360.0, 149.0); // Coin_Root
pub const BULLET_ROOT: (f32, f32) = (382.5, -104.8); // Slot_Root
pub const DEMON_TRIGGER_POS: (f32, f32) = (-139.0, 81.0);
pub const SWITCH_RADIUS: f32 = 50.0;
pub const MAX_SLOT_BULLETS: usize = 8;
pub const MAX_COINS: usize = 6;

pub const MODE_SNAKE: u8 = 0;
pub const MODE_TIGER: u8 = 1;
pub const MODE_BISON: u8 = 2;
pub const MODE_ONI: u8 = 3;

// animaciones de la maquina (AnimatorController animator_level_frogs_morphed)
pub const MA_OPEN: u8 = 0;
pub const MA_IDLE: u8 = 1;
pub const MA_ARM_DOWN: u8 = 2; // luego Arm_Down_Loop
pub const MA_ARM_DOWN_LOOP: u8 = 3;
pub const MA_ARM_UP: u8 = 4;
pub const MA_ACTIVATED_IDLE: u8 = 5;
pub const MA_ATTACK: u8 = 6;
pub const MA_ATTACK_IDLE: u8 = 7;
pub const MA_ATTACK_END: u8 = 8;
pub const MA_DEATH: u8 = 9;
pub const MA_START_LOOP: u8 = 10; // antes de abrirse

const D_OPEN: f32 = 0.208_333_34;
const D_ARM_DOWN: f32 = 0.458_333_28;
const D_ARM_UP: f32 = 0.416_666_66;
const D_ATTACK: f32 = 0.291_666_66;
const D_ATTACK_END: f32 = 0.291_666_66;
const D_SHOOT: f32 = 0.25;
const SHOOT_EVENT: f32 = 0.125;
const SLOT_OFFSETS: [f32; 4] = [0.4, -0.095, 0.095, -0.4]; // snake, tiger, bison, oni

#[derive(Clone, Copy, Debug)]
pub struct Morphed {
    pub active: bool,
    pub demon: bool,
    pub anim: u8,
    pub phase: u8, // 0 cerrada, 1 abriendo, 2 monedas, 3 espera palanca, 4 patron, 5 ataque
    pub dead: bool,
    pub handle_enabled: bool,
    pub damageable: bool,
    pub slots_visible: bool,
    pub slots_spinning: bool,
    pub slot_offset: [f32; 3],
    pub slot_flash: [bool; 3],
    pub mode: u8,
    pub mouth_t: f32, // >0 mientras suena la animacion Shoot de la boca
    pub coins: [Coin; MAX_COINS],
    pub bullets: [SlotBullet; MAX_SLOT_BULLETS],
    t: f32,
    pt: f32,
    anim_t: f32,
    coin_t: f32,
    coin_delay: f32,
    coin_val: f32,
    coin_shoot_at: f32,
    atk_t: f32,
    atk_val: f32,
    atk_bd: f32,
    atk_delay: f32,
    atk_speed: f32,
    same_dir: u8,
    dir_up: bool,
    main_idx: usize,
    idx: usize,
    shot_pending: f32,
    trigger_arm: bool,
}

fn lerp(r: (f32, f32), v: f32) -> f32 {
    r.0 + (r.1 - r.0) * v
}

impl Morphed {
    pub const fn new() -> Self {
        Morphed {
            active: false,
            demon: false,
            anim: MA_OPEN,
            phase: 0,
            dead: false,
            handle_enabled: false,
            damageable: false,
            slots_visible: false,
            slots_spinning: false,
            slot_offset: [0.4; 3],
            slot_flash: [false; 3],
            mode: MODE_SNAKE,
            mouth_t: 0.0,
            coins: [Coin { alive: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0 }; MAX_COINS],
            bullets: [SlotBullet {
                alive: false,
                kind: 0,
                x: 0.0,
                y: 0.0,
                y0: 0.0,
                t: 0.0,
                speed: 0.0,
                up: false,
                big: false,
                big_t: -1.0,
                flame_on: false,
                ball_off: 0.0,
                oni_parry_h: 0.0,
                oni_flame_h: 0.0,
            }; MAX_SLOT_BULLETS],
            t: 0.0,
            pt: 0.0,
            anim_t: 0.0,
            coin_t: 0.0,
            coin_delay: 0.0,
            coin_val: 0.0,
            coin_shoot_at: -1.0,
            atk_t: 0.0,
            atk_val: 0.0,
            atk_bd: 0.0,
            atk_delay: 0.0,
            atk_speed: 0.0,
            same_dir: 0,
            dir_up: true,
            main_idx: 0,
            idx: 0,
            shot_pending: -1.0,
            trigger_arm: false,
        }
    }

    pub fn enable(&mut self, demon: bool, rng: &mut u32) {
        *self = Morphed::new();
        self.active = true;
        self.demon = demon;
        self.phase = 1;
        self.slots_visible = true;
        self.anim = MA_START_LOOP;
        if demon {
            self.main_idx = rand_int(rng, 0, DEMON.strings.len() as i32) as usize;
            self.idx = rand_int(rng, 0, 12) as usize;
        }
    }

    /// El jugador hizo parry a la palanca (FrogsLevelMorphedSwitch).
    pub fn parry_switch(&mut self) {
        if self.handle_enabled {
            self.handle_enabled = false;
            self.trigger_arm = true;
        }
    }

    fn set_anim(&mut self, a: u8) {
        self.anim = a;
        self.anim_t = 0.0;
    }

    /// Bucle del dial: suena desde que giran las ruedas hasta que para la primera (Slot.StopSpin corta la clave).
    pub fn spin_loop(&self) -> bool {
        self.phase == 4 && self.pt >= 0.0 && self.pt < 3.0 * MORPH.slot_selection_duration_pct
    }

    /// La rueda `i` ya paro (suena Slot.StopSpin una vez por rueda).
    pub fn slot_stopped(&self, i: usize) -> bool {
        self.phase == 4 && self.pt - 0.2 * i as f32 >= 3.0 * MORPH.slot_selection_duration_pct
    }

    /// pattern_cr: PlayLoop("level_frogs_platform_loop") al acabar la animacion Attack y mientras duran las balas.
    pub fn platform_loop(&self) -> bool {
        self.phase == 5 && self.t >= D_ATTACK && !self.dead
    }

    /// Un paso. `hp` es la vida del jefe (solo para marcar la muerte).
    pub fn step(&mut self, dt: f32, px: f32, py: f32, rng: &mut u32, hp: f32) {
        for c in self.coins.iter_mut().filter(|c| c.alive) {
            c.x += c.vx * dt;
            c.y += c.vy * dt;
            if c.x.abs() > 1000.0 || c.y.abs() > 700.0 {
                c.alive = false;
            }
        }
        for b in self.bullets.iter_mut().filter(|b| b.alive) {
            b.step(dt, px);
        }
        if !self.active || self.dead {
            return;
        }
        if hp <= 0.0 {
            self.dead = true;
            self.damageable = false;
            self.handle_enabled = false;
            self.slots_visible = false;
            self.set_anim(MA_DEATH);
            return;
        }
        self.t += dt;
        self.anim_t += dt;
        if self.mouth_t > 0.0 {
            self.mouth_t -= dt;
        }
        // transiciones de animacion por fin de clip
        match self.anim {
            MA_OPEN if self.anim_t >= D_OPEN => self.set_anim(MA_IDLE),
            MA_ARM_DOWN if self.anim_t >= D_ARM_DOWN => self.set_anim(MA_ARM_DOWN_LOOP),
            MA_ARM_UP if self.anim_t >= D_ARM_UP => self.set_anim(MA_ACTIVATED_IDLE),
            MA_ATTACK if self.anim_t >= D_ATTACK => self.set_anim(MA_ATTACK_IDLE),
            MA_ATTACK_END if self.anim_t >= D_ATTACK_END => self.set_anim(MA_IDLE),
            _ => {}
        }
        match self.phase {
            1 => {
                // loop_cr: espera 1 s, "Open", espera 1 s
                if self.t >= 1.0 && self.anim == MA_START_LOOP {
                    self.set_anim(MA_OPEN);
                }
                if self.t >= 2.0 {
                    self.phase = 2;
                    self.t = 0.0;
                    self.start_coin_loop();
                }
            }
            2 | 3 => {
                self.coin_step(dt, px, py);
                if self.phase == 2 && self.t >= MORPH.arm_down_delay {
                    self.phase = 3;
                    self.handle_enabled = true;
                    self.set_anim(MA_ARM_DOWN);
                }
                if self.phase == 3 && self.trigger_arm {
                    self.trigger_arm = false;
                    self.handle_enabled = false;
                    self.phase = 4;
                    self.t = 0.0;
                    self.pt = if self.demon { -dt } else { 0.0 };
                    self.mode = if self.demon { MODE_ONI } else { rand_int(rng, 0, 3) as u8 };
                    self.set_anim(MA_ARM_UP);
                }
            }
            4 => {
                self.pt += dt;
                self.slots_update();
                let s = MORPH.slot_selection_duration_pct;
                if self.pt >= 3.0 * s + 1.0 * s + 2.4 * s {
                    self.damageable = true;
                    self.set_anim(MA_ATTACK);
                    self.phase = 5;
                    self.t = 0.0;
                    self.slots_visible = false;
                    self.atk_t = 0.0;
                    self.atk_val = 0.0;
                    self.atk_bd = 1000.0;
                    self.atk_delay = 0.0;
                    self.dir_up = true;
                    self.same_dir = 0;
                    self.slot_flash = [false; 3];
                }
            }
            5 => {
                if self.t >= D_ATTACK && self.attack_step(dt, rng) {
                    self.damageable = false;
                    self.slots_visible = true;
                    self.slot_offset = [SLOT_OFFSETS[MODE_SNAKE as usize]; 3];
                    self.set_anim(MA_ATTACK_END);
                    self.phase = 6;
                    self.t = 0.0;
                }
            }
            _ => {
                // 6: Attack_End -> vuelve a disparar monedas
                if self.t >= D_ATTACK_END {
                    self.phase = 2;
                    self.t = 0.0;
                    self.start_coin_loop();
                }
            }
        }
    }
}

#[cfg(test)]
mod tests;
