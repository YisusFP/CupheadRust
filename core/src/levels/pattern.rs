//! Mazo de patrones: elige cual de los ataques de un jefe toca despues sin escribir `rand_int` + `if` cada vez.
//! Tres modos, con el mismo azar que el resto de los jefes (`rand_int` sobre el rng del core, determinista):
//! - `Sequential`: 0, 1, 2, ..., n-1 y vuelve a empezar (no gasta azar);
//! - `NoRepeat`: al azar pero nunca el mismo dos veces seguidas;
//! - `Bag`: bolsa barajada (Fisher-Yates): salen los n patrones antes de repetir alguno, y el primero de una
//!   bolsa nueva nunca es el ultimo de la anterior.
//!
//! Nota: `rand.rs` mantiene `next_rand` privado, asi que el mazo usa `rand_int`, que lo envuelve.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::rand::rand_int;

/// Patrones maximos de un mazo.
pub const MAX_PATTERNS: usize = 16;

const NONE: u8 = u8::MAX;

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum DeckMode {
    Sequential,
    NoRepeat,
    Bag,
}

#[derive(Clone, Copy, Debug)]
pub struct PatternDeck {
    n: u8,
    mode: DeckMode,
    last: u8,
    /// Sequential: siguiente indice. Bag: cuantos de la bolsa ya salieron (`n` = bolsa vacia).
    pos: u8,
    bag: [u8; MAX_PATTERNS],
}

impl PatternDeck {
    /// Mazo de `n` patrones (1..=16).
    pub const fn new(n: u8, mode: DeckMode) -> Self {
        let n = if n < 1 {
            1
        } else if n > MAX_PATTERNS as u8 {
            MAX_PATTERNS as u8
        } else {
            n
        };
        let pos = match mode {
            DeckMode::Bag => n,
            _ => 0,
        };
        PatternDeck { n, mode, last: NONE, pos, bag: [0; MAX_PATTERNS] }
    }

    pub const fn len(&self) -> usize {
        self.n as usize
    }

    /// Ultimo patron entregado (`None` si todavia no sale ninguno).
    pub fn last(&self) -> Option<u8> {
        (self.last != NONE).then_some(self.last)
    }

    /// Vuelve al estado inicial (cambio de fase: la secuencia o la bolsa empiezan de cero).
    pub fn reset(&mut self) {
        *self = PatternDeck::new(self.n, self.mode);
    }

    /// Cambia de modo y empieza de cero.
    pub fn set_mode(&mut self, mode: DeckMode) {
        *self = PatternDeck::new(self.n, mode);
    }

    /// Siguiente patron (0..n).
    pub fn next(&mut self, rng: &mut u32) -> u8 {
        let n = self.n;
        let pick = if n == 1 {
            0
        } else {
            match self.mode {
                DeckMode::Sequential => {
                    let p = self.pos;
                    self.pos = if p + 1 >= n { 0 } else { p + 1 };
                    p
                }
                DeckMode::NoRepeat => {
                    if self.last == NONE {
                        rand_int(rng, 0, n as i32) as u8
                    } else {
                        // se sortea entre los n-1 distintos del ultimo y se salta el hueco que deja
                        let r = rand_int(rng, 0, n as i32 - 1) as u8;
                        if r >= self.last { r + 1 } else { r }
                    }
                }
                DeckMode::Bag => {
                    if self.pos >= n {
                        self.refill(rng);
                    }
                    let p = self.bag[self.pos as usize];
                    self.pos += 1;
                    p
                }
            }
        };
        self.last = pick;
        pick
    }

    fn refill(&mut self, rng: &mut u32) {
        let n = self.n as usize;
        for (i, b) in self.bag.iter_mut().take(n).enumerate() {
            *b = i as u8;
        }
        for i in (1..n).rev() {
            let j = rand_int(rng, 0, i as i32 + 1) as usize;
            self.bag.swap(i, j);
        }
        if self.last != NONE && self.bag[0] == self.last {
            self.bag.swap(0, 1);
        }
        self.pos = 0;
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn sequential_cycles_and_spends_no_randomness() {
        let mut d = PatternDeck::new(3, DeckMode::Sequential);
        let mut rng = 77u32;
        let out: [u8; 7] = core::array::from_fn(|_| d.next(&mut rng));
        assert_eq!(out, [0, 1, 2, 0, 1, 2, 0]);
        assert_eq!(rng, 77);
        assert_eq!(d.last(), Some(0));
        d.reset();
        assert_eq!((d.last(), d.next(&mut rng)), (None, 0));
    }

    #[test]
    fn no_repeat_never_repeats_and_reaches_every_pattern() {
        let mut d = PatternDeck::new(4, DeckMode::NoRepeat);
        let mut rng = 12345u32;
        let (mut prev, mut seen) = (255u8, [0u32; 4]);
        for _ in 0..400 {
            let p = d.next(&mut rng);
            assert!(p < 4 && p != prev, "p={p} prev={prev}");
            seen[p as usize] += 1;
            prev = p;
        }
        assert!(seen.iter().all(|&c| c > 40), "{seen:?}");
    }

    #[test]
    fn bag_serves_every_pattern_once_per_round_and_never_repeats_across_rounds() {
        let mut d = PatternDeck::new(5, DeckMode::Bag);
        let mut rng = 987_654u32;
        let mut prev = 255u8;
        let mut orders = [[0u8; 5]; 40];
        for round in orders.iter_mut() {
            let mut hit = [false; 5];
            for slot in round.iter_mut() {
                let p = d.next(&mut rng);
                assert!(!hit[p as usize], "repetido dentro de la bolsa");
                assert_ne!(p, prev, "repite justo al cambiar de bolsa");
                hit[p as usize] = true;
                *slot = p;
                prev = p;
            }
            assert!(hit.iter().all(|&h| h));
        }
        // las bolsas no son siempre la misma permutacion
        assert!(orders.iter().any(|o| *o != orders[0]));
    }

    #[test]
    fn same_seed_same_sequence_and_tiny_decks_are_safe() {
        let run = |seed: u32| {
            let mut d = PatternDeck::new(6, DeckMode::Bag);
            let mut rng = seed;
            core::array::from_fn::<u8, 20, _>(|_| d.next(&mut rng))
        };
        assert_eq!(run(5), run(5));
        assert_ne!(run(5), run(6));
        for mode in [DeckMode::Sequential, DeckMode::NoRepeat, DeckMode::Bag] {
            let mut d = PatternDeck::new(1, mode);
            let mut rng = 1u32;
            assert!((0..10).all(|_| d.next(&mut rng) == 0));
        }
        assert_eq!(PatternDeck::new(0, DeckMode::Bag).len(), 1);
        assert_eq!(PatternDeck::new(200, DeckMode::Bag).len(), MAX_PATTERNS);
    }
}
