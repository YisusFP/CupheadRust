//! Lee las listas de texto de Unity ("3.3,2.4,3.5") como las corrutinas: `GetRandom().Split(',')`, un lugar al azar para
//! empezar y de ahi en orden, dando la vuelta.
use super::super::common::rand_int;

/// Por donde va una lista.
#[derive(Clone, Copy, Debug, Default)]
pub struct Cue {
    line: u8,
    at: u8,
}

impl Cue {
    pub fn start(lines: &[&str], rng: &mut u32) -> Self {
        Self::start_every(lines, 1, rng)
    }

    /// Empieza en un multiplo de `step` (tandas de varios valores seguidos).
    pub fn start_every(lines: &[&str], step: u8, rng: &mut u32) -> Self {
        let line = rand_int(rng, 0, lines.len() as i32) as usize;
        let n = lines[line].split(',').count() as i32;
        Cue { line: line as u8, at: rand_int(rng, 0, n / step as i32) as u8 * step }
    }

    pub fn next(&mut self, lines: &[&'static str]) -> &'static str {
        let line = lines[self.line as usize % lines.len()];
        let item = line.split(',').nth(self.at as usize).unwrap_or("");
        self.at = if (self.at as usize + 1) < line.split(',').count() { self.at + 1 } else { 0 };
        item
    }

    pub fn next_num(&mut self, lines: &[&'static str]) -> f32 {
        num(self.next(lines))
    }
}

pub fn num(s: &str) -> f32 {
    s.trim().parse().unwrap_or(0.0)
}

/// Numeros de una tanda: `-` y `,` separan igual.
pub fn nums(s: &'static str) -> impl Iterator<Item = f32> {
    s.split([',', '-']).map(num)
}
