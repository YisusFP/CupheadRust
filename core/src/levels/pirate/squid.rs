//! El pulpo (`PirateLevelSquid`), sus gotas de tinta y la pantalla manchada (`PirateLevelSquidInkOverlay`).
//! La tinta no quita vida: solo oscurece.
use super::*;
use crate::math::cosf;

pub(super) const N_BLOBS: usize = 24;
pub(super) const HALF: (f32, f32) = (60.0, 200.0);
pub(super) const BLOB_R: f32 = 10.0;

pub const SQUID_NONE: u8 = 0;
pub const SQUID_ENTER: u8 = 1;
pub const SQUID_ATTACK: u8 = 2;
pub const SQUID_EXIT: u8 = 3;
pub const SQUID_DIE: u8 = 4;

/// `OnEnterAnimationComplete`: cuadro 16 de `squid_enter` (24 fps).
const ENTER: u16 = 40;
const EXIT_LEN: u16 = 72;
const DIE_LEN: u16 = 55;
const START_Y: f32 = -220.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Squid {
    pub stage: u8,
    pub x: f32,
    pub hp: f32,
    /// `HitFlash` propio.
    pub flash: f32,
    /// Cuadros desde que aparecio (balanceo) y en la etapa.
    age: u16,
    pub t: u16,
}

impl Squid {
    pub fn spawn(props: &super::defs::Squid, rng: &mut u32) -> Self {
        let x = rand_range(rng, props.x.0, props.x.1);
        // `MinMax.RandomFloat` sobre hp
        let hp = rand_range(rng, props.hp.0, props.hp.1);
        Squid { stage: SQUID_ENTER, x, hp, flash: 0.0, age: 0, t: 0 }
    }

    pub fn attacking_or_entering(&self) -> bool {
        matches!(self.stage, SQUID_ENTER | SQUID_ATTACK)
    }

    /// `PingPong(bobTime)`: Steam 223312, abajo del todo (-240) 60 cuadros despues del primero.
    pub fn y(&self) -> f32 {
        let s = self.age.saturating_sub(2) as f32 / 60.0;
        let cycle = s - 2.0 * ((s / 2.0) as u32 as f32);
        let u = if cycle > 1.0 { 2.0 - cycle } else { cycle };
        START_Y - 20.0 * 0.5 * (1.0 - cosf(core::f32::consts::PI * u))
    }

    fn to(&mut self, stage: u8) {
        (self.stage, self.t) = (stage, 0);
    }

    pub fn damage(&mut self, dmg: f32) {
        self.flash = super::super::boss::flash_again(self.flash);
        self.hp -= dmg;
        if self.hp <= 0.0 {
            self.die();
        }
    }

    pub fn die(&mut self) {
        if self.attacking_or_entering() {
            self.to(SQUID_DIE);
        }
    }
}

const INK_NONE: u8 = 0;
const INK_RISE: u8 = 1;
const INK_HOLD: u8 = 2;
const INK_FADE: u8 = 3;

/// `PirateLevelSquidInkOverlay`: `alpha`, `targetAlpha` y en que parte de `hit_cr` / `fade_cr` va.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Ink {
    pub dark: f32,
    target: f32,
    stage: u8,
    t: u16,
}

impl Ink {
    pub fn hit(&mut self, props: &super::defs::Squid) {
        // cada gota suma sobre lo pedido, no sobre lo que ya se ve
        self.target = (self.target + props.ink_add).min(1.0);
        (self.stage, self.t) = (INK_RISE, 0);
    }

    /// Los dos `Lerp` parten de la opacidad del cuadro anterior: cubre en medio tiempo y la salida de 5 s ya no se ve
    /// al primer segundo.
    fn step(&mut self, props: &super::defs::Squid) {
        let (len, next) = match self.stage {
            INK_RISE => (frames(props.ink_add_time), INK_HOLD),
            INK_HOLD => (frames(props.ink_hold), INK_FADE),
            INK_FADE => (frames(props.ink_fade), INK_NONE),
            _ => return,
        };
        self.t += 1;
        let u = (self.t as f32 / len as f32).min(1.0);
        if self.stage == INK_RISE {
            self.dark += (self.target - self.dark) * u;
        } else if self.stage == INK_FADE {
            self.dark -= self.dark * u;
            self.target = self.dark;
        }
        if self.t >= len {
            (self.stage, self.t) = (next, 0);
        }
    }
}

impl PirateState {
    /// `player` = caja del jugador (centro y semiejes).
    /// True si una gota alcanzo al jugador.
    pub(super) fn step_squid(&mut self, rng: &mut u32, player: (f32, f32, f32, f32), dt: f32) -> bool {
        let props = &self.props().squid;
        let s = &mut self.squid;
        s.flash = (s.flash - dt).max(0.0);
        if s.stage != SQUID_NONE {
            s.age = s.age.saturating_add(1);
            s.t = s.t.saturating_add(1);
            match s.stage {
                SQUID_ENTER if s.t >= ENTER => s.to(SQUID_ATTACK),
                SQUID_ATTACK if s.t > frames(props.max_time) + 1 => s.to(SQUID_EXIT),
                SQUID_EXIT if s.t >= EXIT_LEN => s.to(SQUID_NONE),
                SQUID_DIE if s.t >= DIE_LEN => s.to(SQUID_NONE),
                _ => {}
            }
            // sin `is_multiple_of`, que exige un Rust muy nuevo
            #[allow(clippy::manual_is_multiple_of)]
            let due = s.t % frames_up(props.blob_delay) == 0;
            if s.stage == SQUID_ATTACK && due {
                let (x, y) = (s.x + 46.0, s.y() + 368.0);
                let vx = rand_range(rng, props.vx.0, props.vx.1);
                let vy = rand_range(rng, props.vy.0, props.vy.1);
                self.blobs.add(Proj { kind: 1, x, y, vx, vy, r: BLOB_R, ttl: 5.0, ..Proj::default() });
            }
        }
        self.ink.step(props);
        let mut soaked = false;
        for i in 0..self.blobs.used() {
            let b = &mut self.blobs[i];
            if b.kind == 0 {
                continue;
            }
            // Euler, como `PirateLevelSquidProjectile.Update`
            b.x += b.vx * dt;
            b.y += b.vy * dt;
            b.vy -= props.gravity * dt;
            b.ttl -= dt;
            let (px, py, hw, hh) = player;
            let caught = circle_box(b.x, b.y, b.r, px, py, hw, hh);
            if caught || b.y - b.r <= FLOOR || b.ttl <= 0.0 {
                b.kind = 0;
                let (x, y) = (b.x, b.y);
                self.add_fx(FX_INK_DIE, x, y);
            }
            if caught {
                self.ink.hit(props);
                soaked = true;
            }
        }
        self.blobs.trim();
        if soaked {
            self.add_splats();
        }
        soaked
    }
}
