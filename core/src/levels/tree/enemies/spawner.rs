//! BeetleHandler del arbol: PlatformingLevelEnemySpawner/TreePlatformingLevelBeetleSpawner (rectangulos de inicio y
//! fin, loop_cr con Spawn -> Activate al azar) y el paso de sus escarabajos.

#[cfg(test)]
use super::BEETLE_SYNC;
use super::Enemies;
use super::beetle;
use super::cr::UWait;
use super::data::*;
use super::util::{cam_bounds, rnd, rnd_int};
use crate::levels::tree::game::ForestGame;

/// PlatformingLevelEnemySpawner del BeetleHandler: started/ended por sus rectangulos y loop_cr.
#[derive(Clone, Copy, Default)]
pub struct BeetleSpawner {
    pub started: bool,
    pub ended: bool,
    /// loop_cr: WaitForSeconds en curso (inicial o entre Spawn).
    pub wait: Option<UWait>,
}

/// (activar, matar) del arnes en este tick, o None en el juego.
fn beetle_sync() -> Option<(i32, u32)> {
    #[cfg(test)]
    {
        if let Some(v) = BEETLE_SYNC.with(|c| c.get()) {
            BEETLE_SYNC.with(|c| c.set(Some((-1, 0)))); // una sola vez por tick (puede haber 2 Update)
            return Some(v);
        }
    }
    None
}

/// BeetleSpawner (Update: rectangulos; loop_cr: WaitForSeconds y Spawn -> Activate al azar) y los escarabajos.
pub(super) fn beetles_update(en: &mut Enemies, g: &ForestGame, pc: (f32, f32), dt: f32) {
    let d = &BEETLE_SPAWNER;
    let rect = |r: (f32, f32, f32, f32)| {
        let (x0, y0) = (r.0 + d.x - r.2 * 0.5, r.1 + d.y - r.3 * 0.5);
        pc.0 >= x0 && pc.0 < x0 + r.2 && pc.1 >= y0 && pc.1 < y0 + r.3
    };
    let sync = beetle_sync();
    let mut pause_kill = 0u32;
    let sp = &mut en.beetle_sp;
    if rect(d.start) && !sp.started {
        sp.started = true;
        sp.wait = Some(UWait::start(rnd(&mut en.rng, d.initial), dt)); // loop_cr: primera vuelta ya
    }
    if rect(d.stop) && sp.started && !sp.ended {
        sp.ended = true;
        sp.wait = None; // StopAllCoroutines
    }
    match sync {
        Some((act, kill)) => {
            if act >= 0 {
                beetle::activate(&mut en.beetles[act as usize], &BEETLES[act as usize]);
            }
            for (i, b) in en.beetles.iter_mut().enumerate() {
                if kill & (1 << i) != 0 {
                    beetle::die(b);
                }
            }
            pause_kill = kill >> 16;
        }
        None => {
            if let Some(mut w) = sp.wait {
                if w.poll(dt) {
                    // Spawn(): Activate() con Random.Range(0, beetles.Length); si ya esta activo no hace nada
                    let k = rnd_int(&mut en.rng, 0, BEETLES.len() as i32) as usize;
                    beetle::activate(&mut en.beetles[k], &BEETLES[k]);
                    w = UWait::start(rnd(&mut en.rng, d.delay), dt);
                }
                sp.wait = Some(w);
            }
        }
    }
    let cam = cam_bounds(&g.cam);
    for (i, (b, bd)) in en.beetles.iter_mut().zip(BEETLES.iter()).enumerate() {
        beetle::update(b, bd, cam, dt);
        if pause_kill & (1 << i) != 0 {
            // EX que abre la pausa: Die tras el Update y sin LateUpdate; el collider no cambia hasta que la pausa
            // acaba (Steam 151004 f3695-f3702)
            let col = b.col_on;
            beetle::die(b);
            b.col_on = col;
        }
    }
}

/// Cuadro en pausa (parry): solo las corrutinas de los escarabajos, con Delta 0.
pub(super) fn beetles_paused(en: &mut Enemies, g: &ForestGame) {
    let cam = cam_bounds(&g.cam);
    for (b, d) in en.beetles.iter_mut().zip(BEETLES.iter()) {
        beetle::coroutines(b, d, cam, 0.0);
    }
}
