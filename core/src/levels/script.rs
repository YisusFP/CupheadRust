//! Listas de texto de los `LevelProperties` de Unity ("3.3,2.4,3.5" o "R,B,R,P"), leidas como lo hacen sus corrutinas:
//! `GetRandom().Split(',')`, un lugar al azar para empezar y de ahi en orden, dando la vuelta.
//!
//! Los valores se quedan como texto, igual que en el C#: se comparan a simple vista y no hay que contarlos.
//!
//! ```text
//! const ESPERAS: &[&str] = &["3.3,2.4,3.5", "2,1.5"];
//! self.esperas = Cue::start(ESPERAS, rng);               // elige lista y lugar
//! self.falta = self.esperas.next_num(ESPERAS);           // el que sigue
//! ```
//! Para elegir entre ataques sin lista de Unity esta `PatternDeck`.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::rand::rand_int;

/// Por donde va una lista.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Cue {
    line: u8,
    at: u8,
}

impl Cue {
    /// Elige una de las listas y un lugar al azar para empezar (hasta 256 listas de 256 valores).
    pub fn start(lines: &[&str], rng: &mut u32) -> Self {
        Self::start_every(lines, 1, rng)
    }

    /// Empieza en un multiplo de `step`, para listas hechas de tandas de `step` valores.
    pub fn start_every(lines: &[&str], step: u8, rng: &mut u32) -> Self {
        let line = rand_int(rng, 0, lines.len() as i32) as usize;
        let n = lines.get(line).map_or(0, |l| l.split(',').count()) as i32;
        let step = step.max(1);
        Cue { line: line as u8, at: rand_int(rng, 0, n / step as i32) as u8 * step }
    }

    /// El valor que sigue (vacio si no hay listas). `lines` debe ser la misma con la que empezo.
    pub fn next(&mut self, lines: &[&'static str]) -> &'static str {
        let Some(line) = lines.get(self.line as usize) else { return "" };
        let item = line.split(',').nth(self.at as usize).unwrap_or("");
        self.at = if (self.at as usize + 1) < line.split(',').count() { self.at + 1 } else { 0 };
        item
    }

    pub fn next_num(&mut self, lines: &[&'static str]) -> f32 {
        num(self.next(lines))
    }
}

/// `Parser.FloatTryParse`: 0 si no es un numero.
pub fn num(s: &str) -> f32 {
    s.trim().parse().unwrap_or(0.0)
}

/// Los numeros de una tanda: `-` y `,` separan igual ("1-2-3" son tres a la vez).
pub fn nums(s: &'static str) -> impl Iterator<Item = f32> {
    s.split([',', '-']).map(num)
}

/// Si el token es una espera de Unity con prefijo `'D'` (p. ej. `"D0.5"`), devuelve sus segundos.
pub fn parse_wait_token(token: &str) -> Option<f32> {
    token.trim().strip_prefix('D').map(num)
}

/// Elige `K` indices distintos en `0..n` sin asignar memoria (mezcla parcial Fisher-Yates).
pub fn pick_distinct_indices<const K: usize>(n: usize, rng: &mut u32) -> [usize; K] {
    let mut out = [0usize; K];
    if n == 0 {
        return out;
    }
    let mut pool = [0usize; 32];
    let len = n.min(pool.len());
    for (i, slot) in pool.iter_mut().take(len).enumerate() {
        *slot = i;
    }
    let take = K.min(len);
    for i in 0..take {
        let j = i + rand_int(rng, 0, (len - i) as i32) as usize;
        pool.swap(i, j);
        out[i] = pool[i];
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::collections::BTreeSet;
    use std::vec::Vec;

    #[test]
    fn lists_start_anywhere_and_volleys_at_their_first_value() {
        let list = ["0,1,2,3,4,5,6,7"];
        let (mut any, mut pairs) = (BTreeSet::new(), BTreeSet::new());
        for mut rng in 1..200u32 {
            any.insert(Cue::start(&list, &mut rng).next_num(&list) as i32);
            let mut cue = Cue::start_every(&list, 2, &mut rng);
            let first = cue.next_num(&list);
            pairs.insert(first as i32);
            for i in 1..20 {
                assert_eq!(cue.next_num(&list), (first + i as f32) % 8.0, "sigue en orden y da la vuelta");
            }
        }
        assert!(any.len() == 8 && pairs.into_iter().eq([0, 2, 4, 6]));
    }

    #[test]
    fn it_picks_one_list_and_stays_in_it() {
        let lists = ["a,b", "c", "d,e,f"];
        let mut seen = BTreeSet::new();
        for mut rng in 1..200u32 {
            let mut cue = Cue::start(&lists, &mut rng);
            let got: BTreeSet<_> = (0..9).map(|_| cue.next(&lists)).collect();
            assert!(lists.iter().any(|l| l.split(',').collect::<BTreeSet<_>>() == got), "{got:?}");
            seen.extend(got);
        }
        assert_eq!(seen.len(), 6);
    }

    #[test]
    fn odd_text_never_panics() {
        let mut rng = 1;
        let mut none = Cue::start(&[], &mut rng);
        assert_eq!((none.next(&[]), none.next_num(&[])), ("", 0.0));
        let mut empty = Cue::start_every(&[""], 0, &mut rng);
        assert_eq!(empty.next_num(&[""]), 0.0);
        assert_eq!((num(" 1.5 "), num("x"), num("")), (1.5, 0.0, 0.0));
        assert_eq!(nums("1-2,3.5").collect::<Vec<_>>(), [1.0, 2.0, 3.5]);
        assert_eq!(parse_wait_token("D0.3"), Some(0.3));
        assert_eq!(parse_wait_token("120"), None);
        let picked = pick_distinct_indices::<3>(5, &mut rng);
        assert!(picked[0] != picked[1] && picked[1] != picked[2] && picked[0] != picked[2]);
        assert!(picked.iter().all(|&i| i < 5));
    }
}
