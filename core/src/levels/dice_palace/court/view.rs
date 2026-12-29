//! Lo que hace falta para dibujar un cuadro del tablero y de la pelea, sin tocar la simulacion.
use super::board::Step;
use super::*;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct KingCard {
    /// `transform` de la carta.
    pub x: f32,
    pub y: f32,
    /// Segundos desde que salio: 5 cuadros de `intro` y despues 16 de `walk`, a 24 fps.
    pub t: f32,
    /// 1 = trebol, 2 = corazon (rosa).
    pub kind: u8,
    /// Va hacia la izquierda: se dibuja espejada.
    pub mirror: bool,
    /// Orden de dibujo dentro de su tanda.
    pub order: u8,
    /// Se puede parrear ahora.
    pub pink: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct CourtView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Clip del Rey Dado (`king::INTRO..DEATH`) y segundos en el.
    pub king_t: f32,
    pub die_x: f32,
    pub die_y: f32,
    pub die_t: f32,
    pub marker_x: f32,
    pub marker_y: f32,
    /// Grados.
    pub marker_rot: f32,
    /// Segundos del corazon ganado (negativo = no se ve) y donde sale.
    pub heart_t: f32,
    pub heart_x: f32,
    pub heart_y: f32,
    /// Segundos de la pelea final: tarjeta `READY? WALLOP!` desde 0, y la meta parpadea cada 0,1 s.
    pub battle_t: f32,
    /// Bit `i` = la casilla `i` se dibuja ganada.
    pub safe: u16,
    /// Bit `i` = la casilla `i` tiene corazon.
    pub hearts: u16,
    pub king: u8,
    /// El ataque va por la izquierda.
    pub king_left: bool,
    /// 0 = escondido, 1 = girando, 2 = numero elegido, 3 = se deshace.
    pub die: u8,
    /// Numero que se ve (1..=3).
    pub die_face: u8,
    pub die_reverse: bool,
    /// La ficha viaja (animacion `Move`).
    pub marker_moves: bool,
    pub moved: u8,
    pub battle: bool,
    pub attacking: bool,
    pub dead: bool,
    pub difficulty: u8,
    /// Nivel que toca cargar (0 = ninguno).
    pub next: u8,
    /// Contadores de sonido (`Cue`).
    pub cues: [u8; N_CUES],
    pub n_cards: u8,
    pub pad: u8,
    pub cards: [KingCard; cards::N_CARDS],
}

const _: () = assert!(core::mem::size_of::<KingCard>() == 16);
const _: () = assert!(core::mem::size_of::<CourtView>() == 80 + 16 * cards::N_CARDS);

/// `Space_*/kd_gb_heart_*`: donde sale el corazon de cada casilla.
const HEART_AT: [(f32, f32); 13] = [
    (-316.2, 19.6),
    (-278.8, -26.1),
    (-231.4, -64.5),
    (0.0, 0.0),
    (-115.9, -116.3),
    (-52.2, -129.2),
    (12.3, -132.7),
    (0.0, 0.0),
    (134.7, -113.1),
    (189.5, -92.1),
    (239.4, -64.8),
    (0.0, 0.0),
    (0.0, 0.0),
];

impl CourtView {
    pub fn of(state: &GameState) -> CourtView {
        let g = game_ref(state);
        let marker = g.board.marker();
        let heart = HEART_AT[g.board.landed().min(12)];
        let mut v = CourtView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            king_t: g.king.t,
            die_x: g.die.x,
            die_y: g.die.y,
            die_t: g.die.t,
            marker_x: marker.0,
            marker_y: marker.1,
            marker_rot: marker.2,
            heart_t: g.board.heart_t,
            heart_x: heart.0,
            heart_y: heart.1,
            battle_t: g.battle_t,
            safe: g.cleared,
            hearts: g.drawn_hearts(),
            king: g.king.clip,
            king_left: g.king.left,
            die: if g.battle { die::HIDDEN } else { g.die.clip }, // `EndBoardGame` lo destruye
            die_face: g.die.face(),
            die_reverse: g.die.reverse,
            marker_moves: g.board.hopping(),
            moved: if g.board.step == Step::Over { 14 } else { g.hub.moved },
            battle: g.battle,
            attacking: g.king.attacking,
            dead: g.life.dead,
            difficulty: g.difficulty,
            next: g.board.next,
            cues: g.cues,
            n_cards: 0,
            pad: 0,
            cards: [KingCard::default(); cards::N_CARDS],
        };
        for c in g.cards.active().iter().filter(|c| c.kind != 0) {
            v.cards[v.n_cards as usize] = KingCard {
                x: c.x,
                y: cards::Card::y(),
                t: c.t,
                kind: c.kind,
                mirror: c.dir < 0,
                order: c.order,
                pink: c.pink(),
            };
            v.n_cards += 1;
        }
        v
    }
}
