//! `DicePalaceMainLevelKingDice.cards_cr` y `DicePalaceMainLevelCard`: las cartas que marchan por la mesa.
use super::props::{CARD_FRAMES, CARD_SPEED, HESITATE, SIDES};
use super::*;

pub const N_CARDS: usize = 16;
/// `CardRootLeft` y `CardRootRight` (Steam: -452,734; -190,295 en cada carta nueva).
const LEFT_X: f32 = -452.734;
const RIGHT_X: f32 = 477.266;
const ROOT_Y: f32 = -190.295;
/// Ya no toca a nadie ni se ve (en Steam siguen vivas hasta el final de la pelea).
const GONE_X: f32 = 900.0;
/// `coolDown` tras un parry.
const COOLDOWN: f32 = 0.4;

pub const CLUB: u8 = 1;
pub const HEART: u8 = 2;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Card {
    pub x: f32,
    /// Segundos desde que salio (`Intro` 5 cuadros y despues `Walk`).
    pub t: f32,
    /// Cuadros hasta poder parrearla otra vez.
    cooldown: u16,
    /// `CLUB` normal, `HEART` rosa, 0 = libre. `PickSuit` nunca cambia: diamantes y picas no salen.
    pub kind: u8,
    /// 1 hacia la derecha, -1 hacia la izquierda (y espejada).
    pub dir: i8,
    /// `sortingOrder`: su lugar en la tanda.
    pub order: u8,
}

impl Slot for Card {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Card {
    /// Collider: centro y semiejes.
    pub fn area(&self) -> (f32, f32, f32, f32) {
        let (ox, oy, hw, hh) = if self.kind == HEART { (-13.5, 5.4, 68.0, 97.785) } else { (-4.6, 1.8, 82.6, 91.37) };
        (self.x + ox * self.dir as f32, ROOT_Y + oy, hw, hh)
    }

    pub const fn y() -> f32 {
        ROOT_Y
    }

    pub fn pink(&self) -> bool {
        self.kind == HEART && self.cooldown == 0
    }
}

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Phase {
    Off,
    /// Espera a que acabe `Attack_Left` o `Attack_Right`.
    Wind,
    Deal,
    /// `hesitate`.
    Rest,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Volley {
    pub phase: Phase,
    /// Indice en `SIDES`.
    pub side: u8,
    /// Indice en `Props::cards`.
    pub set: u8,
    /// Siguiente carta de la tanda.
    pub card: u8,
    /// Cuadros que faltan; con medio cuadro de sobra para la siguiente carta.
    wait: f32,
}

impl Volley {
    pub const OFF: Volley = Volley { phase: Phase::Off, side: 0, set: 0, card: 0, wait: 0.0 };
}

impl CourtState {
    /// Avance de `FixedUpdate`.
    pub(super) fn step_cards(&mut self, dt: f32) {
        for c in self.cards.active_mut().iter_mut().filter(|c| c.kind != 0) {
            c.t += dt;
            c.x += c.dir as f32 * CARD_SPEED * dt;
            c.cooldown = c.cooldown.saturating_sub(1);
            if c.x * c.dir as f32 > GONE_X {
                c.kind = 0;
            }
        }
        self.cards.trim();
    }

    pub(super) fn start_volleys(&mut self, rng: &mut u32) {
        let sets = self.props().cards.len() as i32;
        self.volley = Volley {
            phase: Phase::Wind,
            side: rand_int(rng, 0, SIDES.len() as i32) as u8,
            set: rand_int(rng, 0, sets) as u8,
            card: 0,
            wait: 0.0,
        };
        self.king.on_left = SIDES[self.volley.side as usize];
    }

    /// Un cuadro de `cards_cr`.
    pub(super) fn step_volley(&mut self) {
        let sets = self.props().cards;
        let mut v = self.volley;
        let set = sets[v.set as usize];
        v.wait -= 1.0;
        match v.phase {
            Phase::Wind if self.king.clip == king::ATTACK_LOOP => {
                (v.phase, v.card, v.wait) = (Phase::Deal, 0, 0.0);
                self.deal(&mut v, set);
            }
            Phase::Deal if v.wait <= 0.0 => {
                if (v.card as usize) < set.len() {
                    self.deal(&mut v, set);
                } else {
                    self.king.attacking = false;
                    (v.phase, v.wait) = (Phase::Rest, wait_frames(HESITATE) as f32);
                }
            }
            Phase::Rest if v.wait <= 0.0 => {
                self.king.attacking = true;
                v.side = (v.side + 1) % SIDES.len() as u8;
                v.set = (v.set + 1) % sets.len() as u8;
                v.phase = Phase::Wind;
                self.king.on_left = SIDES[v.side as usize];
            }
            _ => {}
        }
        self.volley = v;
    }

    fn deal(&mut self, v: &mut Volley, set: &[u8]) {
        let left = SIDES[v.side as usize];
        self.cards.add(Card {
            x: if left { LEFT_X } else { RIGHT_X },
            t: 0.0,
            cooldown: 0,
            kind: if set[v.card as usize] == b'P' { HEART } else { CLUB },
            dir: if left { 1 } else { -1 },
            order: v.card,
        });
        v.card += 1;
        v.wait += CARD_FRAMES;
    }

    /// `OnParry`: la carta sigue su camino y vuelve a ser rosa a los 0,4 s.
    pub(super) fn parry_card(&mut self, px: f32, py: f32) -> Option<(f32, f32)> {
        let near = |c: &&mut Card| {
            let (x, y, hw, hh) = c.area();
            c.pink() && circle_box(px, py, PARRY_RADIUS, x, y, hw, hh)
        };
        let card = self.cards.active_mut().iter_mut().find(near)?;
        card.cooldown = wait_frames(COOLDOWN);
        Some((card.x, ROOT_Y))
    }
}
