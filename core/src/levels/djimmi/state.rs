//! Estado vivo de la pelea (vive en `GameState.level_data`). Plano, `Copy` y sin punteros salvo `props`.
use super::fx::FxRing;
pub use super::objects::*;
use super::props::{self, Props};
use crate::levels::boss::Bursts;
use crate::levels::common::{BossLife, Cue, PatternDeck, Pool, Proj};
use crate::levels::pattern::DeckMode;
use crate::plane::fight::PlaneRig;

pub const MAX_SHOTS: usize = 35;
pub const MAX_SWORDS: usize = 8;
pub const MAX_SPHINX: usize = 3;
pub const MAX_HALVES: usize = 4;
pub const MAX_COLUMNS: usize = 4;
pub const MAX_MUMMIES: usize = 8;
pub const MAX_RINGS: usize = 3;
pub const N_PYRAMIDS: usize = 3;

/// Etapa del combate. La fase de vida (`BossLife.phase`) pide el cambio y la etapa lo hace al
/// terminar lo que este haciendo, como las corrutinas `*_cr` de FlyingGenieLevel.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq, PartialOrd, Ord)]
pub enum Stage {
    Intro,
    /// Cofre sobre la alfombra: espadas, joyas o esfinges.
    Treasure,
    TreasureExit,
    /// Columnas con sierras.
    Pillars,
    /// Sarcofago con momias.
    Coffin,
    CoffinExit,
    /// Meditacion previa a la transformacion.
    ToPuppet,
    /// Genie_Morph con la hipnosis (Scan).
    Morph,
    Marionette,
    /// Ruta secreta: el titere sube y deja caer al titere pequeno.
    PuppetLeave,
    /// La marioneta muere, sale por arriba y entra Djimmi gigante.
    GiantIntro,
    Giant,
    Dead,
}

#[derive(Clone, Copy)]
pub struct DjimmiState {
    pub rig: PlaneRig,
    pub props: &'static Props,
    pub life: BossLife,
    pub stage: Stage,
    /// Segundos en la etapa actual.
    pub st: f32,
    /// Posicion del cuerpo del jefe.
    pub bx: f32,
    pub by: f32,
    pub rng: u32,
    pub treasure_deck: PatternDeck,
    pub treasure: Treasure,
    pub shots: Pool<Proj, MAX_SHOTS>,
    pub swords: Pool<Sword, MAX_SWORDS>,
    pub sphinxes: Pool<Sphinx, MAX_SPHINX>,
    pub halves: Pool<Half, MAX_HALVES>,
    pub columns: Pool<Column, MAX_COLUMNS>,
    pub column_wait: f32,
    pub column_count: u8,
    pub cue_heads: Cue,
    pub cue_angle: Cue,
    pub mummies: Pool<Mummy, MAX_MUMMIES>,
    pub coffin: Coffin,
    pub cue_mummy_y: Cue,
    pub cue_mummy_dir: Cue,
    pub cue_mummy_type: Cue,
    pub marionette: Marionette,
    pub hat: Hat,
    pub tiny: Tiny,
    /// Ruta secreta: segundos encogido durante la hipnosis.
    pub shrunk_time: f32,
    pub skipped: bool,
    pub clockwise: bool,
    pub pyramids: [Pyramid; N_PYRAMIDS],
    /// Reloj de giro de las piramides (< 0 = aun no existen).
    pub orbit_t: f32,
    pub cue_pyr_delay: Cue,
    pub cue_pyr_attack: Cue,
    pub pyr_wait: f32,
    pub rings: Pool<Ring, MAX_RINGS>,
    pub cue_ring: Cue,
    pub ring_wait: f32,
    /// Reloj de Giant_Attack (< 0 = sin atacar).
    pub ring_t: f32,
    /// Ultimo objetivo tocado por `circle_hits` (para `apply_damage` de la tabla de enganches).
    pub last_target: u8,
    /// Etapa en la que cayo.
    pub died_in: Stage,
    pub fx: FxRing,
    pub bursts: Bursts,
}

impl DjimmiState {
    pub fn new(difficulty: u8, rng: u32) -> Self {
        let props = props::for_difficulty(difficulty);
        DjimmiState {
            rig: PlaneRig::new(super::consts::PLANE_START.0, super::consts::PLANE_START.1),
            props,
            life: BossLife::with_thresholds(props.hp, props.thresholds),
            stage: Stage::Intro,
            st: 0.0,
            bx: super::consts::GENIE.0,
            by: super::consts::GENIE.1,
            rng,
            treasure_deck: PatternDeck::new(3, DeckMode::Bag),
            treasure: Treasure::default(),
            shots: Pool::default(),
            swords: Pool::default(),
            sphinxes: Pool::default(),
            halves: Pool::default(),
            columns: Pool::default(),
            column_wait: 0.0,
            column_count: 0,
            cue_heads: Cue::default(),
            cue_angle: Cue::default(),
            mummies: Pool::default(),
            coffin: Coffin::default(),
            cue_mummy_y: Cue::default(),
            cue_mummy_dir: Cue::default(),
            cue_mummy_type: Cue::default(),
            marionette: Marionette::default(),
            hat: Hat::default(),
            tiny: Tiny::default(),
            shrunk_time: 0.0,
            skipped: false,
            clockwise: false,
            pyramids: [Pyramid::default(); N_PYRAMIDS],
            orbit_t: -1.0,
            cue_pyr_delay: Cue::default(),
            cue_pyr_attack: Cue::default(),
            pyr_wait: 0.0,
            rings: Pool::default(),
            cue_ring: Cue::default(),
            ring_wait: 0.0,
            ring_t: -1.0,
            last_target: u8::MAX,
            died_in: Stage::Intro,
            fx: FxRing::default(),
            bursts: Bursts::default(),
        }
    }

    pub fn enter(&mut self, stage: Stage) {
        self.stage = stage;
        self.st = 0.0;
    }
}
