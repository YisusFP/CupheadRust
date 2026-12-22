//! Colliders que siguen a la animacion (`m_Offset` de los `.anim`, en claves a 24 fps).
use super::{ease_in_out, fmod};

/// Interpolacion lineal entre claves `[cuadro_24fps, a, b]`.
fn keys(k: &[[f32; 3]], t: f32) -> (f32, f32) {
    let f = t * 24.0;
    let mut prev = k[0];
    for &cur in k {
        if f <= cur[0] {
            let span = cur[0] - prev[0];
            let p = if span > 0.0 { (f - prev[0]) / span } else { 1.0 };
            return (prev[1] + (cur[1] - prev[1]) * p, prev[2] + (cur[2] - prev[2]) * p);
        }
        prev = cur;
    }
    (prev[1], prev[2])
}

const HEAD_INTRO: [[f32; 3]; 7] = [
    [0.0, -10.0, 40.0],
    [40.0, -10.0, 40.0],
    [45.0, 92.0, -12.0],
    [52.0, 92.0, -12.0],
    [54.0, -10.0, 40.0],
    [59.0, -124.6, -46.3],
    [62.0, -133.0, -47.0],
];
/// Medido en 235541 (f1674..f1746): la curva es suave y las claves del `.anim` en linea recta se quedan cortas.
#[rustfmt::skip]
const HEAD_IDLE: [[f32; 3]; 15] = [[0.0, -133.0, -47.0], [1.2, -133.7, -32.0], [3.6, -123.0, -2.0], [6.0, -61.0, 27.5],
    [8.4, 37.0, 25.0], [10.8, 85.0, 0.0], [13.2, 101.0, -25.0], [14.5, 102.0, -33.0], [15.6, 100.7, -18.5],
    [18.0, 86.0, 3.5], [20.4, 43.0, 25.0], [22.8, -42.0, 30.0], [25.2, -105.0, 0.0], [27.6, -130.0, -30.0],
    [30.0, -133.0, -47.0]];
const GHOUL_INTRO: [[f32; 3]; 3] = [[0.0, -134.6, -99.1], [4.0, -95.4, 125.4], [10.0, 90.0, 100.0]];
const GHOUL_IDLE: [[f32; 3]; 12] = [
    [0.0, 90.0, 100.0],
    [5.0, 80.0, 120.0],
    [8.0, 2.0, 155.0],
    [14.0, -58.0, 93.0],
    [20.0, -15.0, -40.0],
    [24.0, -15.0, -40.0],
    [30.0, -58.0, 93.0],
    [36.0, 2.0, 155.0],
    [39.0, 80.0, 120.0],
    [42.0, 90.0, 100.0],
    [43.0, 90.0, 100.0],
    [43.0, 90.0, 100.0],
];
const GHOUL_START: [[f32; 3]; 8] = [
    [0.0, 90.0, 100.0],
    [5.0, 80.0, 120.0],
    [8.0, 2.0, 155.0],
    [14.0, -58.0, 93.0],
    [20.0, -15.0, -40.0],
    [24.0, -15.0, -40.0],
    [30.0, -58.0, 93.0],
    [35.0, -75.0, 165.0],
];
const GHOUL_END: [[f32; 3]; 6] = [
    [0.0, -50.0, 80.0],
    [8.0, -15.0, -40.0],
    [14.0, -58.0, 93.0],
    [20.0, 2.0, 155.0],
    [23.0, 80.0, 120.0],
    [26.0, 90.0, 100.0],
];
pub const GHOUL_CHARGE: (f32, f32) = (-75.0, 175.0);
pub const GHOUL_LOOP: (f32, f32) = (-50.0, 120.0);

/// Offset de la cabeza del esqueleto en el intro; `None` mientras el collider esta apagado.
pub fn head_intro(t: f32) -> Option<(f32, f32)> {
    (t * 24.0 >= 29.0).then(|| keys(&HEAD_INTRO, t))
}

pub fn head_idle(t: f32) -> (f32, f32) {
    keys(&HEAD_IDLE, fmod(t, 1.25))
}

/// (offset, radio) de la cabeza de un ghoul (el derecho lo espeja).
pub fn ghoul_intro(t: f32) -> ((f32, f32), f32) {
    (keys(&GHOUL_INTRO, t), 70.0 + 55.0 * (t * 24.0 / 10.0).min(1.0))
}

pub fn ghoul_idle(t: f32) -> (f32, f32) {
    keys(&GHOUL_IDLE, fmod(t, 43.0 / 24.0))
}

pub fn ghoul_start(t: f32) -> (f32, f32) {
    keys(&GHOUL_START, t)
}

pub fn ghoul_end(t: f32) -> (f32, f32) {
    keys(&GHOUL_END, t)
}

/// `Heart` y `Tail/Root` de la locomotora en `run`/`attack` (16 claves a 24 fps).
#[rustfmt::skip]
const HEART: [(f32, f32); 16] = [(-12.0, 181.0), (-22.0, 178.0), (-34.0, 170.0), (-44.0, 176.0), (-50.0, 186.0),
    (-58.0, 182.0), (-68.0, 190.0), (-80.0, 190.0), (-88.0, 194.0), (-80.0, 196.0), (-64.0, 198.0), (-54.0, 206.0),
    (-39.0, 212.0), (-31.0, 202.0), (-23.0, 196.0), (-15.0, 186.0)];
#[rustfmt::skip]
const TAIL: [(f32, f32); 16] = [(-350.0, 96.0), (-358.0, 110.0), (-372.0, 120.0), (-388.0, 130.0), (-404.0, 138.0),
    (-420.0, 142.0), (-426.0, 134.0), (-444.0, 130.0), (-448.0, 124.0), (-468.0, 91.0), (-464.0, 54.0),
    (-435.0, 25.0), (-392.0, 31.0), (-374.0, 43.0), (-362.0, 55.0), (-356.0, 77.0)];

fn frame(t: f32) -> usize {
    (fmod(t, 2.0 / 3.0) * 24.0) as usize % 16
}

pub fn heart(t: f32) -> (f32, f32) {
    HEART[frame(t)]
}

pub fn tail(t: f32) -> (f32, f32) {
    TAIL[frame(t)]
}

/// Cuanto se ha movido un rayo/cabeza: ida y vuelta con `easeInOutSine`.
pub fn sweep(t: f32, leg: f32, distance: f32) -> f32 {
    let p = if t < leg { t / leg } else { 2.0 - t / leg };
    distance * ease_in_out(p)
}
