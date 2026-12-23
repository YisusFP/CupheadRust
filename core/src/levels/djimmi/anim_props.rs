//! Como `anim.rs`, para lo que acompaña a Djimmi: sarcofago, goop, sombrero, titere pequeño y las paredes de la fase de
//! columnas. Tambien son funciones puras de la etapa y sus relojes.
use super::anim::{F, MEDITATE_AT};
use super::consts::*;
use super::state::*;
use crate::math::floorf;

/// `Genie_Tomb`: 0 fuera, y los clips en el orden de render_djimmi_props.h.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Tomb {
    Off,
    Falling,
    Land,
    Open,
    OpenLoop,
    Close,
    Cry,
}

const TOMB_OPEN_AT: f32 = 26.0 * F;
const TOMB_LOOP_AT: f32 = 54.0 * F;
/// La tapa espera a que cierre la vuelta de `open_loop` antes de cerrarse.
const TOMB_CLOSE_AT: f32 = 0.15;
const TOMB_CRY_AT: f32 = TOMB_CLOSE_AT + 37.0 * F;

pub fn tomb(g: &DjimmiState) -> (Tomb, f32) {
    match g.stage {
        Stage::Coffin if g.coffin.y > COFFIN_FLOOR => (Tomb::Falling, 0.0),
        Stage::Coffin => match g.st - 1.0 {
            t if t < TOMB_OPEN_AT => (Tomb::Land, t),
            t if t < TOMB_LOOP_AT => (Tomb::Open, t - TOMB_OPEN_AT),
            t => (Tomb::OpenLoop, t - TOMB_LOOP_AT),
        },
        Stage::CoffinExit => match g.st {
            _ if g.coffin.x >= COFFIN_LEAVE_X => (Tomb::Off, 0.0),
            t if t < TOMB_CLOSE_AT => (Tomb::OpenLoop, t),
            t if t < TOMB_CRY_AT => (Tomb::Close, t - TOMB_CLOSE_AT),
            t => (Tomb::Cry, t - TOMB_CRY_AT),
        },
        _ => (Tomb::Off, 0.0),
    }
}

/// `Goop`, el Djimmi de baba que vive en el sarcofago.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Goop {
    Off,
    In,
    Idle,
    Attack,
    Death,
}

/// 0.5 s de muerte y se esconde a 50 px por cuadro.
const GOOP_DIES: f32 = 0.5;
const GOOP_HIDE_SPEED: f32 = 3000.0;
const GOOP_HIDDEN: f32 = 250.0;

/// Clip, reloj y cuanto se corrio a la derecha.
pub fn goop(g: &DjimmiState) -> (Goop, f32, f32) {
    let c = &g.coffin;
    match g.stage {
        Stage::Coffin if !c.open => (Goop::Off, 0.0, 0.0),
        Stage::Coffin if c.attack_t >= 0.0 => (Goop::Attack, c.attack_t, 0.0),
        Stage::Coffin => match g.st - 1.0 - COFFIN_OPEN {
            t if t < GOOP_INTRO => (Goop::In, t, 0.0),
            _ => (Goop::Idle, c.idle_t, 0.0),
        },
        Stage::CoffinExit => {
            let away = (g.st - GOOP_DIES).max(0.0) * GOOP_HIDE_SPEED;
            if away < GOOP_HIDDEN { (Goop::Death, g.st, away) } else { (Goop::Off, 0.0, 0.0) }
        }
        _ => (Goop::Off, 0.0, 0.0),
    }
}

/// Sombrero de la marioneta.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum HatClip {
    Idle,
    In,
    Attack,
    Boil,
    Out,
}

const HAT_IN: f32 = 5.0 * F;
/// `hat_attack` dispara en su cuadro 3 y dura 12.
const HAT_SHOOTS_AT: f32 = 3.0 * F;
const HAT_ATTACK: f32 = 12.0 * F;
const HAT_OUT: f32 = 6.0 * F;

pub fn hat(h: &Hat) -> (HatClip, f32) {
    let shot = h.shot_t + HAT_SHOOTS_AT;
    if h.shot_t >= 0.0 && shot < HAT_ATTACK {
        return (HatClip::Attack, shot);
    }
    if h.stage == 3 {
        let ready = h.volleys > 0;
        return match h.wait {
            w if w <= HAT_SHOOTS_AT => (HatClip::Attack, HAT_SHOOTS_AT - w),
            _ if ready => (HatClip::Boil, h.shot_t),
            w if w <= HAT_SHOOTS_AT + HAT_IN => (HatClip::In, HAT_SHOOTS_AT + HAT_IN - w),
            _ => (HatClip::Idle, h.t),
        };
    }
    if h.shot_t >= 0.0 && shot < HAT_ATTACK + HAT_OUT {
        return (HatClip::Out, shot - HAT_ATTACK);
    }
    (HatClip::Idle, h.t)
}

/// Titere pequeño. En `Aim`, `Shoot` y `Turn` la cabeza mira a `look` (0 arriba .. 4 abajo).
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum TinyClip {
    In,
    Dance,
    WarnUp,
    WarnDown,
    Aim,
    Shoot,
    /// Gira de `look` a `look + 1`.
    TurnDown,
    /// Gira de `look + 1` a `look`.
    TurnUp,
    Death,
    Dead,
}

const TINY_SHOOT: f32 = 17.0 * F;
const TINY_TURN: f32 = 3.0 * F;
pub const TINY_DEATH: f32 = 24.0 * F;

pub struct TinyPose {
    pub clip: TinyClip,
    pub t: f32,
    pub look: u8,
    /// Mira a la izquierda (`localScale.x = -1`).
    pub flip: bool,
}

/// `ccw`: la mira gira contra reloj.
pub fn tiny(m: &Tiny, ccw: bool) -> TinyPose {
    let step = |aim: u8, by: u8| (aim + if ccw { by } else { 8 - by }) % 8;
    // altura de la mira en cada octavo, contando desde la derecha
    let height = |aim: u8| [2u8, 1, 0, 1, 2, 3, 4, 3][aim as usize % 8];
    // arriba y abajo conserva el lado del que viene
    let flips = |aim: u8| match aim % 8 {
        3..=5 => true,
        2 => !ccw,
        6 => ccw,
        _ => false,
    };
    let still = |clip: TinyClip, t: f32| TinyPose { clip, t, look: 0, flip: false };
    let aiming = |t: f32| TinyPose { clip: TinyClip::Aim, t, look: height(m.aim), flip: flips(m.aim) };
    match m.stage {
        0 if m.t < TINY_INTRO => still(TinyClip::In, m.t),
        0 => still(TinyClip::Dance, m.t - TINY_INTRO),
        1 => still(TinyClip::Dance, m.t + 0.5),
        2 if m.t < 0.0 => {
            let clip = if m.aim == 6 { TinyClip::WarnDown } else { TinyClip::WarnUp };
            TinyPose { flip: flips(m.aim), ..still(clip, m.t + TINY_WARNING) }
        }
        2 => aiming(m.t),
        3 => {
            // `aim` ya es la siguiente mira desde que sale el tiro
            let from = if m.t < TINY_EVENT { m.aim } else { step(m.aim, 7) };
            if m.t < TINY_SHOOT {
                TinyPose { clip: TinyClip::Shoot, t: m.t, look: height(from), flip: flips(from) }
            } else if m.t < TINY_SHOOT + TINY_TURN {
                let (a, b) = (height(from), height(m.aim));
                let clip = if b > a { TinyClip::TurnDown } else { TinyClip::TurnUp };
                TinyPose { clip, t: m.t - TINY_SHOOT, look: a.min(b), flip: flips(m.aim) || flips(step(m.aim, 1)) }
            } else {
                aiming(m.t - TINY_SHOOT - TINY_TURN)
            }
        }
        _ if m.t < TINY_DEATH => TinyPose { flip: flips(m.aim), ..still(TinyClip::Death, m.t) },
        _ => TinyPose { flip: flips(m.aim), ..still(TinyClip::Dead, m.t - TINY_DEATH) },
    }
}

/// Techo (jeroglificos) y suelo (ladrillos) de las columnas: avance de su entrada y de su salida cada 6 cuadros
/// de Steam (`Pillars_In` y `Pillars_Out`).
const WALLS_IN: [f32; 10] = [0.0, 0.009, 0.095, 0.359, 0.521, 0.871, 0.975, 0.989, 0.997, 1.0];
const WALLS_OUT: [f32; 7] = [0.0, 0.029, 0.238, 0.628, 0.918, 0.995, 1.0];
/// Altura de cada uno escondido antes, puesto y escondido despues.
const HIERO_Y: (f32, f32, f32) = (415.0, 340.0, 460.0);
const BRICK_Y: (f32, f32, f32) = (-447.0, -320.0, -460.0);

/// `(y de los jeroglificos, y de los ladrillos)`.
pub fn walls(g: &DjimmiState) -> (f32, f32) {
    let along = |curve: &[f32], frames: f32| {
        let u = (frames / 6.0).clamp(0.0, curve.len() as f32 - 1.0);
        let i = floorf(u) as usize;
        let next = curve[(i + 1).min(curve.len() - 1)];
        curve[i] + (next - curve[i]) * (u - i as f32)
    };
    let mix = |a: f32, b: f32, k: f32| a + (b - a) * k;
    match g.stage {
        Stage::Intro | Stage::Treasure => (HIERO_Y.0, BRICK_Y.0),
        Stage::TreasureExit => {
            let k = along(&WALLS_IN, (g.st - MEDITATE_AT) * 60.0 + 2.0);
            (mix(HIERO_Y.0, HIERO_Y.1, k), mix(BRICK_Y.0, BRICK_Y.1, k))
        }
        Stage::Pillars => (HIERO_Y.1, BRICK_Y.1),
        Stage::Coffin => {
            let k = along(&WALLS_OUT, g.st * 60.0 - 24.0);
            (mix(HIERO_Y.1, HIERO_Y.2, k), mix(BRICK_Y.1, BRICK_Y.2, k))
        }
        _ => (HIERO_Y.2, BRICK_Y.2),
    }
}
