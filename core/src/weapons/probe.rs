//! PSP main thread only. Opt in from Live, no change to GameState layout.
use super::loadout::{active_weapon, ws_ref};
use crate::types::*;
use core::sync::atomic::{AtomicBool, AtomicU32, Ordering::Relaxed};

unsafe extern "C" {
    fn sceKernelGetSystemTimeLow() -> u32;
}
static ENABLED: AtomicBool = AtomicBool::new(false);
static TIME: AtomicU32 = AtomicU32::new(0);
static GROUND: AtomicU32 = AtomicU32::new(0);
static TARGET: AtomicU32 = AtomicU32::new(0);
static PROBES: AtomicU32 = AtomicU32::new(0);
static TICK: AtomicU32 = AtomicU32::new(0);

// Sample only one tick in eight to limit timer overhead at low clocks.
pub fn sampling() -> bool {
    ENABLED.load(Relaxed) && TICK.load(Relaxed) % 8 == 0
}
pub fn now() -> u32 {
    unsafe { sceKernelGetSystemTimeLow() }
}
pub fn record(before: u32, middle: u32) {
    let end = now();
    GROUND.store(GROUND.load(Relaxed).wrapping_add(middle.wrapping_sub(before)), Relaxed);
    TARGET.store(TARGET.load(Relaxed).wrapping_add(end.wrapping_sub(middle)), Relaxed);
    PROBES.store(PROBES.load(Relaxed) + 1, Relaxed);
}

pub fn start(state: &GameState) -> Option<u32> {
    (state.level_id == LEVEL_TREE && ENABLED.load(Relaxed))
        .then(|| unsafe { sceKernelGetSystemTimeLow() })
}
pub fn finish(start: Option<u32>) {
    if let Some(t) = start {
        let dt = unsafe { sceKernelGetSystemTimeLow() }.wrapping_sub(t);
        TIME.store(TIME.load(Relaxed).wrapping_add(dt), Relaxed);
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn live_weapon_begin() {
    TIME.store(0, Relaxed);
    TICK.store(TICK.load(Relaxed).wrapping_add(1), Relaxed);
    GROUND.store(0, Relaxed);
    TARGET.store(0, Relaxed);
    PROBES.store(0, Relaxed);
    ENABLED.store(true, Relaxed);
}

/// Seven u32 values after a simulation tick. No pointers retained.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn live_weapon_end_v2(s: &GameState, out: &mut [u32; 7]) {
    ENABLED.store(false, Relaxed);
    let w = ws_ref(s);
    let mut spread = 0;
    let mut total = 0;
    for shot in &w.pool.shots {
        if shot.active {
            total += 1;
            spread += u32::from(shot.ex || shot.radius == 24.0);
        }
    }
    macro_rules! count {
        ($($pool:expr),*) => {
            $(total += $pool.iter().filter(|b| b.active).count() as u32;)*
        };
    }
    count!(s.bullets, s.ex_bullets, w.homings, w.homing_ex, w.bouncers,
           w.bouncer_ex, w.charge_ex, w.boomerangs, w.boomerang_ex);
    *out = [active_weapon(s) as u32, total, spread, TIME.load(Relaxed),
            PROBES.load(Relaxed), GROUND.load(Relaxed), TARGET.load(Relaxed)];
}
