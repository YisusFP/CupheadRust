//! Los perros marinos (`PirateLevelDogFish`): saltan desde el agua, resbalan hacia la izquierda y, al morir,
//! flotan hacia arriba. Tienen `hp` 3 y mueren al pasar de 0 (un disparo de 4 basta).
//!
//! La caja del salto es la de Steam cuadro a cuadro (223312, salto de f1016), que sigue las curvas de
//! `dogfish_jump`. La `SpecialHitBox` (perro secreto) esta desactivada en el prefab y Steam nunca la muestra.
use super::*;

pub(super) const N_DOGS: usize = 6;
pub const DOG_NONE: u8 = 0;
pub const DOG_JUMP: u8 = 1;
pub const DOG_SLIDE: u8 = 2;
pub const DOG_DEAD: u8 = 3;

const Y: f32 = -210.0;
/// `SplashRoot` respecto del punto de salida.
const SPLASH: (f32, f32) = (570.0, Y - 159.0);
/// Cuadro desde el que su `DamageReceiver` esta puesto (cuadro 12 de la animacion).
const HURTABLE: u16 = 30;
const DEATH_Y: f32 = 360.0;

/// Caja del salto por cuadro desde que nace: (dx, dy, semiancho, semialto).
#[rustfmt::skip]
const JUMP: [(f32, f32, f32, f32); 55] = [
    (495.3, -113.8, 28.0, 68.7), (495.0, -60.0, 28.0, 68.0), (482.6, -12.6, 29.0, 66.0), (474.0, 40.0, 30.0, 64.0),
    (465.0, 89.2, 30.8, 62.1), (455.2, 111.8, 29.4, 56.2), (444.7, 127.5, 28.1, 48.3), (435.5, 146.1, 30.5, 39.6),
    (428.1, 166.7, 36.6, 32.0), (418.0, 184.4, 42.4, 27.5), (401.7, 198.2, 46.2, 25.6), (383.0, 209.1, 49.3, 24.8),
    (366.5, 217.7, 52.4, 25.0), (352.4, 223.5, 56.8, 26.1), (338.1, 226.1, 61.4, 28.0), (324.7, 224.8, 64.2, 30.6),
    (310.4, 220.3, 63.5, 33.7), (292.2, 213.8, 56.2, 37.2), (270.0, 205.6, 39.8, 41.0), (249.3, 193.0, 27.0, 45.0),
    (233.0, 174.0, 26.0, 51.9), (218.7, 149.6, 29.9, 59.6), (206.1, 123.1, 31.1, 60.9), (194.6, 91.8, 31.0, 58.2),
    (185.4, 64.6, 30.5, 52.9), (180.4, 48.0, 28.4, 46.2), (177.5, 35.9, 27.2, 39.1), (173.6, 21.0, 33.9, 33.0),
    (170.0, 2.4, 49.6, 28.7), (166.4, -9.1, 60.0, 27.4), (161.6, -6.5, 57.9, 31.5), (155.3, 2.6, 49.2, 39.5),
    (145.7, 9.0, 37.9, 48.8), (132.1, 13.5, 29.0, 55.5), (117.1, 18.7, 27.3, 56.5), (100.8, 28.4, 40.0, 45.0),
    (83.2, 37.4, 56.9, 29.8), (65.9, 34.8, 56.2, 30.5), (47.5, 21.1, 38.5, 46.6), (34.8, 7.7, 27.6, 57.1),
    (33.7, -0.5, 37.3, 49.8), (38.0, -6.1, 55.7, 35.1), (39.9, -8.6, 63.7, 28.8), (42.1, -8.6, 63.7, 28.8),
    (44.1, -7.1, 63.7, 28.8), (44.3, -4.4, 63.7, 28.8), (41.1, -1.4, 63.7, 28.8), (31.0, 1.4, 63.7, 28.8),
    (12.9, 3.2, 63.7, 28.8), (-3.3, 3.6, 63.7, 28.8), (-11.1, 2.2, 63.7, 28.8), (-15.7, -0.2, 63.7, 28.8),
    (-23.0, -3.3, 63.7, 28.8), (-32.0, -6.6, 63.7, 28.8), (-41.0, -9.5, 63.7, 28.8),
];

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct DogFish {
    pub stage: u8,
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    /// `HitFlash` propio (en `NormalHitBox`).
    pub flash: f32,
    pub t: u16,
    slide_t: f32,
    /// `startSpeed` / `endSpeed` del estado en que nacio.
    speed: (f32, f32),
}

impl Slot for DogFish {
    fn is_free(&self) -> bool {
        self.stage == DOG_NONE
    }
}

impl DogFish {
    pub fn spawn(hp: f32, speed: (f32, f32)) -> Self {
        DogFish { stage: DOG_JUMP, x: 0.0, y: Y, hp, flash: 0.0, t: 0, slide_t: 0.0, speed }
    }

    /// Caja de contacto (centro y semiejes); el que flota muerto no tiene.
    pub fn body(&self) -> Option<(f32, f32, f32, f32)> {
        match self.stage {
            DOG_JUMP => {
                let (dx, dy, hw, hh) = JUMP[(self.t as usize).min(JUMP.len() - 1)];
                Some((self.x + dx, self.y + dy, hw, hh))
            }
            DOG_SLIDE => Some((self.x - 40.0, self.y - 16.0, 62.5, 20.0)),
            _ => None,
        }
    }

    pub fn hurtable(&self) -> bool {
        self.stage == DOG_SLIDE || (self.stage == DOG_JUMP && self.t >= HURTABLE)
    }

    pub fn damage(&mut self, dmg: f32) {
        self.flash = super::super::boss::flash_again(self.flash);
        self.hp -= dmg;
        if self.hp < 0.0 {
            self.die();
        }
    }

    pub fn die(&mut self) {
        if matches!(self.stage, DOG_JUMP | DOG_SLIDE) {
            (self.stage, self.t) = (DOG_DEAD, 0);
        }
    }

    pub fn step(&mut self, props: &super::defs::Dog, boss_dead: bool, dt: f32) {
        if self.stage == DOG_NONE {
            return;
        }
        self.flash = (self.flash - dt).max(0.0);
        self.t = self.t.saturating_add(1);
        if self.stage == DOG_JUMP && self.t as usize >= JUMP.len() {
            self.stage = DOG_SLIDE;
        }
        if self.stage == DOG_SLIDE {
            let n = self.slide_t / props.falloff;
            let (start, end) = self.speed;
            // EaseUtils.EaseOutQuart
            let v = if n < 1.0 {
                self.slide_t += dt;
                let u = n - 1.0;
                -(end - start) * (u * u * u * u - 1.0) + start
            } else {
                end
            };
            self.x -= v * dt;
            if self.x < -1000.0 {
                self.stage = DOG_NONE;
            }
            if boss_dead {
                self.die();
            }
        } else if self.stage == DOG_DEAD {
            self.y += props.death_speed * dt;
            if self.y >= DEATH_Y {
                self.stage = DOG_NONE;
            }
        }
    }
}

impl PirateState {
    pub(super) fn spawn_dog(&mut self) {
        let props = self.props();
        let speed = props.states[self.dir.state as usize].dog_speed;
        self.dogs.add(DogFish::spawn(props.dog.hp, speed));
        self.add_fx(FX_DOG_SPLASH, SPLASH.0, SPLASH.1);
    }

    pub(super) fn step_dogs(&mut self, dt: f32) {
        let props = self.props();
        for i in 0..self.dogs.used() {
            let d = &mut self.dogs[i];
            d.step(&props.dog, self.life.dead, dt);
            // `deathEffect.Create`: en el primer paso de muerto (lo mataron las balas o cayo el jefe)
            let d = *d;
            if d.stage == DOG_DEAD && d.t == 1 {
                self.add_fx(FX_DOG_BOOM, d.x, d.y);
            }
        }
        self.dogs.trim();
    }
}
