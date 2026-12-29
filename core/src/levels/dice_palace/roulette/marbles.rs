//! `DicePalaceRouletteLevelMarble`: cae recta desde arriba y revienta en el suelo. Su collider va girado con ella, asi que el
//! `m_Offset.x` de los clips `marble_splash_*` lo hunde: deja de alcanzar al jugador unos 9 cuadros despues de tocar.
use super::*;

pub const N_MARBLES: usize = 12;
pub const RADIUS: f32 = 27.0;
const TOP: f32 = 360.0;
/// Cara de arriba de `Level_Ground`.
const GROUND: f32 = -268.0;
/// Centro del collider mientras cae (el `m_Offset` del prefab, girado 270 grados).
const FALL: (f32, f32) = (-3.41, -55.42);

pub const FALLING: u8 = 1;
/// `marble_splash_a`, `_b` y `_c` son `SPLASH`, `SPLASH + 1` y `SPLASH + 2`.
pub const SPLASH: u8 = 2;
/// `OnAnimEnd` de cada uno, en segundos.
const GONE_AT: [f32; 3] = [11.0 / 24.0, 9.0 / 24.0, 13.0 / 24.0];
/// Cuanto baja el collider en cada cuadro de 60 Hz del reventon (igual en los tres clips; despues salta a 9999).
const SINK: [f32; 11] = [50.0, 52.6, 57.7, 62.0, 66.0, 70.0, 74.0, 78.0, 81.7, 84.6, 90.0];

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Marble {
    pub x: f32,
    pub y: f32,
    /// Segundos en el clip.
    pub t: f32,
    /// Cuadros desde que toco el suelo.
    pub tick: u8,
    pub kind: u8,
}

impl Slot for Marble {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Marble {
    /// Centro del collider en la fisica de este cuadro: el Animator lo mueve despues, asi que va uno atras del clip.
    pub fn center(&self) -> Option<(f32, f32)> {
        match (self.kind, self.tick) {
            (0, _) => None,
            (FALLING, _) | (_, 0) => Some((self.x + FALL.0, self.y + FALL.1)),
            (_, tick) => SINK.get(tick as usize - 1).map(|sink| (self.x, self.y - sink)),
        }
    }
}

impl RouletteState {
    /// `SpawnMarble`: la distancia se mide desde el borde contrario al lado donde esta la ruleta.
    pub(super) fn drop_marble(&mut self, looks: &mut u32, offset: f32) {
        let x = if self.wheel.on_right { -640.0 + offset } else { 640.0 - offset };
        // `Play("Fall", 0, Random.value)`: solo cambia el dibujo
        let t = rand01(looks) * 0.25;
        self.marbles.add(Marble { x, y: TOP, t, tick: 0, kind: FALLING });
    }

    /// `FixedUpdate`, el choque con el suelo y el Animator de cada canica.
    pub(super) fn step_marbles(&mut self, looks: &mut u32, dt: f32) {
        let speed = self.props().marble_speed;
        let mut splats = 0;
        for m in self.marbles.active_mut().iter_mut().filter(|m| m.kind != 0) {
            if m.kind == FALLING {
                m.y -= speed * dt;
                m.t += dt;
                if m.y + FALL.1 - RADIUS <= GROUND {
                    (m.kind, m.t) = (SPLASH + rand_int(looks, 0, 3) as u8, 0.0);
                }
                continue;
            }
            m.tick = m.tick.saturating_add(1);
            m.t += dt;
            if m.t >= GONE_AT[(m.kind - SPLASH) as usize] {
                m.kind = 0;
                splats += 1;
            }
        }
        self.marbles.trim();
        (0..splats).for_each(|_| self.cue(Cue::Splat));
    }
}
