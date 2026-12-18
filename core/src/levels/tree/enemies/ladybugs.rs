//! TreePlatformingLevelLadybugSpawner (PlatformingLevelEnemySpawner) y las mariquitas vivas dentro del cuadro de los
//! enemigos del arbol. En el arnes la hora y el tipo de cada Spawn salen de Steam (LADYBUG_SYNC: Random.Range de las
//! demoras y del typeIndex inicial).

use super::Enemies;
use super::cr::UWait;
use super::data::*;
use super::ladybug::{self, LadyBug};
use super::util::{rnd, rnd_int};
use crate::levels::tree::game::ForestGame;

/// Mariquitas vivas a la vez (Steam 144823 f1140: siete).
pub const LADYBUGS: usize = 8;

#[derive(Clone, Copy, Default)]
pub struct LbSpawner {
    pub started: bool,
    pub ended: bool,
    /// loop_cr: WaitForSeconds en curso.
    pub waiting: bool,
    pub type_idx: u8,
    pub side_idx: u8,
    pub wait: UWait,
}

pub fn init(rng: &mut u32) -> [LbSpawner; LADYBUG_SPAWNERS.len()] {
    // Start: typeIndex y sideIndex al azar
    core::array::from_fn(|i| {
        let d = &LADYBUG_SPAWNERS[i];
        let type_idx = rnd_int(rng, 0, d.types.len() as i32) as u8;
        let side_idx = rnd_int(rng, 0, d.sides.len() as i32) as u8;
        LbSpawner { type_idx, side_idx, ..Default::default() }
    })
}

/// Solo el arnes sustituye los spawners por nacimientos registrados en Steam.
fn spawn_from_trace(_en: &mut Enemies, _g: &ForestGame) -> bool {
    #[cfg(test)]
    if let Some(list) = super::LADYBUG_SYNC.with(|c| c.borrow_mut().replace(Vec::new())) {
        for (ty, id, cam) in list {
            spawn(_en, _g, ty, id, Some(cam));
        }
        return true;
    }
    false
}

/// Spawn(): a la derecha de la camara (todos los sideString del arbol son L) a la altura de la camara, mirando a la
/// izquierda.
fn spawn(en: &mut Enemies, _g: &ForestGame, ty: u8, id: u8, cam: Option<(f32, f32)>) {
    if let Some(slot) = en.ladybugs.iter_mut().find(|b| !b.active) {
        *slot = ladybug::spawn(-1, ty, id);
        if let Some(c) = cam {
            slot.spawn_cam = c;
            slot.cam_set = true;
        }
    }
}

/// Update de los spawners (rectangulos y loop_cr) y de las mariquitas.
pub fn update(en: &mut Enemies, g: &ForestGame, pc: (f32, f32), dt: f32) {
    if !spawn_from_trace(en, g) {
        for i in 0..LADYBUG_SPAWNERS.len() {
            let d = &LADYBUG_SPAWNERS[i];
            let rect = |r: (f32, f32, f32, f32)| {
                let (x0, y0) = (r.0 + d.x - r.2 * 0.5, r.1 + d.y - r.3 * 0.5);
                pc.0 >= x0 && pc.0 < x0 + r.2 && pc.1 >= y0 && pc.1 < y0 + r.3
            };
            let mut sp = en.lb_spawners[i];
            // OnStartTriggerHit: StartCoroutine(loop_cr) corre hasta su primer WaitForSeconds
            let fresh = rect(d.start) && !sp.started;
            if fresh {
                sp.started = true;
                sp.waiting = true;
                sp.wait = UWait::start(rnd(&mut en.rng, d.initial), dt);
            }
            // OnStopTriggerHit: StopAllCoroutines
            if rect(d.stop) && sp.started && !sp.ended {
                sp.ended = true;
                sp.waiting = false;
            }
            if sp.waiting && !fresh && sp.wait.poll(dt) {
                // GS / GF salen por el lado de sideString; en el arbol todos son L, igual que BS / BF / P
                let ty = d.types[sp.type_idx as usize];
                spawn(en, g, ty, 0, None);
                sp.type_idx = ((sp.type_idx as usize + 1) % d.types.len()) as u8;
                sp.side_idx = ((sp.side_idx as usize + 1) % d.sides.len()) as u8;
                sp.wait = UWait::start(rnd(&mut en.rng, d.delay), dt);
            }
            en.lb_spawners[i] = sp;
        }
    }
    #[allow(unused_mut)]
    let mut cam = g.cam;
    // arnes: camara de Steam (el Update la ve tras moverse con el deltaTime de render, que la traza no graba)
    #[cfg(test)]
    if let Some((x, y)) = super::LADYBUG_VIEW.with(|c| c.get()) {
        (cam.x, cam.y, cam.shake) = (x, y, (0.0, 0.0));
    }
    for b in en.ladybugs.iter_mut() {
        #[cfg(test)]
        let was = b.active && !b.fresh && b.entered;
        ladybug::update(b, &cam);
        #[cfg(test)]
        if was {
            super::harness::harness_lb_fate(b, &cam);
        }
    }
}

/// FixedUpdate de las mariquitas.
pub fn fixed(en: &mut Enemies, g: &ForestGame, fdt: f32) {
    for b in en.ladybugs.iter_mut() {
        ladybug::fixed(b, g, fdt);
    }
}

/// Cuadro en pausa: solo corrutinas, con Delta 0. El loop_cr del spawner que ya cumplio su WaitForSeconds suelta su
/// mariquita igual (151004 f389: nace en la pausa del parry y no se mueve hasta que vuelve el FixedUpdate).
pub fn paused(en: &mut Enemies, g: &ForestGame) {
    if !spawn_from_trace(en, g) {
        for i in 0..LADYBUG_SPAWNERS.len() {
            let d = &LADYBUG_SPAWNERS[i];
            let mut sp = en.lb_spawners[i];
            if sp.waiting && sp.wait.poll(0.0) {
                let ty = d.types[sp.type_idx as usize];
                spawn(en, g, ty, 0, None);
                sp.type_idx = ((sp.type_idx as usize + 1) % d.types.len()) as u8;
                sp.side_idx = ((sp.side_idx as usize + 1) % d.sides.len()) as u8;
                sp.wait = UWait::start(rnd(&mut en.rng, d.delay), 0.0);
            }
            en.lb_spawners[i] = sp;
        }
    }
    for b in en.ladybugs.iter_mut() {
        ladybug::coroutines(b);
    }
}

/// Bala del jugador contra las mariquitas: indice de la tocada.
pub fn bullet(en: &Enemies, c: (f32, f32, f32)) -> Option<usize> {
    en.ladybugs.iter().position(|b| {
        if !b.active || b.fresh {
            return false;
        }
        let (x, y, r) = ladybug::circle(b);
        (x - c.0) * (x - c.0) + (y - c.1) * (y - c.1) <= (r + c.2) * (r + c.2)
    })
}

/// OnDamageTaken: Health -= dano y Die() (Destroy) al llegar a 0.
pub fn damage(b: &mut LadyBug, dmg: f32) {
    b.hp -= dmg;
    if b.hp <= 0.0 {
        b.active = false;
    }
}

/// DamageDealer de cada mariquita contra el jugador.
pub fn hits_player(en: &Enemies, p: (f32, f32, f32, f32)) -> bool {
    en.ladybugs.iter().any(|b| b.active && !b.fresh && ladybug::touches_box(b, p.0, p.1, p.2, p.3))
}

/// La rosa (BouncePink, _canParry) al alcance del parry: OnParry -> Die.
pub fn parry(en: &mut Enemies, px: f32, py: f32, r: f32) -> Option<(f32, f32)> {
    let d2 = |b: &LadyBug| {
        let (x, y, _) = ladybug::circle(b);
        (x - px) * (x - px) + (y - py) * (y - py)
    };
    let b = en
        .ladybugs
        .iter_mut()
        .filter(|b| b.active && !b.fresh && b.ty == ladybug::T_BOUNCE_PINK)
        .filter(|b| d2(b) <= (r + ladybug::circle(b).2) * (r + ladybug::circle(b).2))
        .min_by(|a, b| d2(a).total_cmp(&d2(b)))?;
    b.active = false;
    let (x, y, _) = ladybug::circle(b);
    Some((x, y))
}
