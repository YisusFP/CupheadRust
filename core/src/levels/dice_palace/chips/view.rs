//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::*;

/// `MainLayer` (el cuerpo entero, con la pila cerrada) respecto a la cabeza.
const BODY_AT: (f32, f32) = (-5.0, -182.0);

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct ChipPiece {
    /// `transform` de la ficha.
    pub x: f32,
    pub y: f32,
    /// Giro en grados, contra reloj.
    pub turn: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ChipsView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Segundos desde que cargo la escena (el fondo se mece con `sin(t / 1,5)` grados).
    pub scene_t: f32,
    /// Segundos en el clip de la pila, de la cabeza caida y del sombrero.
    pub t: f32,
    pub head_t: f32,
    pub hat_t: f32,
    /// Sitio de `MainLayer` y del sombrero.
    pub body_x: f32,
    pub body_y: f32,
    pub hat_x: f32,
    pub hat_y: f32,
    /// `Chip_1` (la cabeza) a `Chip_8`.
    pub chips: [ChipPiece; stack::N],
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    /// Clip de la pila (`anim::INTRO..CLOSE`), de la cabeza (0 = viva, `death::FALL..LAID`) y del sombrero.
    pub clip: u8,
    pub head_clip: u8,
    pub hat_clip: u8,
    pub difficulty: u8,
    pub flipped: bool,
    /// Suena `chips_spin_loop`.
    pub spinning: bool,
    pub dead: bool,
    pub pad: [u8; 3],
}

const _: () = assert!(core::mem::size_of::<ChipPiece>() == 12);
const _: () = assert!(core::mem::size_of::<ChipsView>() == 44 + 12 * stack::N + 16);

impl ChipsView {
    pub fn of(state: &GameState) -> ChipsView {
        let g = game_ref(state);
        let head = g.stack.chips[0];
        let side = if g.flipped && g.life.dead { -1.0 } else { 1.0 };
        ChipsView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            scene_t: g.scene_t,
            t: g.clock.t,
            head_t: g.death.head_t,
            hat_t: g.death.hat_t,
            body_x: head.x + BODY_AT.0,
            body_y: head.y + BODY_AT.1,
            hat_x: head.x + death::HAT_AT.0 * side,
            hat_y: head.y + death::HAT_AT.1 - g.death.hat_drop,
            chips: g.stack.chips.map(|c| ChipPiece { x: c.x, y: c.y, turn: c.turn }),
            cues: g.cues,
            clip: g.clock.clip,
            head_clip: g.death.head,
            hat_clip: g.death.hat,
            difficulty: g.difficulty,
            flipped: g.flipped,
            spinning: g.spinning,
            dead: g.life.dead,
            pad: [0; 3],
        }
    }
}
