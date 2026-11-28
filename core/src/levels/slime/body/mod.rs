//! SlimeLevelSlime.cs — slime pequeno y grande.
//!
//! Secuencia del AnimatorController original (verificada con tools/dump_animator.py):
//! `Intro -> Intro_Loop`; `Intro_Loop --Jump--> Jump_Squish_Start -> Jump_Squish_Loop`;
//! al despegar `Continue -> Jump_Squish_End -> Up -> Apex -> Down`;
//! al aterrizar `Land -> Jump_Squish_Start`; el punetazo entra desde `Jump_Squish_End`
//! y al empezar `Punch_End` se dispara el `Jump` del ciclo siguiente.
#[allow(unused_imports)]
use super::*;

mod consts;
mod helpers;
mod jump;
mod punch;
mod morph;

#[allow(unused_imports)]
pub use self::consts::*;
#[allow(unused_imports)]
pub use self::helpers::*;
#[allow(unused_imports)]
pub use self::jump::*;
#[allow(unused_imports)]
pub use self::punch::*;
#[allow(unused_imports)]
pub use self::morph::*;
#[allow(unused_imports)]
pub use self::jump::update; // explicito: evita ambiguedad con slime::update
