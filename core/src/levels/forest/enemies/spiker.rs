//! PlatformingLevelPathMovementEnemy (Spiker): pingpong_cr con TweenValue easeInOutSine sobre un path de dos puntos.
//! Mismo conteo de cuadros que PlatformingLevelMovingPlatform (movers.rs): fin del tween, WaitForSeconds(0) y Turn().
use super::data::*;
use super::props::*;
use super::types::SpikerDef;
use super::util::*;

const SP_TWEEN: u8 = 0;
const SP_END: u8 = 1;
const SP_RESUME: u8 = 2;
const SP_DELAY: u8 = 3;
const SP_TURN: u8 = 4;

#[derive(Clone, Copy, Default)]
pub struct Spiker {
    pub alive: bool,
    pub started: bool,
    pub phase: u8,
    /// Tramo: 0 = startPosition -> 1, 1 = 1 -> 0, 2 = 0 -> 1, ... (pares hacia 1, impares hacia 0).
    pub seg: u8,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub hp: f32,
    pub anim_t: f32,
}

fn path_time(d: &SpikerDef) -> f32 {
    let (dx, dy) = (d.p1.0 - d.p0.0, d.p1.1 - d.p0.1);
    crate::math::sqrtf(dx * dx + dy * dy) / SPIKER_SPEED
}

/// MoveCallback(value): position = _offset + path.Lerp(value).
fn place(s: &mut Spiker, d: &SpikerDef, v: f32) {
    s.x = d.x + d.p0.0 + (d.p1.0 - d.p0.0) * v;
    s.y = d.y + d.p0.1 + (d.p1.1 - d.p0.1) * v;
}

/// EaseUtils.EaseInOutSine.
fn ease(start: f32, end: f32, v: f32) -> f32 {
    let e = end - start;
    -e / 2.0 * (crate::math::cosf(core::f32::consts::PI * v) - 1.0) + start
}

pub fn init(i: usize) -> Spiker {
    let d = &SPIKERS[i];
    let mut s = Spiker { alive: true, hp: SPIKER_HP, ..Default::default() };
    place(&mut s, d, d.start); // Start(): MoveCallback(startPosition)
    s
}

/// (inicio, fin, duracion) del tramo `seg` (pingpong_cr con _direction = Forward).
fn segment(d: &SpikerDef, seg: u8) -> (f32, f32, f32) {
    let t = path_time(d);
    match seg {
        0 => (d.start, 1.0, (1.0 - d.start) * t),
        k if k % 2 == 1 => (1.0, 0.0, t),
        _ => (0.0, 1.0, t),
    }
}

/// Un cuadro de pingpong_cr (Update).
pub fn step(s: &mut Spiker, i: usize, dt: f32) {
    if !s.alive || !s.started {
        return;
    }
    let d = &SPIKERS[i];
    let (a, b, time) = segment(d, s.seg);
    match s.phase {
        SP_TWEEN => {
            if s.t < time {
                place(s, d, ease(a, b, s.t / time));
                s.t += dt;
            } else {
                place(s, d, b);
                s.phase = SP_END;
            }
        }
        SP_END => s.phase = SP_RESUME,
        // WaitForSeconds(loopRepeatDelay = 0): el hijo arranca en RESUME y el padre sigue en el cuadro siguiente
        SP_RESUME => s.phase = SP_DELAY,
        SP_DELAY => s.phase = SP_TURN,
        _ => {
            // Turn() sin animacion: cambia _direction y el padre sigue el cuadro siguiente con el tramo nuevo
            s.seg = if s.seg >= 2 { 2 + (s.seg - 1) % 2 } else { s.seg + 1 };
            s.phase = SP_TWEEN;
            s.t = 0.0;
            step(s, i, dt);
        }
    }
}

/// CalculateCollider: el collider solo esta activo con el sprite visible (48x48 dentro de la camara).
pub fn collider_on(s: &Spiker, cam: &super::super::camera::Cam) -> bool {
    s.alive && cam_contains(cam, (s.x, s.y), (SPIKER_SPRITE_HALF, SPIKER_SPRITE_HALF))
}

/// Golden Master: TweenValue avanza con Time.deltaTime de Update (no grabado en la traza) y la fase deriva como en las
/// plataformas moviles. Con una muestra del av en mitad de un tramo se recoloca la fase de ese tramo.
pub fn nudge(s: &mut Spiker, i: usize, steam_y: f32) {
    let d = &SPIKERS[i];
    if !s.alive || s.phase != SP_TWEEN {
        return;
    }
    let (a, b, time) = segment(d, s.seg);
    let span = d.p1.1 - d.p0.1;
    if time <= 0.0 || span == 0.0 {
        return;
    }
    let v = (steam_y - d.y - d.p0.1) / span;
    // v = ease(a, b, u): (1 - cos(pi u)) / 2 = (v - a) / (b - a)
    let w = ((v - a) / (b - a)).clamp(0.0, 1.0);
    let c = 1.0 - 2.0 * w;
    let u = crate::math::atan2f(crate::math::sqrtf((1.0 - c * c).max(0.0)), c) / core::f32::consts::PI;
    // la muestra es la posicion tras el paso de este cuadro: el siguiente coloca con t y luego suma dt
    s.y = steam_y;
    s.t = (u * time + DT).min(time);
}
