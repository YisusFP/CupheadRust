//! Curvas de los clips que mueven colliders (AnimationClip/*.anim: tiempo, valor, pendiente de entrada y de salida),
//! evaluadas como AnimationCurve (Hermite cubico).
use super::crab_anim as ca;
use crate::animctl::MiniAnimator;

type Key = (f32, f32, f32, f32);

pub fn eval(keys: &[Key], t: f32) -> f32 {
    let mut prev = keys[0];
    if t <= prev.0 {
        return prev.1;
    }
    for &k in &keys[1..] {
        if t < k.0 {
            let d = k.0 - prev.0;
            let u = (t - prev.0) / d;
            let (u2, u3) = (u * u, u * u * u);
            return (2.0 * u3 - 3.0 * u2 + 1.0) * prev.1
                + (u3 - 2.0 * u2 + u) * d * prev.3
                + (3.0 * u2 - 2.0 * u3) * k.1
                + (u3 - u2) * d * k.2;
        }
        prev = k;
    }
    prev.1
}

/// anim_platforming_crab_turn / _turn_right: "Platform" m_LocalPosition.x (y = 95).
const CRAB_TURN_X: [Key; 3] =
    [(0.0, -1.17, 0.0, 125.22), (0.166_666_67, 19.7, -71.49, -71.49), (0.333_333_34, -25.0, -268.2, 0.0)];
const CRAB_TURN_RIGHT_X: [Key; 3] =
    [(0.0, -45.1, 0.0, -113.4), (0.166_666_67, -64.0, 86.4, 86.4), (0.333_333_34, -16.3, 286.2, 0.0)];

/// LevelPlatform del cangrejo relativa a su transform (escala 0.79). Los clips sin curva y el estado vacio "Turn"
/// (Write Defaults) la dejan en la posicion de la escena.
pub fn crab_platform(a: &MiniAnimator) -> (f32, f32) {
    let (x, y) = match a.state {
        ca::S_TURN_LEFT => (eval(&CRAB_TURN_X, a.t), 95.0),
        ca::S_TURN_RIGHT => (eval(&CRAB_TURN_RIGHT_X, a.t), 95.0),
        ca::S_IDLE_RIGHT => (-8.0, 87.0),
        ca::S_WALK_BACK_RIGHT => (-7.0, 102.0),
        _ => (-35.0, 102.0),
    };
    (x * 0.79, y * 0.79)
}

/// anim_platforming_level_buoy: "PinkLight" m_LocalPosition (1.0833 s, en bucle).
pub const BUOY_LEN: f32 = 1.083_333_3;
const BUOY_X: [Key; 10] = [
    (0.0, -37.0, 0.0, 80.0),
    (0.125, -27.0, 204.0, 204.0),
    (0.25, 14.0, 356.0, 356.0),
    (0.375, 62.0, 204.0, 204.0),
    (0.5, 65.0, -6.0, -6.0),
    (0.583_333_3, 62.0, -111.0, -111.0),
    (0.75, 31.0, -309.0, -309.0),
    (0.791_666_7, 13.0, -357.0, -357.0),
    (0.958_333_3, -34.0, -159.0, -159.0),
    (1.041_666_6, -37.0, -36.0, 0.0),
];
const BUOY_Y: [Key; 10] = [
    (0.0, 88.0, 0.0, 184.0),
    (0.125, 111.0, 200.0, 200.0),
    (0.25, 138.0, -20.0, -20.0),
    (0.375, 106.0, -200.0, -200.0),
    (0.5, 88.0, -26.519, -26.519),
    (0.583_333_3, 95.580_17, 146.162, 146.162),
    (0.75, 129.140_52, 206.995, 206.995),
    (0.791_666_7, 138.0, 13.314, 13.314),
    (0.958_333_3, 107.0, -189.0, -189.0),
    (1.041_666_6, 91.0, -192.0, 0.0),
];

/// Luz rosa relativa a la boya (escala 0.93). `t` = tiempo del nivel.
pub fn buoy_light(t: f32) -> (f32, f32) {
    let t = t - crate::math::floorf(t / BUOY_LEN) * BUOY_LEN;
    (eval(&BUOY_X, t) * 0.93, eval(&BUOY_Y, t) * 0.93)
}

/// anim_platforming_starfish_idle: CircleCollider2D m_Offset y m_Radius (0.7083 s, en bucle).
const STAR_LEN: f32 = 0.708_333_4;
const STAR_X: [Key; 2] = [(0.0, -6.3, 0.0, 10.971), (0.291_666_66, -3.1, 10.971, 0.0)];
const STAR_Y: [Key; 5] = [
    (0.0, -9.2, 0.0, -113.44),
    (0.125, -23.38, -25.28, -25.28),
    (0.291_666_66, -12.9, -0.24, -0.24),
    (0.5, -26.1, 24.12, 24.12),
    (0.666_666_7, -7.5, 111.6, 0.0),
];
const STAR_R: [Key; 5] = [
    (0.0, 56.15, 0.0, -51.92),
    (0.125, 49.66, -8.44, -8.44),
    (0.291_666_66, 55.5, -1.2, -1.2),
    (0.5, 47.7, 16.38, 16.38),
    (0.666_666_7, 59.4, 70.2, 0.0),
];

/// (x, y, radio) sin escala.
pub fn star_circle(t: f32) -> (f32, f32, f32) {
    let t = t - crate::math::floorf(t / STAR_LEN) * STAR_LEN;
    (eval(&STAR_X, t), eval(&STAR_Y, t), eval(&STAR_R, t))
}
