//! Conservative X buckets shared by Forest and Tree. The exact tests remain
//! BoxCast and circle_hits_box. Preserve scene order even across bucket edges.
use super::{COL_CAM_LEFT, COL_CAM_RIGHT, COL_LEVEL_GROUND, GROUND, WALL, Dir};
use super::super::scene_gen::{COLLIDERS, LEVEL_BOTTOM_ENABLED, MOVERS, MOSQS};

const WORDS: usize = (COLLIDERS.len() + 3).div_ceil(32);
const BINS: usize = 108;
const SOLID: usize = 3;
type Bits = [u32; WORDS];

// Saturated end bins also contain everything beyond the indexed interval.
const fn bucket(x: f32) -> usize {
    let b = ((x + 1024.0) * (1.0 / 256.0)) as usize;
    if b < BINS { b } else { BINS - 1 }
}

static INDEX: [[Bits; BINS]; 4] = {
    let mut index = [[[0; WORDS]; BINS]; 4];
    let mut i = 0;
    while i < COLLIDERS.len() {
        let c = &COLLIDERS[i];
        // |cos|*hw + |sin|*hh <= hw + hh. Sag only changes Y.
        let radius = c.hw + (if c.rot == 0.0 { 0.0 } else { c.hh }) + 1.0;
        // Cover spawn AND the whole tween, not just the current position.
        // Mosquito platforms move only vertically. Preserve the original
        // collider order when multiple paths intersect a bucket.
        let mut x = c.cx;
        let mut span = radius;
        if c.mover >= 0 {
            let j = c.mover as usize;
            if j < MOVERS.len() {
                let m = &MOVERS[j];
                x += m.ox;
                span += m.p0.0.abs() + m.p1.0.abs();
            } else {
                let q = &MOSQS[j - MOVERS.len()];
                x += q.x + q.plat.0;
            }
        }
        let mut b = bucket(x - span);
        let end = bucket(x + span);
        while b <= end {
            let bit = 1 << (i % 32);
            index[c.kind as usize][b][i / 32] |= bit;
            if !c.platform {
                index[SOLID][b][i / 32] |= bit;
            }
            b += 1;
        }
        i += 1;
    }
    let mut b = 0;
    while b < BINS {
        let mut id = COL_CAM_LEFT;
        while id <= COL_CAM_RIGHT {
            let j = id as usize;
            index[WALL as usize][b][j / 32] |= 1 << (j % 32);
            index[SOLID][b][j / 32] |= 1 << (j % 32);
            id += 1;
        }
        if LEVEL_BOTTOM_ENABLED {
            let j = COL_LEVEL_GROUND as usize;
            index[GROUND as usize][b][j / 32] |= 1 << (j % 32);
            index[SOLID][b][j / 32] |= 1 << (j % 32);
        }
        b += 1;
    }
    index
};

pub(crate) struct Candidates {
    bits: Bits,
    word: usize,
}

impl Iterator for Candidates {
    type Item = i16;
    #[inline]
    fn next(&mut self) -> Option<i16> {
        while self.word < WORDS {
            let bits = &mut self.bits[self.word];
            if *bits != 0 {
                let id = self.word * 32 + bits.trailing_zeros() as usize;
                *bits &= *bits - 1;
                return Some(id as i16);
            }
            self.word += 1;
        }
        None
    }
}

#[inline]
fn range(kind: usize, left: f32, right: f32) -> Candidates {
    // One pixel covers CAST_SKIN, the half-pixel leading face and f32 rounding.
    let lo = bucket(left - 1.0);
    let hi = bucket(right + 1.0);
    let mut bits = INDEX[kind][lo];
    for b in lo + 1..=hi {
        for (dst, src) in bits.iter_mut().zip(&INDEX[kind][b]) {
            *dst |= *src;
        }
    }
    Candidates { bits, word: 0 }
}

#[inline]
pub(crate) fn cast(kind: u8, d: Dir, x: f32, half_lat: f32, max: f32) -> Candidates {
    let (l, r) = match d {
        Dir::Left => (x - max, x),
        Dir::Right => (x, x + max),
        Dir::Down | Dir::Up => (x - half_lat, x + half_lat),
    };
    range(kind as usize, l, r)
}

#[inline]
pub(crate) fn solids(x: f32, r: f32) -> Candidates {
    range(SOLID, x - r, x + r)
}

#[test]
fn moving_colliders_cover_spawn_and_full_path() {
    let mut movers = super::super::movers::init_movers();
    for _ in 0..600 {
        for (i, c) in COLLIDERS.iter().enumerate().filter(|(_, c)| c.mover >= 0) {
            let x = c.cx + movers[c.mover as usize].x;
            for edge in [x - c.hw, x, x + c.hw] {
                assert!(range(c.kind as usize, edge, edge).any(|id| id as usize == i));
            }
        }
        for (m, s) in MOVERS.iter().zip(&mut movers) {
            super::super::movers::step_mover(m, s, 1.0 / 60.0);
        }
    }
}
