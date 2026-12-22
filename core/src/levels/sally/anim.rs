//! Curvas de los `.anim` de Sally evaluadas como lo hace Unity (Hermite; pendiente infinita = escalon).
use super::clips;

/// Marca de tangente escalonada en una clave.
pub const STEP: f32 = 1.0e9;

pub type Keys = &'static [(f32, f32, f32, f32)];

#[derive(Clone, Copy)]
pub struct Clip {
    pub len: f32,
    pub looped: bool,
    /// `offset.x`, `offset.y`, `size.x`, `size.y`, `enabled` del `BoxCollider2D`.
    pub curves: [Keys; 5],
}

fn eval(keys: Keys, t: f32) -> f32 {
    let Some(&first) = keys.first() else { return 0.0 };
    if t <= first.0 {
        return first.1;
    }
    for w in keys.windows(2) {
        let (a, b) = (w[0], w[1]);
        if t < b.0 {
            if a.3 >= STEP || b.2 >= STEP {
                return a.1;
            }
            let d = b.0 - a.0;
            let s = (t - a.0) / d;
            let (s2, s3) = (s * s, s * s * s);
            return (2.0 * s3 - 3.0 * s2 + 1.0) * a.1
                + (s3 - 2.0 * s2 + s) * d * a.3
                + (-2.0 * s3 + 3.0 * s2) * b.1
                + (s3 - s2) * d * b.2;
        }
    }
    keys[keys.len() - 1].1
}

impl Clip {
    /// Caja del cuerpo en el instante `t`: `(offset_x, offset_y, semiancho, semialto)`, o `None` si esta apagada.
    pub fn body(&self, t: f32) -> Option<(f32, f32, f32, f32)> {
        let t = if self.looped && t >= self.len { t - self.len * (t / self.len) as u32 as f32 } else { t };
        let [ox, oy, w, h, on] = self.curves.map(|k| eval(k, t));
        (on > 0.5).then_some((ox, oy, w * 0.5, h * 0.5))
    }
}

pub const CLIPS: [&Clip; 20] = [
    &clips::IDLE,
    &clips::JUMP_TAKE_OFF,
    &clips::JUMP_MOVING_UP,
    &clips::DOUBLE_JUMP_TRANSITION,
    &clips::DOUBLE_JUMP_ROLL,
    &clips::DOUBLE_JUMP_FALLING,
    &clips::LAND,
    &clips::LAND_TURN,
    &clips::DIVEKICK_TRANSITION,
    &clips::KISS,
    &clips::UMBRELLA_INTRO,
    &clips::UMBRELLA_SPIN_START,
    &clips::UMBRELLA_SPIN,
    &clips::UMBRELLA_SPIN_END,
    &clips::TELEPORT_OUT,
    &clips::TELEPORT_IN,
    &clips::TELEPORT_LOOP,
    &clips::TELEPORT_END,
    &clips::GONE,
    &clips::INTRO_PH2,
];

/// Indices de `CLIPS` (van en `SallyView::clip`).
pub const C_IDLE: u8 = 0;
pub const C_TAKEOFF: u8 = 1;
pub const C_UP: u8 = 2;
pub const C_ROLL_TRANS: u8 = 3;
pub const C_ROLL: u8 = 4;
pub const C_FALL: u8 = 5;
pub const C_LAND: u8 = 6;
pub const C_LAND_TURN: u8 = 7;
pub const C_DIVE: u8 = 8;
pub const C_KISS: u8 = 9;
pub const C_UMB_INTRO: u8 = 10;
pub const C_UMB_START: u8 = 11;
pub const C_UMB_SPIN: u8 = 12;
pub const C_UMB_END: u8 = 13;
pub const C_TP_OUT: u8 = 14;
pub const C_TP_IN: u8 = 15;
pub const C_TP_LOOP: u8 = 16;
pub const C_TP_END: u8 = 17;
pub const C_GONE: u8 = 18;
pub const C_INTRO2: u8 = 19;
