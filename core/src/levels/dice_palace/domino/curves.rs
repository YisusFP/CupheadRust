//! Curvas de `anim_level_dice_palace_domino_*.anim`: el `m_Offset.x` del collider de la pareja y el vaiven de la pared.
use crate::rig::hermite;

/// Cuadro (24 por segundo), valor y pendientes por segundo, de entrada y de salida.
type Key = (f32, f32, f32, f32);

/// `AnimationCurve.Evaluate`; fuera de las claves se queda en la ultima.
fn eval(keys: &[Key], t: f32) -> f32 {
    let f = t * 24.0;
    let Some(i) = keys.windows(2).position(|w| f < w[1].0) else { return keys[keys.len() - 1].1 };
    let (a, b) = (keys[i], keys[i + 1]);
    let len = b.0 - a.0;
    let u = ((f - a.0) / len).clamp(0.0, 1.0);
    hermite(u, a.1, a.3 * len / 24.0, b.1, b.2 * len / 24.0)
}

const IDLE: [Key; 8] = [
    (0.0, 96.91, 0.0, -149.73),
    (8.0, 47.0, 66.135, 66.135),
    (14.0, 117.5, 79.8, 79.8),
    (27.0, 51.2, 26.7, 26.7),
    (35.0, 109.8, 33.6818, 33.6818),
    (46.0, 60.1, 107.7818, 107.7818),
    (50.0, 114.1, 156.0, 156.0),
    (54.0, 112.1, -12.0, 0.0),
];
const BIRD: [Key; 9] = [
    (0.0, 97.8, 0.0, -290.4),
    (5.0, 37.3, -24.15, -24.15),
    (13.0, 118.0, 56.25, 56.25),
    (15.0, 107.2, -221.4, -221.4),
    (17.0, 81.1, -170.3538, -170.3538),
    (30.0, 66.2, -19.3538, -19.3538),
    (36.0, 63.4, -163.6, -163.6),
    (39.0, 23.9, -0.2, -0.2),
    (43.0, 76.5, 315.6, 0.0),
];
const BALL: [Key; 6] = [
    (0.0, 94.7, 0.0, -264.8),
    (6.0, 28.5, -116.8, -116.8),
    (13.0, 37.6, 29.4545, 29.4545),
    (24.0, 50.3, 25.4545, 25.4545),
    (33.0, 59.0, 71.8, 71.8),
    (45.0, 119.2, 120.4, 0.0),
];
/// `MidGround` y su hijo `Wall`, en x: se mueven a la vez y la pared es la suma.
const MIDGROUND: [Key; 6] = [
    (0.0, -425.0, 0.0, -15.0),
    (48.0, -455.0, 0.0, 0.0),
    (64.0, -445.0, 0.0, 0.0),
    (72.0, -450.0, -3.1, -3.1),
    (132.0, -428.0, 5.4, 5.4),
    (168.0, -425.0, 2.0, 0.0),
];
const WALL: [Key; 3] =
    [(0.0, -130.8605, 0.0, 17.4302), (48.0, -96.0, 5.2291, 5.2291), (168.0, -130.8605, -6.9721, 0.0)];

/// Segundos que tarda `MidGround` en repetirse.
pub const WALL_LOOP: f32 = 7.0;

/// Centro de la pared.
pub fn wall_x(t: f32) -> f32 {
    eval(&MIDGROUND, t) + eval(&WALL, t)
}

/// `m_Offset.x` del collider de la pareja; los clips sin curva dejan el del prefab.
pub fn body_x(clip: u8, t: f32) -> f32 {
    match clip {
        super::pair::INTRO_START => 91.8,
        super::pair::IDLE => eval(&IDLE, t),
        super::pair::BIRD => eval(&BIRD, t),
        super::pair::BALL => eval(&BALL, t),
        _ => 120.54,
    }
}
