//! Lo que hace falta para dibujar un cuadro, sin tocar la simulacion.
use super::board::N_CARDS;
use super::*;
use crate::plane::view::PlaneView;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct MemoryCard {
    pub x: f32,
    pub y: f32,
    /// Segundos desde que empezo a girar (`rotate_cr`: una vuelta en 0,6 s, `easeOutBack`).
    pub t: f32,
    /// Dibujo: Cuphead, fichas, flores, escudo, huso, Mugman.
    pub face: u8,
    pub up: bool,
    /// Pareja ya hecha: se queda boca arriba.
    pub kept: bool,
    /// Lleva el punto rosa.
    pub pink: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct MemoryNote {
    pub x: f32,
    pub y: f32,
    /// Cuadros (60 Hz) desde que nacio: hasta `notes::WANE`, `Note_Loop`; hasta `notes::BURST`, `Note_Death`; luego
    /// estalla.
    pub age: u8,
    pub on: bool,
    pub pad: [u8; 2],
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct MemoryView {
    /// `transform` del mono.
    pub x: f32,
    pub y: f32,
    /// Segundos en `clip` (`anim::INTRO_LOOP..DEATH`).
    pub t: f32,
    pub cam_x: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub clip: u8,
    /// Bucles `..crane_movement` y `..shake`.
    pub crane: bool,
    pub shaking: bool,
    pub difficulty: u8,
    pub dead: bool,
    /// Cada nota conserva su lugar mientras vive.
    pub n_notes: u8,
    pub pad: [u8; 3],
    pub cards: [MemoryCard; N_CARDS],
    pub notes: [MemoryNote; N_NOTES],
    pub plane: PlaneView,
}

const _: () = assert!(core::mem::size_of::<MemoryCard>() == 16);
const _: () = assert!(core::mem::size_of::<MemoryNote>() == 12);
const _: () =
    assert!(core::mem::size_of::<MemoryView>() == 44 + 16 * N_CARDS + 12 * N_NOTES + core::mem::size_of::<PlaneView>());

impl MemoryView {
    pub fn of(state: &GameState) -> MemoryView {
        let g = game_ref(state);
        let (toy, board) = (&g.toy, &g.board);
        let mut v = MemoryView {
            x: toy.x,
            y: toy.y,
            t: toy.t,
            cam_x: g.cam_x,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            cues: g.cues,
            clip: toy.clip,
            crane: g.crane,
            shaking: toy.fury != toy::Fury::Calm && !toy.open && !g.life.dead,
            difficulty: g.difficulty,
            dead: g.life.dead,
            n_notes: g.notes.used() as u8,
            pad: [0; 3],
            cards: [MemoryCard::default(); N_CARDS],
            notes: [MemoryNote::default(); N_NOTES],
            plane: PlaneView::of(&g.rig, state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played),
        };
        for (i, c) in v.cards.iter_mut().enumerate() {
            let (x, y) = board.at(i);
            let bit = 1 << i;
            *c = MemoryCard {
                x,
                y,
                t: board.turned[i],
                face: board.deck[i],
                up: board.up & bit != 0,
                kept: board.kept & bit != 0,
                pink: board.open_to_parry(i),
            };
        }
        for (out, n) in v.notes.iter_mut().zip(g.notes.active()) {
            *out = MemoryNote { x: n.x, y: n.y, age: n.age, on: n.on, pad: [0; 2] };
        }
        v
    }
}
