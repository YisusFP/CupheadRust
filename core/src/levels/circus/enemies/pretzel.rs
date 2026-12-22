//! CircusPlatformingLevelPretzel (PretzelNew de la escena): salta en el sitio sobre su plataforma movil. Sin spawner no
//! tiene path, asi que Jump() y Land() no lo mueven; solo cuenta su BoxCollider2D animado.
use super::super::movers::N_MOVERS;
use super::*;

/// anim_lv2-1_pretzel_new_new_jump.
pub const CLIP: f32 = 1.0;

#[derive(Clone, Copy)]
pub struct Pretzel {
    pub hp: f32,
}

pub fn init() -> Pretzel {
    Pretzel { hp: PRETZEL_HP }
}

/// Clave de curva de Unity: tiempo (en 24avos), valor y pendiente (continua en todo el clip).
type Key = (f32, f32, f32);

const OFF_Y: [Key; 17] = [
    (0.0, -175.2077, 0.0),
    (3.0, -177.20105, 0.0),
    (4.0, -156.8786, 871.6429),
    (5.0, -104.56415, 1688.5334),
    (6.0, -16.16748, 2239.3064),
    (7.0, 82.04474, 1812.1669),
    (8.0, 134.84644, 1153.1831),
    (9.0, 178.14331, 536.9635),
    (10.0, 189.33005, 356.84766),
    (11.0, 207.88062, 218.00221),
    (14.0, 225.66376, 0.0),
    (18.0, 216.68738, -172.34645),
    (19.0, 188.17365, -1077.1821),
    (20.0, 126.92221, -2059.3313),
    (21.0, 16.562744, -2585.209),
    (22.0, -88.51199, -2331.7961),
    (23.0, -177.75351, 0.0),
];
const SIZE_Y: [Key; 17] = [
    (0.0, 103.87366, 0.0),
    (3.0, 112.78186, 213.79688),
    (4.0, 156.5553, 1655.2004),
    (5.0, 250.71521, 1942.0343),
    (6.0, 318.3916, 0.0),
    (7.0, 221.24182, -1216.5054),
    (8.0, 195.89795, -608.26935),
    (9.0, 170.55273, -447.28653),
    (10.0, 158.62408, 0.0),
    (11.0, 176.26367, 0.0),
    (14.0, 174.77673, -20.3923),
    (18.0, 156.82397, 0.0),
    (19.0, 182.16785, 202.47945),
    (20.0, 186.38617, 202.47954),
    (21.0, 282.49585, 152.22864),
    (22.0, 285.6673, 0.0),
    (23.0, 107.184265, 0.0),
];
const OFF_X: [Key; 14] = [
    (0.0, 1.0585938, 0.0),
    (3.0, 2.1152344, 25.359375),
    (4.0, 9.5224, 0.0),
    (5.0, -0.62348175, -46.010395),
    (6.0, -1.5820312, 0.0),
    (7.0, 0.0029296875, 38.03905),
    (8.0, 1.5878906, 0.0),
    (10.0, -1.3878021, -40.17188),
    (11.0, -3.4335938, -42.403656),
    (14.0, -8.455078, 0.0),
    (18.0, -7.307617, 0.0),
    (19.0, -9.287109, 0.0),
    (22.0, -2.9492188, 93.820335),
    (23.0, 6.3496094, 0.0),
];
const SIZE_X: [Key; 12] = [
    (0.0, 161.30078, 0.0),
    (3.0, 138.0586, -202.41724),
    (4.0, 127.564575, -335.80865),
    (6.0, 58.816406, 0.0),
    (7.0, 93.68164, 50.718597),
    (8.0, 94.73828, 25.359373),
    (11.0, 102.613655, 80.343735),
    (14.0, 114.82422, 71.17504),
    (18.0, 123.37305, 0.0),
    (19.0, 112.51172, -185.54291),
    (22.0, 92.44922, 0.0),
    (23.0, 174.01953, 0.0),
];

/// AnimationCurve.Evaluate (Hermite); fuera de las claves se queda en la ultima.
fn eval(keys: &[Key], t: f32) -> f32 {
    let f = t * 24.0;
    let Some(i) = keys.iter().position(|k| k.0 > f) else { return keys[keys.len() - 1].1 };
    if i == 0 {
        return keys[0].1;
    }
    let (a, b) = (keys[i - 1], keys[i]);
    let h = (b.0 - a.0) / 24.0;
    let u = (f - a.0) / (b.0 - a.0);
    let (u2, u3) = (u * u, u * u * u);
    a.1 * (2.0 * u3 - 3.0 * u2 + 1.0)
        + a.2 * h * (u3 - 2.0 * u2 + u)
        + b.1 * (3.0 * u2 - 2.0 * u3)
        + b.2 * h * (u3 - u2)
}

/// Posicion del transform (hijo de la plataforma).
pub fn pos(i: usize, movers: &[MoverState; N_MOVERS]) -> (f32, f32) {
    let (m, dx, dy) = PRETZELS[i];
    (movers[m].x + dx, movers[m].y + dy)
}

/// BoxCollider2D en el tiempo `t` del clip: centro y semiejes.
pub fn collider(i: usize, movers: &[MoverState; N_MOVERS], t: f32) -> (f32, f32, f32, f32) {
    let (x, y) = pos(i, movers);
    (x + eval(&OFF_X, t), y + eval(&OFF_Y, t), eval(&SIZE_X, t) * 0.5, eval(&SIZE_Y, t) * 0.5)
}
