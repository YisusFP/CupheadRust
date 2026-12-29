//! `DicePalaceFlyingMemoryLevelGameManager` y `...LevelCard`: las 12 cartas, que parejas salen y cuando sube y baja el
//! tablero.
//!
//! El export perdio los campos del `GameManager`. Los sitios salen de `_av.jsonl` (cuadro 0) y de `CardsEndPosition`,
//! que la escena si conserva.
use super::props::REVEAL;
use super::*;

pub const N_CARDS: usize = 12;
const COLS: usize = 4;
const CARD_X: [f32; COLS] = [-454.0, -152.0, 150.0, 452.0];
const ROW_GAP: f32 = 226.0;
/// Altura de la fila de arriba escondida (`hiddenPosition`) y en juego (`cardStopRoot`).
const HIDDEN: f32 = 1030.0;
const SHOWN: f32 = 213.0;
/// `slide_cr`.
const SLIDE: f32 = 1.3;
/// `CircleCollider2D` de la carta.
const CARD_DY: f32 = 2.5;
const CARD_R: f32 = 12.9;
const ALL: u16 = (1 << N_CARDS) - 1;
const NO_CARD: u8 = u8::MAX;
/// Parejas del tablero.
pub const PAIRS: u8 = (N_CARDS / 2) as u8;

#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Step {
    /// Baja con las cartas boca arriba y las ensena.
    Drop,
    Reveal,
    /// Se pueden voltear.
    Play,
    /// `disable_all_cards_cr`: medio segundo tras la segunda carta.
    Judge,
    /// Pareja: espera a que el mono se despegue del borde para abrirlo.
    Release,
    /// Pareja: abierto hasta que pierda su sexto de vida.
    Drain,
    /// Fallo: un segundo sin cartas.
    Wrong,
    /// Las seis parejas: ya no vuelve.
    Done,
}

#[derive(Clone, Copy)]
pub struct Board {
    /// Altura de la fila de arriba.
    pub y: f32,
    from: f32,
    to: f32,
    slide_t: f32,
    /// Altura y cartas encendidas cuando corrio la fisica de este cuadro.
    seen: (f32, u16),
    left: u16,
    /// Colliders encendidos, cartas boca arriba y parejas ya hechas (bit = carta).
    on: u16,
    pub up: u16,
    pub kept: u16,
    /// Carta parreada, que se voltea al acabar la pausa (`OnParryPostPause`).
    flipping: u8,
    pub matches: u8,
    matched: bool,
    pub step: Step,
    pub deck: [u8; N_CARDS],
    /// Segundos desde que cada carta empezo a girar.
    pub turned: [f32; N_CARDS],
}

/// Lo que el tablero le pide al mono en este cuadro.
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Order {
    None,
    Open,
    Close,
    Wrong,
}

fn center(i: usize, y: f32) -> (f32, f32) {
    (CARD_X[i % COLS], y - (i / COLS) as f32 * ROW_GAP)
}

/// `EaseType.easeInOutSine`.
fn ease(k: f32) -> f32 {
    0.5 - 0.5 * crate::math::cosf(core::f32::consts::PI * k)
}

impl Board {
    pub fn new(deck: [u8; N_CARDS]) -> Board {
        let mut b = Board {
            y: HIDDEN,
            from: HIDDEN,
            to: SHOWN,
            slide_t: MINI_LEAD,
            seen: (HIDDEN, 0),
            left: wait_frames(SLIDE - MINI_LEAD),
            on: 0,
            up: ALL,
            kept: 0,
            flipping: NO_CARD,
            matches: 0,
            matched: false,
            step: Step::Drop,
            deck,
            turned: [MINI_LEAD; N_CARDS],
        };
        b.step_slide(0.0);
        b
    }

    fn wait(&mut self, step: Step, secs: f32) {
        (self.step, self.left) = (step, wait_frames(secs));
    }

    fn slide_to(&mut self, to: f32) {
        (self.from, self.to, self.slide_t) = (self.y, to, 0.0);
    }

    /// `slide_cr`.
    pub fn step_slide(&mut self, dt: f32) {
        if self.slide_t < SLIDE {
            self.y = self.from + (self.to - self.from) * ease(self.slide_t / SLIDE);
            self.slide_t += dt;
        } else {
            self.y = self.to;
        }
        self.turned.iter_mut().for_each(|t| *t += dt);
    }

    fn turn(&mut self, i: usize) {
        self.up ^= 1 << i;
        self.turned[i] = 0.0;
    }

    /// `EnableCards` en todas.
    fn enable(&mut self) {
        let loose = self.up & !self.kept;
        (0..N_CARDS).filter(|i| loose & (1 << i) != 0).for_each(|i| self.turn(i));
        self.on = ALL & !self.kept;
        self.step = Step::Play;
    }

    /// `CheckIfFlipped`: con dos cartas boca arriba decide si son pareja.
    fn check(&mut self) {
        let loose = self.up & !self.kept;
        self.on &= !loose;
        if loose.count_ones() < 2 {
            return;
        }
        let (a, b) = (loose.trailing_zeros() as usize, 15 - loose.leading_zeros() as usize);
        self.matched = self.deck[a] == self.deck[b];
        if self.matched {
            self.kept |= loose;
        }
        self.on = 0;
        self.wait(Step::Judge, 0.5);
    }

    /// `CurrentHealth < maxHP - HPToLower * matchCounter`. Steam lo calcula con mas precision que `f32`: con 800 de
    /// vida la tercera pareja cierra en 400 justos (001724 f4469), y multiplicando en `f32` no lo haria. Restando si.
    fn drained(&self, life: &BossLife) -> bool {
        let share = life.max_hp / PAIRS as f32;
        let lost = (1..self.matches).fold(life.max_hp - life.hp, |lost, _| lost - share);
        lost > share
    }

    /// Un cuadro sin pausa: `Update` y las corrutinas del `GameManager`.
    pub fn update(&mut self, life: &BossLife, touching: bool) -> Order {
        if self.flipping != NO_CARD {
            let i = self.flipping as usize;
            self.up &= !(1 << i);
            self.turn(i);
            self.flipping = NO_CARD;
        }
        self.left = self.left.saturating_sub(1);
        match self.step {
            Step::Drop if self.left == 0 => self.wait(Step::Reveal, REVEAL),
            Step::Reveal if self.left == 0 => self.enable(),
            Step::Play => self.check(),
            Step::Judge if self.left == 0 && self.matched => {
                self.slide_to(HIDDEN);
                self.matches += 1;
                self.step = Step::Release;
            }
            Step::Judge if self.left == 0 => {
                self.wait(Step::Wrong, 1.0);
                return Order::Wrong;
            }
            Step::Wrong if self.left == 0 => {
                self.enable();
                return Order::Close;
            }
            _ => {}
        }
        if self.step == Step::Release && !touching {
            self.step = if self.matches == PAIRS { Step::Done } else { Step::Drain };
            return Order::Open;
        }
        if self.step == Step::Drain && self.drained(life) {
            self.slide_to(SHOWN);
            self.enable();
            return Order::Close;
        }
        Order::None
    }

    /// Fija lo que vio la fisica: lo que cambie despues cuenta en el cuadro siguiente.
    pub fn settle(&mut self) {
        self.seen = (self.y, self.on);
    }

    /// Carta a tiro de un parry (centro del avion y radio).
    pub fn within(&self, x: f32, y: f32, r: f32) -> Option<usize> {
        let (top, on) = self.seen;
        let reach = (r + CARD_R) * (r + CARD_R);
        (0..N_CARDS).filter(|i| on & (1 << i) != 0).find(|&i| {
            let (cx, cy) = center(i, top);
            (cx - x) * (cx - x) + (cy + CARD_DY - y) * (cy + CARD_DY - y) <= reach
        })
    }

    /// Parry: marca la carta y dice donde esta.
    pub fn parry(&mut self, x: f32, y: f32, r: f32) -> Option<(f32, f32)> {
        let (top, i) = (self.seen.0, self.within(x, y, r)?);
        self.flipping = i as u8;
        self.seen.1 &= !(1 << i);
        Some(center(i, top))
    }

    pub fn at(&self, i: usize) -> (f32, f32) {
        center(i, self.y)
    }

    /// Lo que puede tocar un parry, como `within`.
    pub(super) fn shapes(&self, out: &mut Shapes) {
        let (top, on) = self.seen;
        for (x, y) in (0..N_CARDS).filter(|i| on & (1 << i) != 0).map(|i| center(i, top)) {
            out.parry_circle(x, y + CARD_DY, CARD_R);
        }
    }

    /// La carta `i` se puede voltear (lleva su punto rosa).
    pub fn open_to_parry(&self, i: usize) -> bool {
        self.on & (1 << i) != 0
    }

    /// Acaba de salir una pareja.
    #[cfg(test)]
    pub fn pair_up(&mut self) {
        self.step_slide(SLIDE);
        self.step_slide(SLIDE);
        (self.step, self.left, self.matched) = (Step::Judge, 1, true);
    }

    #[cfg(test)]
    pub fn hurry(&mut self, frames: u16) {
        self.left = frames;
    }
}
