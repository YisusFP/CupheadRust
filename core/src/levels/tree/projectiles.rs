//! Broad phase for Spread. Two intersecting bitsets instead of a dense 2D grid.
use super::{game, geom, motor, scene_gen::COLLIDERS};
use crate::types::GameState;

const WORDS: usize = COLLIDERS.len().div_ceil(32);
type Mask = [u32; WORDS];
const PAD: f32 = 32.0;

const fn cell<const N: usize>(v: f32) -> usize {
    let i = ((v + 1024.0) / 256.0) as usize;
    if i < N { i } else { N - 1 }
}

const fn index<const N: usize>(vertical: bool) -> [Mask; N] {
    let mut table = [[0; WORDS]; N];
    let mut i = 0;
    while i < COLLIDERS.len() {
        let c = &COLLIDERS[i];
        if !c.platform {
            let dynamic = c.mover >= 0 || (vertical && c.sag != 0.0);
            let center = if vertical { c.cy } else { c.cx };
            let half = if c.rot != 0.0 { c.hw + c.hh } else if vertical { c.hh } else { c.hw };
            let mut b = if dynamic { 0 } else { cell::<N>(center - half - PAD - 1.0) };
            let last = if dynamic { N - 1 } else { cell::<N>(center + half + PAD + 1.0) };
            while b <= last {
                table[b][i / 32] |= 1 << (i % 32);
                b += 1;
            }
        }
        i += 1;
    }
    table
}
static X: [Mask; 96] = index(false);
static Y: [Mask; 36] = index(true);

#[derive(Default)]
pub(crate) struct Batch {
    key: usize,
    mask: Mask,
}

// Index by scene collider, not by a hash of the angle. All instances of
// this level use the same immutable geometry. Parallel test initializations
// compute the same bits, with release/acquire publishing the complete table.
use core::sync::atomic::{AtomicBool, AtomicU32, Ordering};
static READY: AtomicBool = AtomicBool::new(false);
static AXES: [[AtomicU32; 2]; COLLIDERS.len()] =
    [const { [AtomicU32::new(0), AtomicU32::new(0)] }; COLLIDERS.len()];

fn trig(rad: f32) -> (f32, f32) {
    (crate::math::sinf(rad), crate::math::cosf(rad))
}

pub(super) fn prepare() {
    if READY.load(Ordering::Acquire) {
        return;
    }
    for (c, pair) in COLLIDERS.iter().zip(&AXES) {
        if c.rot != 0.0 {
            let (s, co) = trig(c.rot * (core::f32::consts::PI / 180.0));
            pair[0].store(s.to_bits(), Ordering::Relaxed);
            pair[1].store(co.to_bits(), Ordering::Relaxed);
        }
    }
    READY.store(true, Ordering::Release);
}

#[inline]
pub(super) fn axes(id: usize, rad: f32) -> (f32, f32) {
    // Synthetic camera and floor colliders are not scene entries.
    if id >= AXES.len() || !READY.load(Ordering::Acquire) {
        return trig(rad);
    }
    let pair = &AXES[id];
    (f32::from_bits(pair[0].load(Ordering::Relaxed)), f32::from_bits(pair[1].load(Ordering::Relaxed)))
}

impl Batch {
    pub(crate) fn hits(&mut self, state: &GameState, x: f32, y: f32, r: f32) -> bool {
        if r > PAD {
            return super::projectile_hits_solid(state, x, y, r);
        }
        let (a, b) = (cell::<96>(x), cell::<36>(y));
        let key = 1 + a + b * X.len();
        if self.key != key {
            self.key = key;
            for i in 0..WORDS {
                self.mask[i] = X[a][i] & Y[b][i];
            }
        }
        let g = game::game_ref(state);
        for word in 0..WORDS {
            let mut bits = self.mask[word];
            while bits != 0 {
                let i = (word * 32 + bits.trailing_zeros() as usize) as i16;
                bits &= bits - 1;
                if !g.col_enabled(i) { continue; }
                let (c, dx, dy) = motor::collider(g, i);
                if geom::circle_with_axes(&c, dx, dy, x, y, r, |rad| axes(i as usize, rad)) {
                    return true;
                }
            }
        }
        // Camera walls and the optional level floor follow the simulation.
        let end = if super::scene_gen::LEVEL_BOTTOM_ENABLED { motor::COL_LEVEL_GROUND } else { motor::COL_CAM_RIGHT };
        for i in motor::COL_CAM_LEFT..=end {
            let (c, dx, dy) = motor::collider(g, i);
            if geom::circle_hits_box(&c, dx, dy, x, y, r) { return true; }
        }
        false
    }
}

#[test]
fn spread_matches_original_scene_and_camera() {
    let mut storage = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    super::init_projectile_test(storage.as_mut_ptr(), 7);
    let state = unsafe { storage.assume_init_mut() };
    let mut batch = Batch::default();
    for c in &COLLIDERS {
        let cam = &mut game::game(state).cam;
        cam.x = c.cx;
        cam.y = c.cy;
        cam.pit_cam_y = c.cy;
        state.cam_x = c.cx;
        for x in [c.cx, c.cx - c.hw, c.cx + c.hw + 24.0, c.cx + 640.0, c.cx - 640.0] {
            for y in [c.cy, c.cy - c.hh, c.cy + c.hh + 24.0] {
                for r in [24.0, 32.0, 50.0] {
                    assert_eq!(batch.hits(state,x,y,r),super::projectile_hits_solid(state,x,y,r));
                }
            }
        }
    }
    for x in (0..21504).step_by(256) {
        for offset in [-0.01, 0.0, 0.01] {
            for y in (-512..6912).step_by(256) {
                let (x,y) = (x as f32 + offset, y as f32 + offset);
                assert_eq!(batch.hits(state,x,y,24.0),super::projectile_hits_solid(state,x,y,24.0));
            }
        }
    }
}

#[test]
fn every_ramp_matches_uncached_trigonometry() {
    prepare();
    prepare();
    for (i, c) in COLLIDERS.iter().enumerate().filter(|(_, c)| c.rot != 0.0) {
        let rad = c.rot * (core::f32::consts::PI / 180.0);
        let (s, co) = axes(i, rad);
        assert_eq!((s.to_bits(), co.to_bits()), (trig(rad).0.to_bits(), trig(rad).1.to_bits()));
        for (x, y) in geom::corners(c, 0.0, 0.0) {
            for delta in [23.99, 24.0, 24.01] {
                assert_eq!(
                    geom::circle_with_axes(c, 0.0, 0.0, x + delta, y, 24.0, |a| axes(i, a)),
                    geom::circle_hits_box(c, 0.0, 0.0, x + delta, y, 24.0)
                );
            }
        }
    }
}
