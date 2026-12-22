//! Los `Animator` de Grim: que clip corre y cuanto lleva. El core los sabe porque de ellos dependen los ataques y los
//! colliders; el dibujo solo los lee.
use super::*;

/// Un cuadro de los clips, a 24 por segundo.
pub const FRAME: f32 = 1.0 / 24.0;

/// Clip de la capa base. El orden es el de `GrimClip` en `ffi_core.h`; los once primeros tienen colliders en `boxes.rs`.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Clip {
    Intro,
    Idle,
    PeashotIn,
    PeashotIdle,
    PeashotOut,
    MeteorStart,
    MeteorLoop,
    MeteorEnd,
    MeteorAttack,
    MeteorBack,
    MeteorOut,
    /// `LeftSideDragon`: llega volando, aterriza y se queda.
    SideFly,
    SideLand,
    SideMain,
    /// Se quema al perder la fase 2 (en Simple es su muerte).
    SideBurn,
    /// Tres cabezas: la de en medio, y la muerte.
    Heads,
    HeadsBurn,
    /// Le salen las otras dos cabezas.
    Grow,
}
const _: () = assert!(Clip::MeteorOut as usize + 1 == boxes::CLIPS.len());

/// Por donde va `dragon_intro` cuando empieza el nivel (215844 f0: 0.944 de sus 50 cuadros). Antes de su primer cuadro
/// Grim no se ve.
pub const INTRO_AT: f32 = 1.95;
pub const INTRO_SECS: f32 = 50.0 * FRAME;

/// `left_dragon_tongue_intro`; al final de la fase 2 corre al reves.
pub const TONGUE_SECS: f32 = 22.0 * FRAME;

/// Capa `Tongue`.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum Tongue {
    #[default]
    Hidden,
    Out,
    Held,
    Back,
}

/// Vueltas enteras de `lap` segundos: un clip que repite solo suelta al terminar la vuelta.
pub fn whole_laps(secs: f32, lap: f32) -> f32 {
    crate::math::floorf(secs / lap + 0.999) * lap
}

impl GrimState {
    /// `Animator.Play`.
    pub(super) fn play(&mut self, clip: Clip) {
        (self.clip, self.clip_t) = (clip as u8, 0.0);
    }

    /// Clip base y segundos dentro de el; negativo mientras aun no aparece.
    pub(super) fn base_clip(&self, state: &GameState) -> (u8, f32) {
        let before = match state.intro_state {
            INTRO_STATE_BATTLE => INTRO_CARD_START + INTRO_READY_LEN - state.intro_timer,
            _ => 0.0,
        };
        (self.clip, self.clip_t - before)
    }

    pub(super) fn tongue(&self) -> (Tongue, f32) {
        // la lengua empieza a salir en cuanto aterriza
        let out = match (self.stage, self.entering) {
            (MARCH_STAGE, true) => self.exit_t - exit::LAND_AT,
            (MARCH_STAGE, false) if self.exit_t > 0.0 => {
                let on = self.exit_t < TONGUE_SECS;
                return (if on { Tongue::Back } else { Tongue::Hidden }, self.exit_t);
            }
            (MARCH_STAGE, false) => self.t + exit::MARCH_AT - exit::LAND_AT,
            _ => return (Tongue::Hidden, 0.0),
        };
        match out {
            t if t < 0.0 => (Tongue::Hidden, 0.0),
            t if t < TONGUE_SECS => (Tongue::Out, t),
            t => (Tongue::Held, t - TONGUE_SECS),
        }
    }

    /// Segundos desde que empezo la tormenta (`Three_Intro`), o -1.
    pub(super) fn storm(&self) -> f32 {
        match self.stage {
            HEADS_STAGE => self.t + exit::HEADS_AT - exit::FOLD,
            MARCH_STAGE if self.leaving && !self.entering && self.exit_t >= exit::FOLD => self.exit_t - exit::FOLD,
            _ => -1.0,
        }
    }
}
