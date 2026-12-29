//! Mejor tiempo de cada categoria, tal como va en `speedrun.dat`, y el texto del cronometro.
use super::categories::*;
use super::run::*;
use super::stages::*;

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Record {
    /// Categoria, dificultad, tabla NMG y nivel (solo en niveles sueltos), un byte cada uno.
    pub key: u32,
    /// Sin cargas; en niveles sueltos, tiempo de la tarjeta.
    pub ms: u32,
    pub rta_ms: u32,
    pub split_ms: [u32; STAGE_COUNT],
    pub split_stage: [u8; STAGE_COUNT],
    pub splits: u8,
    pub pad: [u8; 3],
    pub check: u32,
}

const _: () = assert!(core::mem::size_of::<Record>() == 160);

/// `speedrun_delta` cuando la marca no tiene ese parcial.
pub const NO_DELTA: i32 = i32::MIN;

impl Record {
    /// La marca de una carrera terminada y sin faltas.
    pub fn of(run: &Run) -> Option<Record> {
        if run.state != RUN_DONE || run.fault != FAULT_NONE {
            return None;
        }
        let stage = if run.cat().start == Start::Card { run.stage } else { NO_STAGE };
        let mut r = Record {
            key: u32::from_le_bytes([run.category, run.difficulty, run.nmg, stage]),
            ms: run.final_ms,
            rta_ms: run.final_rta_ms,
            split_ms: run.split_ms,
            split_stage: run.split_stage,
            splits: run.splits,
            pad: [0; 3],
            check: 0,
        };
        r.check = r.checksum();
        Some(r)
    }

    fn checksum(&self) -> u32 {
        let mut h = 0x811C_9DC5u32; // FNV-1a
        let mut add = |b: u8| h = (h ^ b as u32).wrapping_mul(0x0100_0193);
        for w in [self.key, self.ms, self.rta_ms].iter().chain(&self.split_ms) {
            w.to_le_bytes().into_iter().for_each(&mut add);
        }
        self.split_stage.iter().chain([&self.splits]).for_each(|&b| add(b));
        h
    }

    /// Rechaza un archivo cortado o danado.
    pub fn valid(&self) -> bool {
        let [category, ..] = self.key.to_le_bytes();
        (category as usize) < CATEGORIES.len()
            && self.splits as usize <= STAGE_COUNT
            && self.split_stage[..self.splits as usize].iter().all(|&s| (s as usize) < STAGE_COUNT)
            && self.check == self.checksum()
    }

    pub fn beats(&self, old: &Record) -> bool {
        self.key == old.key && (self.ms, self.rta_ms) < (old.ms, old.rta_ms)
    }

    /// Diferencia del ultimo parcial contra esta marca, en el mismo nivel aunque el orden cambie.
    pub fn delta(&self, run: &Run) -> i32 {
        let Some(last) = (run.splits as usize).checked_sub(1) else { return NO_DELTA };
        let mine = &self.split_stage[..(self.splits as usize).min(STAGE_COUNT)];
        match mine.iter().position(|&s| s == run.split_stage[last]) {
            Some(i) => run.split_ms[last].wrapping_sub(self.split_ms[i]) as i32,
            None => NO_DELTA,
        }
    }
}

/// `9.876`, `1:02.345` o `1:02:03.456`, terminado en 0. Devuelve los bytes escritos sin contar el 0.
pub fn format_time(ms: u32, out: &mut [u8; 16]) -> usize {
    let (h, m, s) = (ms / 3_600_000, ms / 60_000 % 60, ms / 1000 % 60);
    let mut n = 0;
    let mut put = |b: u8| {
        out[n] = b;
        n += 1;
    };
    let digit = |v: u32| b'0' + (v % 10) as u8;
    if h > 0 {
        [1000, 100, 10, 1].iter().filter(|&&d| d == 1 || h >= d).for_each(|d| put(digit(h / d)));
        put(b':');
    }
    if h > 0 || m > 0 {
        if h > 0 || m >= 10 {
            put(digit(m / 10));
        }
        put(digit(m));
        put(b':');
    }
    if h > 0 || m > 0 || s >= 10 {
        put(digit(s / 10));
    }
    put(digit(s));
    put(b'.');
    [100, 10, 1].iter().for_each(|d| put(digit(ms / d)));
    out[n] = 0;
    n
}
