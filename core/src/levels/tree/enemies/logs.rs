//! TreePlatformingLevelLogHandler y sus TreePlatformingLevelLog (Logstacker): los troncos se instancian sobre el techo,
//! caen uno a uno (drop_logs_cr, en FixedUpdate), luego el handler dispara con un tronco al azar (shoot_cr) y su vida
//! se reparte entre los troncos (OnDamageTaken -> KillLog del de arriba). check_to_slide_cr nunca arranca en el
//! original: los troncos no se deslizan.

use super::cr::UWait;
use super::data::*;
use super::log_anim::{self, EV_SHOOT, P_ONSHOOT, STATES, TABLES};
use super::types::{LogHandlerDef, LogTypeDef};
use super::util::rnd_int;
use crate::animctl::Animator;

pub const LOG_MAX: usize = 5;
/// drop_logs_cr: time.
const DROP_TIME: f32 = 0.4;
/// EnemyDatabase "Log" (id 1499174100): projectileSpeed.
pub(super) const LOG_PROJECTILE_SPEED: f32 = 500.0;
/// Instancia en Level.Ceiling + 300 y cae desde CupheadLevelCamera.Bounds.yMax + 300.
const ABOVE: f32 = 300.0;

// drop_logs_cr: cabeza del `for` (calcula start/end del tronco i), cabeza del `while (t < time)`, tras el
// `yield return wait` que sigue a cada tronco, terminado.
const DR_BEGIN: u8 = 0;
const DR_LOOP: u8 = 1;
const DR_GAP: u8 = 2;
const DR_DONE: u8 = 3;

// shoot_cr: sin correr, en WaitForSeconds, tras el `yield return null` del final de la vuelta.
const SH_NONE: u8 = 0;
const SH_WAIT: u8 = 1;
const SH_NULL: u8 = 2;
/// WaitForSeconds recien pedido en la fase fija: su siguiente vuelta es en el cuadro siguiente.
const SH_FRESH: u8 = 3;

/// Un tronco. Su Animator se guarda compacto (estado, tiempo y el trigger OnShoot pendiente): ForestGame tiene que
/// caber en GameState.level_data.
#[derive(Clone, Copy, Default)]
pub struct Log {
    /// Indice en LOG_TYPES.
    pub ty: u8,
    /// pinkIndex (Random.Range en Start).
    pub pink: u8,
    /// Animator: estado, OnShoot pendiente y tiempo en el estado.
    pub st: u8,
    pub trig: bool,
    pub t: f32,
    /// transform.position.y (x = la del handler).
    pub y: f32,
}

impl Log {
    fn animator(&self) -> Animator {
        let mut a = Animator::new(TABLES[self.ty as usize]);
        a.exit_cross = true;
        a.state = self.st;
        a.t = self.t;
        if self.trig {
            a.set_trigger(P_ONSHOOT);
        }
        a
    }

    /// Animator.Update(dt): devuelve sus eventos.
    fn anim_step(&mut self, dt: f32) -> u64 {
        let mut a = self.animator();
        let ev = a.step(TABLES[self.ty as usize], dt);
        self.st = a.state;
        self.t = a.t;
        self.trig = a.triggers & (1 << P_ONSHOOT) != 0;
        ev
    }
}

#[derive(Clone, Copy)]
pub struct Handler {
    /// No destruido (Object.Destroy al agotar la vida: se van tambien los troncos).
    pub alive: bool,
    /// logs.Count: los troncos vivos son logs[..n] (de abajo arriba).
    pub n: u8,
    /// drop_logs_cr: fase y tronco.
    pub dr: u8,
    pub di: u8,
    /// shoot_cr: fase y `rand`.
    pub sh: u8,
    pub rand: u8,
    /// OnLevelEnd: StopAllCoroutines del handler y de los troncos.
    pub stopped: bool,
    /// BoxCollider2D ya ajustado a los troncos (1 x 1 en el centro hasta que caen todos).
    pub box_set: bool,
    pub hp: f32,
    /// drop_logs_cr: t, inicio y fin del Lerp; dropPosition.y.
    pub dt: f32,
    pub d_start: f32,
    pub d_end: f32,
    pub drop_y: f32,
    /// shoot_cr: t del WaitForSeconds (time = shootDelay de logs[rand]).
    pub wait_t: f32,
    pub logs: [Log; LOG_MAX],
}

fn ty(h: &Handler, i: usize) -> &'static LogTypeDef {
    &LOG_TYPES[h.logs[i].ty as usize]
}

/// SetupLogs: instancias sobre el techo, hasLegs solo el de abajo, escala reflejada si mira a la derecha.
pub fn init(d: &LogHandlerDef, rng: &mut u32) -> Handler {
    let mut logs = [Log::default(); LOG_MAX];
    for (i, &k) in d.order.iter().enumerate() {
        let t = k as usize;
        let st = if i == 0 { STATES[t].1 } else { STATES[t].0 };
        let pink = rnd_int(rng, 0, LOG_TYPES[t].pink.len() as i32) as u8;
        logs[i] = Log { ty: k, pink, st, trig: false, t: 0.0, y: LEVEL_CEILING + ABOVE };
    }
    Handler {
        alive: true,
        hp: d.max_hp,
        n: d.order.len() as u8,
        logs,
        dr: DR_BEGIN,
        di: 0,
        dt: 0.0,
        d_start: 0.0,
        d_end: 0.0,
        drop_y: d.y,
        box_set: false,
        sh: SH_NONE,
        wait_t: 0.0,
        rand: 0,
        stopped: false,
    }
}

fn wait(h: &Handler) -> UWait {
    UWait { t: h.wait_t, time: ty(h, h.rand as usize).shoot_delay }
}

/// Una vuelta de drop_logs_cr (corre tras cada FixedUpdate: WaitForFixedUpdate) con CupheadTime.FixedDelta.
pub fn drop_step(h: &mut Handler, d: &LogHandlerDef, cam_ymax: f32, fdt: f32) {
    if !h.alive || h.stopped {
        return;
    }
    loop {
        match h.dr {
            DR_BEGIN => {
                let i = h.di as usize;
                let off = if i == 0 { 0.0 } else { ty(h, i).size.1 / 2.0 + ty(h, i - 1).size.1 / 2.0 };
                h.d_start = cam_ymax + ABOVE;
                h.d_end = h.drop_y + off;
                h.dr = DR_LOOP;
            }
            DR_LOOP => {
                let i = h.di as usize;
                if h.dt < DROP_TIME {
                    h.dt += fdt;
                    let k = (h.dt / DROP_TIME).clamp(0.0, 1.0);
                    h.logs[i].y = h.d_start + (h.d_end - h.d_start) * k;
                    return;
                }
                // effect.Create; t = 0; dropPosition y start del tronco
                h.dt = 0.0;
                h.drop_y = h.logs[i].y;
                h.dr = DR_GAP;
                return;
            }
            DR_GAP => {
                h.di += 1;
                if (h.di as usize) < h.n as usize {
                    h.dr = DR_BEGIN;
                    continue;
                }
                // DamageReceiver de los troncos encendidos, collider del handler y shoot_cr. Arranca en la fase fija:
                // su WaitForSeconds empieza a contar en el Update de ese mismo cuadro (el primer disparo de Steam cae
                // un cuadro despues que contando tambien el FixedDelta: 144823 f556)
                let _ = (d, fdt);
                h.box_set = true;
                h.dr = DR_DONE;
                h.rand = 0;
                h.wait_t = fdt;
                h.sh = SH_FRESH;
                return;
            }
            _ => return,
        }
    }
}

/// Golden Master: el tronco que dispara en esta vuelta de shoot_cr (Random.Range de Steam), o None en el juego.
/// Some(Some(None)) = aun no: el OnShoot de Steam cae en un tick posterior.
fn pick_sync(_idx: usize) -> Option<Option<Option<u8>>> {
    #[cfg(test)]
    {
        let tick = super::LOG_TICK.with(|c| c.get());
        let v = super::LOG_PICKS.with(|c| {
            c.borrow_mut().as_mut().map(|q| match q[_idx].front() {
                Some(&(_, lo)) if tick < lo => Some(None),
                Some(_) => q[_idx].pop_front().map(|p| Some(p.0)),
                None => None,
            })
        });
        if let Some(v) = v {
            return Some(v);
        }
    }
    None
}

/// shoot_cr (corrutina de Update) hasta su siguiente yield. Devuelve true si llamo a OnShoot.
pub fn shoot_step(h: &mut Handler, idx: usize, rng: &mut u32, dt: f32) {
    if !h.alive || h.stopped {
        return;
    }
    match h.sh {
        SH_FRESH => h.sh = SH_WAIT,
        SH_WAIT => {
            let mut w = wait(h);
            let done = w.poll(dt);
            h.wait_t = w.t;
            if !done {
                return;
            }
            let sync = pick_sync(idx);
            if sync == Some(Some(None)) {
                return;
            }
            // checkedLogs a false y Random.Range hasta dar con uno que dispare
            match sync.map(|v| v.flatten()) {
                Some(Some(k)) if (k as usize) < h.n as usize => {
                    h.rand = k;
                    h.logs[k as usize].trig = true;
                }
                Some(_) => {}
                None => {
                    let n = h.n as i32;
                    let mut checked = [false; LOG_MAX];
                    while checked[..n as usize].contains(&false) {
                        let r = rnd_int(rng, 0, n) as usize;
                        h.rand = r as u8;
                        if ty(h, r).can_shoot && !checked[r] {
                            h.logs[r].trig = true;
                            break;
                        }
                        checked[r] = true;
                    }
                }
            }
            h.sh = SH_NULL;
        }
        SH_NULL => {
            // while (shootableLogs > 0 && logs.Count > 0): siempre hay uno que dispara (el de abajo es B o C)
            if h.n == 0 {
                h.sh = SH_NONE;
                return;
            }
            // logs[rand] fuera de la lista (murio el de arriba justo despues de disparar): la corrutina revienta
            if h.rand as usize >= h.n as usize {
                h.sh = SH_NONE;
                return;
            }
            h.wait_t = UWait::start(ty(h, h.rand as usize).shoot_delay, dt).t;
            h.sh = SH_WAIT;
        }
        _ => {}
    }
}

/// Animator de cada tronco; el evento Shoot crea el proyectil. Devuelve los proyectiles (x, y, vx, rosa) creados.
pub fn anim_step(h: &mut Handler, d: &LogHandlerDef, dt: f32, out: &mut impl FnMut(f32, f32, f32, bool)) {
    if !h.alive {
        return;
    }
    for i in 0..h.n as usize {
        let t = ty(h, i);
        let ev = h.logs[i].anim_step(dt);
        if ev & (1 << EV_SHOOT) != 0 && t.can_shoot {
            // Shoot(): ProjectileSpeed (negativa si mira a la derecha), ROOT reflejado por la escala del tronco
            let sx = if d.facing_right { -1.0 } else { 1.0 };
            let pink = t.pink[h.logs[i].pink as usize];
            h.logs[i].pink = ((h.logs[i].pink as usize + 1) % t.pink.len()) as u8;
            out(d.x + t.root.0 * sx, h.logs[i].y + t.root.1, -LOG_PROJECTILE_SPEED * sx, pink);
        }
    }
}

/// OnDamageTaken del handler. Devuelve true si murio algun tronco.
pub fn damage(h: &mut Handler, d: &LogHandlerDef, dmg: f32) -> bool {
    if !h.alive {
        return false;
    }
    h.hp -= dmg;
    let amount = d.max_hp / d.order.len() as f32;
    if !(h.hp < amount * h.n as f32) {
        return false;
    }
    if h.hp > 0.0 {
        // KillLog: el de arriba (nunca el ultimo) y el collider se ajusta a los que quedan
        if h.n > 1 {
            h.n -= 1;
        }
    } else {
        h.alive = false;
        h.n = 0;
    }
    true
}

/// OnLevelEnd: el handler y los troncos paran sus corrutinas (Die() del tronco no hace nada); los Animator siguen.
pub fn stop(h: &mut Handler) {
    h.stopped = true;
    h.sh = SH_NONE;
}

/// BoxCollider2D del handler en mundo (centro, medias).
/// Centro entre el de abajo y el de arriba, alto del de abajo por la cantidad (fin de drop_logs_cr y KillLog).
pub fn handler_box(h: &Handler, d: &LogHandlerDef) -> (f32, f32, f32, f32) {
    if !h.box_set || h.n == 0 {
        return (d.x, d.y, 0.5, 0.5);
    }
    let n = h.n as usize;
    let off = ((h.logs[0].y - d.y) + (h.logs[n - 1].y - d.y)) / 2.0;
    let s = ty(h, 0).size;
    (d.x, d.y + off, s.0 * 0.5, s.1 * n as f32 * 0.5)
}

/// BoxCollider2D del tronco i en mundo (centro, medias); el offset x se refleja con la escala.
pub fn log_box(h: &Handler, d: &LogHandlerDef, i: usize) -> (f32, f32, f32, f32) {
    let t = ty(h, i);
    let sx = if d.facing_right { -1.0 } else { 1.0 };
    (d.x + t.off.0 * sx, h.logs[i].y + t.off.1, t.size.0 * 0.5, t.size.1 * 0.5)
}

/// Clip del Animator del tronco i (arnes).
pub fn clip(h: &Handler, i: usize) -> &'static str {
    log_anim::clip(h.logs[i].ty as usize, h.logs[i].st)
}

/// Golden Master: vuelta `k` de drop_logs_cr ya corrida antes de la fila de arranque, con la camara de esa fila.
#[cfg(test)]
pub fn fast_forward(h: &mut Handler, d: &LogHandlerDef, idx: usize, cam_ymax: f32, k: u32) {
    for _ in 0..k {
        drop_step(h, d, cam_ymax, 1.0 / 60.0);
        // un Update por tick (el WaitForSeconds de shoot_cr no llega a 3 s en estas vueltas)
        shoot_step(h, idx, &mut 0, 1.0 / 60.0);
    }
}
