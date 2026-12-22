//! Lo que hace falta para dibujar un cuadro de Werner, sin tocar la simulacion.
//!
//! `MouseView` es `#[repr(C)]`, `Copy` y sin punteros. Las piezas van de atras hacia adelante, en coordenadas del mundo,
//! y sus medidas son las de la caja de golpe.
use super::attacks::Action;
use super::can::CAN_Y;
use super::*;

/// Lata (2) o lata rota (2) + 4 llamas o cabeza y zarpa + 12 sierras + 4 fantasmas + 2 resortes + cherries + bolas +
/// tablas.
pub const MAX_PIECES: usize = 6 + 2 + 12 + ghosts::MAX_GHOSTS + 2 + N_CHERRIES + N_SHOTS + N_DEBRIS;

/// Que es cada pieza (`MousePiece::kind`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    Can = 1,
    /// El canon o la carroceria levantada.
    CanTop = 2,
    BrokenCan = 3,
    Flame = 4,
    Saw = 5,
    CatHead = 6,
    Paw = 7,
    Ghost = 8,
    Spring = 9,
    Cherry = 10,
    CherryBurst = 11,
    CherryChild = 12,
    /// `variant`: 0 b, 1 n, 2 g (rosa), 3 p, 4 c.
    CatapultBall = 13,
    GhostBall = 14,
    BallHalf = 15,
    Debris = 16,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct MousePiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Reloj propio (solo fantasmas).
    pub t: f32,
    pub kind: PieceKind,
    pub variant: u8,
    pub circle: bool,
    /// Se puede parrear.
    pub pink: bool,
    /// Casilla dentro de su grupo.
    pub id: u8,
    /// Bit 0 recibe balas, bit 1 lastima.
    pub roles: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct MouseView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Transform de la lata y su `scale.x` (1 mira a la izquierda).
    pub can_x: f32,
    pub can_y: f32,
    pub can_scale: f32,
    /// Reloj de la accion de la lata.
    pub can_t: f32,
    /// Lata rota: x del carrito, altura del raton y reloj de la tijera.
    pub broken_x: f32,
    pub broken_mouse_y: f32,
    pub broken_t: f32,
    /// Reloj del gato desde que empieza y centro de su cabeza.
    pub cat_t: f32,
    pub head_x: f32,
    pub head_y: f32,
    pub difficulty: u8,
    /// `Stage`: 0 lata, 1 revienta, 2 lata rota, 3 la comen, 4 gato.
    pub stage: u8,
    /// 0 quieta, 1 catapulta, 2 canon, 3 guardando el canon, 4 vuelve para embestir, 5 toma carrera, 6 embiste,
    /// 7 frena, 8 sale de escena, 9 va al centro, 10 revienta.
    pub can_action: u8,
    pub phase: u8,
    pub tijera_up: bool,
    pub shelf: bool,
    pub dead: bool,
    pub n_pieces: u8,
    pub pieces: [MousePiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<MousePiece>() == 28);
const _: () = assert!(core::mem::size_of::<MouseView>() == 60 + 28 * MAX_PIECES);

fn action_code(a: Action) -> u8 {
    match a {
        Action::Idle => 0,
        Action::Catapult { .. } => 1,
        Action::Cherry { .. } => 2,
        Action::CherryEnd => 3,
        Action::DashHome => 4,
        Action::DashStart => 5,
        Action::DashRun => 6,
        Action::DashEnd => 7,
        Action::Leave => 8,
        Action::Center => 9,
        Action::Explode => 10,
    }
}

impl MouseView {
    pub fn of(state: &GameState) -> MouseView {
        let g = game_ref(state);
        let head = g.cat.head(g.props()).unwrap_or((0.0, 200.0));
        let mut pieces = [MousePiece::default(); MAX_PIECES];
        let mut n = 0;
        super::pieces::visit(g, &mut |p| {
            if n < MAX_PIECES {
                pieces[n] = p;
                n += 1;
            }
        });
        MouseView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            can_x: g.can.x,
            can_y: CAN_Y,
            can_scale: g.can.scale,
            can_t: g.can.t as f32 * DT,
            broken_x: g.broken.x,
            broken_mouse_y: g.broken.mouse_y(),
            broken_t: g.broken.t as f32 * DT,
            cat_t: g.cat.t as f32 * DT,
            head_x: head.0,
            head_y: head.1,
            difficulty: g.difficulty,
            stage: g.stage as u8,
            can_action: action_code(g.can.action),
            phase: g.life.phase,
            tijera_up: g.broken.up,
            shelf: platforms::shelf(g),
            dead: g.life.dead,
            n_pieces: n as u8,
            pieces,
        }
    }
}
