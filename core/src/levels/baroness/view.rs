//! Lo que hace falta para dibujar un cuadro de la Baronesa, sin tocar la simulacion.
//!
//! `BaronessView` es `#[repr(C)]`, `Copy` y sin punteros. Los campos `Track` dicen que clip de Unity corre y cuanto
//! lleva; las piezas van de atras hacia adelante, en coordenadas del mundo (`view_fill.rs`).
use super::anim::{self, Track};
use super::candy_corn::N_CORN;
use super::fx::N_FX;
use super::*;

/// Plataforma + castillo (3) + resto de un minijefe + jefe (10) + bolas chicas + maices + gomitas + proyectiles +
/// cabezas + menta + efectos.
pub const MAX_PIECES: usize =
    1 + 3 + 1 + 10 + 2 * jawbreaker::MAX_MINIS + N_CORN + N_BEANS + N_SHOTS + N_HEADS + 1 + N_FX;

/// Que es cada pieza (`BaronessPiece::kind`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    Platform = 1,
    /// La Baronesa asomada arriba (`lady` de la vista dice su clip).
    Baroness = 2,
    /// La Baronesa y el frente del castillo al perseguir.
    ChaseBaroness = 3,
    CastleWall = 4,
    /// Minijefe vencido: `variant` es su id (1..5).
    Husk = 5,
    /// Caja de un minijefe: `variant` es su id (1..5).
    Mini = 6,
    /// Bola chica viva: `variant` = color (bit 0), girando (bit 1), espejada (bit 2); `t` es el reloj de su clip.
    MiniJawbreaker = 7,
    /// `variant`: espejado (bit 0) y capa en la que nacio (bits 1 y 2: 0 `Enemies`, 1 `Default`, 2 `Background`).
    MiniCandyCorn = 8,
    Jellybean = 9,
    /// Bola del racimo: `variant` 0..2 (la 2 es la rosa). `x`/`y` es el origen del racimo y `half_w` su radio.
    Bunch = 10,
    /// Chicle: `variant` es cual de las seis bolas.
    Gumball = 11,
    /// Salpicadura: `variant` = clip (0..2) y lado izquierdo (bit 2). `x`/`y` es su origen.
    Splash = 12,
    TossedHead = 13,
    Peppermint = 14,
    /// Efecto sin colliders: `variant` es el `FxKind`, `half_w` su variante (bola de chicle, muerte de la gomita) y
    /// `half_h` los grados al azar con que sale.
    Fx = 15,
    /// Bola chica muriendo: `variant` = color (bit 0) y espejada (bit 2); `t` < 0 mientras aun esta quieta.
    DyingMini = 16,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BaronessPiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Reloj de la pieza.
    pub t: f32,
    /// Velocidad en px/s, para interpolar y para las estelas.
    pub vx: f32,
    pub vy: f32,
    pub kind: PieceKind,
    pub variant: u8,
    /// Encendida por su `HitFlash`.
    pub lit: bool,
    /// Se puede parrear.
    pub pink: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BaronessView {
    /// Vida que le queda a la pelea entera (minijefes y castillo) y la total.
    pub hp: f32,
    pub max_hp: f32,
    /// Destello del jefe en turno (`flash_again`: por encima de 0.13 hay otra vuelta en espera).
    pub hit_flash: f32,
    /// Transform del minijefe en turno (0, 0 si no hay).
    pub boss_x: f32,
    pub boss_y: f32,
    /// 1 como el sprite; -1 espejado.
    pub boss_face: f32,
    /// Segundos desde que salio (empieza en negro y detras del castillo).
    pub boss_age: f32,
    /// Segundos de pelea (negativo durante las tarjetas), de escenario corrido al perseguir y desde el K.O.
    pub clock: f32,
    pub scroll: f32,
    pub ko_t: f32,
    /// Segundos del baston que sale volando (-1: no esta).
    pub cane: f32,
    /// Del minijefe vencido: 1 / -1 y segundos desde que se dio la vuelta.
    pub husk_face: f32,
    pub husk_turn: f32,
    pub castle: Track,
    pub lady: Track,
    pub mouth: Track,
    /// Clip y reloj del minijefe en turno (el numero depende de cual sea).
    pub boss: Track,
    /// Desplazamiento de los ocho trozos del waffle (4 diagonales y 4 rectos).
    pub waffle: [[f32; 2]; 8],
    /// Fraccion del avance en la que cae cada minijefe (marcas de la tarjeta de muerte).
    pub marks: [f32; castle::N_MINIS],
    pub difficulty: u8,
    /// `Stage`: 0 minijefes, 1 Baronesa asomada (Simple), 2 transformacion, 3 persecucion.
    pub stage: u8,
    /// Puerta: 0 presentacion, 1 cerrada, 2 abriendo, 3 abierta, 4 cerrando.
    pub gate: u8,
    /// Baronesa: 0 escondida, 1 asomando, 2 asomada, 3 escondiendose, 4 rabieta.
    pub action: u8,
    /// Minijefe en turno (1..5, 0 ninguno).
    pub boss_id: u8,
    pub vulnerable: bool,
    pub dead: bool,
    /// Los tres minijefes en el orden en que salen: quien dibuja prepara los que faltan.
    pub order: [u8; castle::N_MINIS],
    pub n_pieces: u16,
    pub pieces: [BaronessPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<BaronessPiece>() == 32);
const _: () = assert!(MAX_PIECES == 84);
const _: () = assert!(core::mem::size_of::<BaronessView>() == 2860);

impl BaronessView {
    pub fn pieces(&self) -> &[BaronessPiece] {
        &self.pieces[..(self.n_pieces as usize).min(MAX_PIECES)]
    }

    /// El cuadro actual de `LEVEL_BARONESS`.
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let (boss_x, boss_y) = g.boss.pos();
        let clock = match state.intro_state {
            INTRO_STATE_BATTLE => state.intro_timer - INTRO_CARD_START - INTRO_READY_LEN,
            _ => g.clock,
        };
        let chasing = g.stage == Stage::Chase;
        let mut waffle = [[0.0; 2]; 8];
        if let Mini::Waffle(w) = &g.boss {
            waffle = w.local.map(|(x, y)| [x, y]);
        }
        let mouth = if chasing { g.chase.mouth } else { anim::MouthClip::None };
        let mut v = BaronessView {
            hp: state.enemy.hp,
            max_hp: state.enemy.max_hp,
            hit_flash: state.enemy.hit_flash,
            boss_x,
            boss_y,
            boss_face: g.boss_face(),
            boss_age: g.boss_age,
            clock,
            scroll: if chasing { anim::scroll_secs(g.chase.t) } else { 0.0 },
            ko_t: g.ko_t,
            cane: g.cane(),
            husk_face: g.husk.face,
            husk_turn: g.husk.turn_t,
            castle: g.castle_track(clock),
            lady: Track { out: [g.baroness.out as u8, 0], ..g.lady_track(clock) },
            mouth: Track { clip: mouth.into(), t: g.chase.mouth_t, ..Track::default() },
            boss: g.boss_track(),
            waffle,
            marks: death_marks(g),
            difficulty: g.difficulty,
            stage: g.stage as u8,
            gate: g.castle.gate as u8,
            action: g.baroness.pose as u8,
            boss_id: g.boss.id(),
            vulnerable: g.main_box().is_some() && !g.life.dead,
            dead: g.life.dead,
            order: g.castle.order,
            n_pieces: 0,
            pieces: [BaronessPiece::default(); MAX_PIECES],
        };
        v.fill(g);
        v
    }
}
