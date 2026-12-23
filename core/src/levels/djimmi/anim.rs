//! Que clip toca cada cuerpo en este cuadro. Es funcion pura de la etapa y sus relojes: el core no guarda un
//! animador aparte, asi que el dibujo nunca puede desfasarse de la pelea.
use super::consts::*;
use super::state::*;

/// Un cuadro de los clips de la escena (24 fps).
pub const F: f32 = 1.0 / 24.0;

/// Cuerpo de Djimmi (`GeniePhase1` y `GeniePhase2&3`). render_djimmi_boss.h lo mapea en este orden.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Clip {
    Hidden,
    /// Humo de la entrada: esperando, armandose y sentandose.
    Wait,
    Appear,
    AppearEnd,
    Idle,
    ChestIn,
    ChestIdle,
    Skull,
    ChestOut,
    Meditate,
    HeadTurn,
    HeadRoll,
    Morph,
    PuppetIn,
    PuppetIdle,
    AimIn,
    Aim,
    AimOut,
    PuppetDeath,
    /// Ruta secreta: la mano con los titeres.
    HandPuppet,
    HandPuppetLoop,
    GiantIn,
    GiantSettle,
    GiantIdle,
    GiantAttack,
    GiantDeath,
}

/// Un clip y los segundos que lleva.
#[derive(Clone, Copy, Debug)]
pub struct Pose {
    pub clip: Clip,
    pub t: f32,
}

const fn pose(clip: Clip, t: f32) -> Pose {
    Pose { clip, t }
}

/// Reloj del animador de la entrada cuando empieza la pelea (`Level.Started`).
pub const INTRO_AT_START: f32 = 3.483;
/// Lo que duran las tarjetas del principio.
const INTRO_CARDS: f32 = crate::types::INTRO_CARD_START + crate::types::INTRO_READY_LEN;
/// Donde empiezan `genie_intro`, `genie_intro_end` y el reposo.
const APPEAR_AT: f32 = 1.3;
const APPEAR_END_AT: f32 = 2.55;
const IDLE_AT: f32 = 3.967;
/// `HandlePuff`: el humo del final de la entrada.
const SMOKE_AT: f32 = APPEAR_END_AT + 14.0 * F;
/// `chest_intro` esconde la alfombra en su cuadro 7 y `chest_outro` la devuelve en el 16.
const CARPET_OFF: f32 = 7.0 * F;
const CARPET_ON: f32 = 16.0 * F;
const CARPET_FADE: f32 = 2.0;
/// Reposo entre el cofre y la meditacion (una vuelta de `genie_idle`).
pub const MEDITATE_AT: f32 = 2.0 * CHEST_OUTRO;
/// `handle_fade_in_idle` tarda 0.3 s, pero la cabeza empieza a girar antes y ya sale opaca.
const REAPPEAR: f32 = 0.3;
/// Genie_Aim_End y Marionette_Shoot, los clips que cierran la rafaga.
pub const AIM_LOOP: f32 = 8.0 * F;
pub const AIM_OUT: f32 = 4.0 * F;
/// Final de `genie_giant_intro` y de `genie_giant_idle_start`, contados desde que asoma el gigante.
const GIANT_SETTLE_AT: f32 = 27.0 * F;
pub const GIANT_IDLE_AT: f32 = 44.0 * F;
/// `GiantIntro` cuenta desde 100 cuando la marioneta ya se fue.
pub const GIANT_ENTERS: f32 = 100.7;

/// Reloj de la entrada. `cards` son los segundos de las tarjetas (antes de la pelea) o `None` si ya empezo.
pub fn intro_clock(g: &DjimmiState, cards: Option<f32>) -> f32 {
    cards.map_or(INTRO_AT_START + g.st, |t| INTRO_AT_START - INTRO_CARDS + t)
}

/// Segundos desde que Djimmi gigante empezo a entrar.
pub fn giant_age(g: &DjimmiState) -> f32 {
    if g.stage == Stage::GiantIntro { g.st - GIANT_ENTERS } else { g.st + 1.0 }
}

pub fn body(g: &DjimmiState, cards: Option<f32>) -> Pose {
    match g.stage {
        Stage::Intro => match intro_clock(g, cards) {
            t if t < APPEAR_AT => pose(Clip::Wait, t),
            t if t < APPEAR_END_AT => pose(Clip::Appear, t - APPEAR_AT),
            t if t < IDLE_AT => pose(Clip::AppearEnd, t - APPEAR_END_AT),
            t => pose(Clip::Idle, t - IDLE_AT),
        },
        Stage::Treasure if g.st < CHEST_INTRO => pose(Clip::ChestIn, g.st),
        Stage::Treasure if g.treasure.skull_t >= 0.0 => pose(Clip::Skull, g.treasure.skull_t),
        Stage::Treasure => pose(Clip::ChestIdle, g.treasure.idle_t),
        Stage::TreasureExit if g.st < CHEST_OUTRO => pose(Clip::ChestOut, g.st),
        Stage::TreasureExit if g.st < MEDITATE_AT => pose(Clip::Idle, g.st - CHEST_OUTRO),
        Stage::TreasureExit => pose(Clip::Meditate, g.st - MEDITATE_AT),
        Stage::Pillars | Stage::Coffin | Stage::CoffinExit => pose(Clip::Hidden, 0.0),
        Stage::ToPuppet => pose(Clip::HeadTurn, g.st),
        Stage::Morph if g.st < SCAN_TIME => pose(Clip::HeadRoll, g.st),
        Stage::Morph if g.st < SCAN_TIME + MORPH_LEN => pose(Clip::Morph, g.st - SCAN_TIME),
        Stage::Morph if g.skipped => pose(Clip::HandPuppet, g.st - SCAN_TIME - MORPH_LEN),
        Stage::Morph => pose(Clip::PuppetIn, g.st - SCAN_TIME - MORPH_LEN),
        Stage::Marionette => marionette(&g.marionette),
        Stage::PuppetLeave => pose(Clip::HandPuppetLoop, g.st),
        Stage::GiantIntro if g.st < 100.0 => {
            pose(if g.skipped { Clip::HandPuppetLoop } else { Clip::PuppetDeath }, g.st)
        }
        Stage::GiantIntro if g.st < GIANT_ENTERS => pose(Clip::Hidden, 0.0),
        Stage::GiantIntro | Stage::Giant => giant(g),
        Stage::Dead => match g.died_in {
            Stage::Giant => pose(Clip::GiantDeath, g.st),
            Stage::Morph | Stage::Marionette => pose(Clip::PuppetDeath, g.st),
            _ => pose(Clip::Idle, g.st),
        },
    }
}

fn marionette(m: &Marionette) -> Pose {
    match m.stage {
        2 => pose(Clip::Aim, m.aim_t),
        1 if m.wait <= ATTACK_START => pose(Clip::AimIn, ATTACK_START - m.wait),
        // al soltar la rafaga el reloj de reposo arranca en negativo: lo que falta de los clips que la cierran
        _ if m.idle_t < -AIM_OUT => pose(Clip::Aim, AIM_LOOP + m.idle_t + AIM_OUT),
        _ if m.idle_t < 0.0 => pose(Clip::AimOut, m.idle_t + AIM_OUT),
        _ => pose(Clip::PuppetIdle, m.idle_t),
    }
}

fn giant(g: &DjimmiState) -> Pose {
    let t = giant_age(g);
    if g.ring_t >= 0.0 {
        return pose(Clip::GiantAttack, g.ring_t);
    }
    match t {
        t if t < GIANT_SETTLE_AT => pose(Clip::GiantIn, t),
        t if t < GIANT_IDLE_AT => pose(Clip::GiantSettle, t - GIANT_SETTLE_AT),
        t => pose(Clip::GiantIdle, t - GIANT_IDLE_AT),
    }
}

/// Alfombra (`Bottom`): posicion y opacidad.
pub fn carpet(g: &DjimmiState, cards: Option<f32>) -> (f32, f32, f32) {
    let fade_in = |t: f32| ((intro_clock(g, cards) + t - IDLE_AT) / CARPET_FADE).clamp(0.0, 1.0);
    let fade_out = |t: f32| (1.0 - t / CARPET_FADE).clamp(0.0, 1.0);
    let alpha = match g.stage {
        Stage::Intro => fade_in(0.0),
        Stage::Treasure if g.st < CARPET_OFF => {
            ((INTRO_LEN + g.props.intro_hesitate + INTRO_AT_START + g.st - IDLE_AT) / CARPET_FADE).min(1.0)
        }
        Stage::TreasureExit if g.st >= CARPET_ON => fade_out(g.st - MEDITATE_AT),
        Stage::Pillars => fade_out(g.st + CHEST_OUTRO + MEDITATE_LEN - MEDITATE_AT),
        Stage::ToPuppet => g.st / REAPPEAR,
        Stage::Morph if g.st < SCAN_TIME + MORPH_SNAP => 1.0,
        // SnapPosition: el cuerpo salta a morphRoot y la alfombra se queda 160 px a su izquierda
        Stage::Morph => {
            return (MORPH_POS.0 - 160.0, MORPH_POS.1, fade_out(g.st - SCAN_TIME - MORPH_SNAP));
        }
        _ => 0.0,
    };
    (GENIE.0, GENIE.1, alpha)
}

/// Opacidad del cuerpo: solo reaparece poco a poco al volver del sarcofago.
pub fn body_alpha(g: &DjimmiState) -> f32 {
    if g.stage == Stage::ToPuppet { (g.st / REAPPEAR).min(1.0) } else { 1.0 }
}

/// Reloj del humo de la entrada (< 0 = aun no sale).
pub fn smoke(g: &DjimmiState, cards: Option<f32>) -> f32 {
    match g.stage {
        Stage::Intro => intro_clock(g, cards) - SMOKE_AT,
        Stage::Treasure => INTRO_LEN + g.props.intro_hesitate + INTRO_AT_START + g.st - SMOKE_AT,
        _ => -1.0,
    }
}

/// Espiral de la hipnosis sobre el avion: segundos desde que nace y desde que se va (< 0 = todavia no).
pub fn spiral(g: &DjimmiState) -> (f32, f32) {
    let born = 2.0 * F;
    match g.stage {
        Stage::ToPuppet => (g.st - born, -1.0),
        Stage::Morph if g.st < SCAN_TIME + 1.0 => (HEADROLL_LEN - born + g.st, g.st - SCAN_TIME),
        _ => (-1.0, -1.0),
    }
}

/// Manos gigantes: reloj desde que asoman (< 0 = fuera). Suben, esperan y bajan.
pub fn hands(g: &DjimmiState) -> f32 {
    match g.stage {
        Stage::GiantIntro | Stage::Giant => giant_age(g) - 0.5,
        _ => -1.0,
    }
}
