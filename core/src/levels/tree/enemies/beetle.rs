//! TreePlatformingLevelBeetle (PlatformingLevelPathMovementEnemy, LoopMode DelayAtPoint) y su spawner
//! (TreePlatformingLevelBeetleSpawner: PlatformingLevelEnemySpawner que activa un escarabajo al azar).
//! Baja por un path de puntos: TweenValue lineal entre allValues[i-1] y allValues[i] a MoveSpeed, gira (Turn del
//! Animator, que espera al final del clip Idle en curso) y sigue; al final del path o al salir por abajo de la camara
//! se desactiva. Collider = SpriteRenderer.isVisible (CalculateCollider).
//! Fuente: TreePlatformingLevelBeetle.cs, PlatformingLevelPathMovementEnemy.cs (SetUp, delay_at_point_cr),
//! AbstractPlatformingLevelEnemy.cs, VectorPath.cs, Beetle.controller y EnemyProperties "beetle".
use super::beetle_anim::*;
use super::cr::UWait;
use super::data::BEETLE_PATHS;
use super::types::BeetleDef;
use crate::animctl::MiniAnimator;

/// EnemyProperties beetle: _health 4, _moveSpeed 385.
pub const HP: f32 = 4.0;
pub const SPEED: f32 = 385.0;
/// check_for_death_cr / check_hit_box_cr: margen bajo la camara.
const DEATH_PAD: f32 = 50.0;

// delay_at_point_cr
const DP_NONE: u8 = 0;
const DP_TWEEN: u8 = 1;
/// tweenValue_cr: updateCallback(end) y su ultimo yield.
const DP_TWEEN_END: u8 = 2;
/// `yield return null` tras el tween.
const DP_AFTER_TWEEN: u8 = 3;
/// WaitForAnimationToEnd("Turn"): espera a que empiece y luego a que acabe.
const DP_WAIT_START: u8 = 4;
const DP_WAIT_END: u8 = 5;
const DP_AFTER_TURN: u8 = 6;
/// Cabeza del `while (hasStarted)`.
const DP_LOOP: u8 = 7;
const DP_END: u8 = 8;

#[derive(Clone, Copy)]
pub struct Beetle {
    pub x: f32,
    pub y: f32,
    /// isActivated / _started / hasStarted / onCamera.
    pub activated: bool,
    pub started: bool,
    pub has_started: bool,
    pub on_camera: bool,
    /// GetComponent<SpriteRenderer>().enabled y el Collider2D de este cuadro.
    pub sr_on: bool,
    pub col_on: bool,
    /// OnLevelEnd: `enabled = false` (sin Update/LateUpdate) y check_hit_box_cr detenida.
    pub disabled: bool,
    pub hp: f32,
    /// transform.localScale.x (Flip del evento del giro; PrepareBeetle la deja en 1).
    pub scale_x: f32,
    pub motion_frame: u8,
    pub path_index: u8,
    pub prev_val: f32,
    pub dp: u8,
    /// tweenValue_cr: desde, hasta, duracion y t.
    pub tw: (f32, f32, f32, f32),
    /// startWithCondition_cr: WaitForSeconds(_startDelay) en curso (y si se pidio en este mismo cuadro).
    pub start_wait: Option<UWait>,
    pub start_fresh: bool,
    /// check_for_death_cr en marcha.
    pub death_watch: bool,
    pub anim: MiniAnimator,
}

/// VectorPath.Calculate: distancia normalizada acumulada de cada nodo y distancia total.
fn nodes(pts: &[(f32, f32)]) -> ([f32; 16], f32) {
    let dist = |a: (f32, f32), b: (f32, f32)| crate::math::sqrtf((b.0 - a.0) * (b.0 - a.0) + (b.1 - a.1) * (b.1 - a.1));
    let mut total = 0.0f32;
    for i in 1..pts.len() {
        total += dist(pts[i - 1], pts[i]);
    }
    let mut d = [0.0f32; 16];
    let mut acc = 0.0f32;
    for j in 1..pts.len() {
        acc += dist(pts[j - 1], pts[j]);
        d[j] = acc / total;
    }
    (d, total)
}

/// VectorPath.Lerp(t) (mas de dos puntos): tramo cuyo nodo siguiente supera t y Vector3.Lerp dentro de el.
pub fn path_lerp(pts: &[(f32, f32)], t: f32) -> (f32, f32) {
    let (d, _) = nodes(pts);
    let mut k = 0;
    for i in 0..pts.len() - 1 {
        k = i;
        if d[i + 1] > t {
            break;
        }
    }
    let u = ((t - d[k]) / (d[k + 1] - d[k])).clamp(0.0, 1.0);
    let (a, b) = (pts[k], pts[k + 1]);
    (a.0 + (b.0 - a.0) * u, a.1 + (b.1 - a.1) * u)
}

/// PlatformingLevelPathMovementEnemy.SetUp: allValues[j] (distancia acumulada hasta el punto j / total) con
/// Mathf.Pow y Mathf.Sqrt.
pub fn all_value(pts: &[(f32, f32)], j: usize) -> f32 {
    let seg = |i: usize| -> f32 {
        let k = if i == 0 { 0 } else { i - 1 };
        let (f, f2) = (pts[i].1 - pts[k].1, pts[i].0 - pts[k].0);
        crate::math::sqrtf(f * f + f2 * f2)
    };
    let total: f32 = (0..pts.len()).map(seg).sum();
    let mut num = 0.0f32;
    let mut num2 = 0.0f32;
    let mut out = 0.0f32;
    for i in 0..=j {
        num2 += num;
        num = seg(i);
        out = (num2 + num) / total;
    }
    out
}

/// CalculatePartTime(current, next) = Vector3.Distance(Points[current], Points[next]) / MoveSpeed.
fn part_time(pts: &[(f32, f32)], a: usize, b: usize) -> f32 {
    let (dx, dy) = (pts[b].0 - pts[a].0, pts[b].1 - pts[a].1);
    crate::math::sqrtf(dx * dx + dy * dy) / SPEED
}

fn place(b: &mut Beetle, d: &BeetleDef, v: f32) {
    let p = path_lerp(BEETLE_PATHS[d.path], v);
    b.x = d.x + p.0;
    b.y = d.y + p.1;
}

pub fn init(d: &BeetleDef) -> Beetle {
    let mut b = Beetle {
        x: d.x,
        y: d.y,
        activated: false,
        started: false,
        has_started: false,
        on_camera: false,
        sr_on: true,
        col_on: false,
        disabled: false,
        hp: HP,
        scale_x: 1.0,
        motion_frame: 0,
        path_index: 1,
        prev_val: d.start,
        dp: DP_NONE,
        tw: (0.0, 0.0, 0.0, 0.0),
        start_wait: None,
        start_fresh: false,
        death_watch: false,
        anim: MiniAnimator::new(&TABLE, false),
    };
    place(&mut b, d, d.start); // Start(): MoveCallback(startPosition)
    b
}

/// Activate(): isActivated = true y PrepareBeetle (pathIndex 1, startPosition = allValues[0], StartFromCustom,
/// check_for_death_cr, escala 1).
pub fn activate(b: &mut Beetle, d: &BeetleDef) {
    if b.activated {
        return;
    }
    b.activated = true;
    b.path_index = 1;
    b.prev_val = all_value(BEETLE_PATHS[d.path], 0);
    if !b.started {
        b.started = true;
        b.start_wait = Some(UWait::start(0.0, 0.0));
        b.start_fresh = true;
    }
    b.death_watch = true;
    b.scale_x = 1.0;
}

/// Die() del escarabajo (no llama a la base: no queda Dead ni se destruye).
pub fn die(b: &mut Beetle) {
    b.has_started = false;
    b.on_camera = false;
    b.sr_on = false;
    b.col_on = false;
}

/// OnLevelEnd: StopAllCoroutines, Update apagado y Die().
pub fn stop(b: &mut Beetle) {
    die(b);
    b.disabled = true;
    b.dp = DP_NONE;
    b.start_wait = None;
    b.death_watch = false;
}

/// EndPath -> Deactivate().
fn deactivate(b: &mut Beetle) {
    b.activated = false;
    b.sr_on = false;
    b.started = false;
}

/// Update y corrutinas. `cam` = (xMin, xMax, yMin, yMax) de CupheadLevelCamera.Bounds.
pub fn update(b: &mut Beetle, d: &BeetleDef, cam: (f32, f32, f32, f32), dt: f32) {
    // CalculateCollider (Update/LateUpdate): isVisible del ultimo render (aprox. centro dentro de la camara)
    // (tras OnLevelEnd el collider se queda como estaba; el spawner sigue y Activate reinicia las corrutinas)
    if !b.disabled {
        b.col_on = b.sr_on && b.x >= cam.0 && b.x < cam.1 && b.y >= cam.2 && b.y < cam.3;
    }
    // TreePlatformingLevelBeetle.motion_cr: six 2 px steps at 60 Hz,
    // one yield at the endpoint, then reverse. Only the child sprite moves.
    if b.activated && !b.disabled && dt > 0.0 {
        b.motion_frame = (b.motion_frame + 1) % 14;
    }
    coroutines(b, d, cam, dt);
    if b.anim.step(&TABLE, dt) & (1 << EV_FLIP) != 0 {
        b.scale_x = -b.scale_x;
    }
}

/// Las corrutinas del escarabajo (check_hit_box_cr, check_for_death_cr, startWithCondition_cr, delay_at_point_cr).
/// En la pausa del parry (PauseManager) siguen corriendo con Delta 0 aunque no haya Update ni Animator
/// (Steam 150445 f920-f931: el `yield return null` tras el giro avanza durante la pausa).
pub fn coroutines(b: &mut Beetle, d: &BeetleDef, cam: (f32, f32, f32, f32), dt: f32) {
    // check_hit_box_cr: onCamera
    if !b.disabled && b.y > cam.2 - DEATH_PAD && b.has_started {
        b.on_camera = b.y < cam.3 + DEATH_PAD;
    }
    // check_for_death_cr
    if b.death_watch && b.y <= cam.2 - DEATH_PAD {
        b.has_started = false;
        b.on_camera = false;
        b.death_watch = false;
    }
    // startWithCondition_cr -> OnStart
    if let Some(mut w) = b.start_wait {
        if b.start_fresh {
            b.start_fresh = false;
        } else if w.poll(dt) {
            b.start_wait = None;
            on_start(b, d, dt);
        } else {
            b.start_wait = Some(w);
        }
    } else if b.dp != DP_NONE {
        run(b, d, dt);
    }
}

/// OnStart: hasStarted, delay_at_point_cr (primera vuelta ya) y SpriteRenderer encendido.
fn on_start(b: &mut Beetle, d: &BeetleDef, dt: f32) {
    b.has_started = true;
    b.sr_on = true;
    b.dp = DP_LOOP;
    run(b, d, dt);
}

/// Una vuelta de delay_at_point_cr (con sus hijos) hasta el siguiente yield.
fn run(b: &mut Beetle, d: &BeetleDef, dt: f32) {
    let pts = BEETLE_PATHS[d.path];
    loop {
        match b.dp {
            DP_LOOP => {
                if !b.has_started {
                    deactivate(b);
                    b.dp = DP_END;
                    return;
                }
                let pi = b.path_index as usize;
                let to = all_value(pts, pi);
                b.tw = (b.prev_val, to, part_time(pts, pi - 1, pi), 0.0);
                b.dp = DP_TWEEN;
            }
            DP_TWEEN => {
                let (from, to, time, t) = b.tw;
                if t < time {
                    place(b, d, from + (to - from) * (t / time));
                    b.tw.3 = t + dt;
                } else {
                    place(b, d, to);
                    b.dp = DP_TWEEN_END;
                }
                return;
            }
            DP_TWEEN_END => {
                b.dp = DP_AFTER_TWEEN;
                return;
            }
            DP_AFTER_TWEEN => {
                b.anim.set_trigger(P_TURN);
                b.dp = DP_WAIT_START;
                return;
            }
            DP_WAIT_START => {
                if b.anim.state != S_TURN {
                    return;
                }
                b.dp = DP_WAIT_END;
                return;
            }
            DP_WAIT_END => {
                if b.anim.state == S_TURN {
                    return;
                }
                b.dp = DP_AFTER_TURN;
                return;
            }
            DP_AFTER_TURN => {
                if b.path_index as usize == pts.len() - 1 {
                    deactivate(b);
                    b.dp = DP_END;
                    return;
                }
                b.prev_val = all_value(pts, b.path_index as usize);
                b.path_index += 1;
                b.dp = DP_LOOP;
                return;
            }
            _ => {
                b.dp = DP_NONE;
                return;
            }
        }
    }
}

/// CircleCollider2D en mundo.
pub fn circle(b: &Beetle, d: &BeetleDef) -> (f32, f32, f32) {
    (b.x + d.off.0 * b.scale_x, b.y + d.off.1, d.r)
}

/// Golden Master: el escarabajo ya iba en (x, y) por el tramo del path que la contiene (activo, en su tween).
#[cfg(test)]
pub fn set_midpath(b: &mut Beetle, d: &BeetleDef, x: f32, y: f32) {
    let pts = BEETLE_PATHS[d.path];
    let (lx, ly) = (x - d.x, y - d.y);
    let mut best = (f32::MAX, 1usize, 0.0f32);
    for k in 1..pts.len() {
        let (a, c) = (pts[k - 1], pts[k]);
        let (sx, sy) = (c.0 - a.0, c.1 - a.1);
        let l2 = sx * sx + sy * sy;
        let u = (((lx - a.0) * sx + (ly - a.1) * sy) / l2).clamp(0.0, 1.0);
        let (px, py) = (a.0 + sx * u, a.1 + sy * u);
        let e = (px - lx).abs() + (py - ly).abs();
        if e < best.0 {
            best = (e, k, u);
        }
    }
    let (_, k, u) = best;
    b.activated = true;
    b.started = true;
    b.has_started = true;
    b.sr_on = true;
    b.death_watch = true;
    b.path_index = k as u8;
    let (from, to) = (all_value(pts, k - 1), all_value(pts, k));
    let time = part_time(pts, k - 1, k);
    b.tw = (from, to, time, u * time + 1.0 / 60.0);
    b.prev_val = from;
    b.dp = DP_TWEEN;
}
