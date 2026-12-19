//! Piezas compartidas por los enemigos: corrutinas de espera, rectangulo de la camara, Random de Unity y los casts de
//! Physics2D contra la geometria del nivel (capa Bounds_Ground / Bounds_Ceiling).
use super::super::camera::{Cam, HALF_W, ORTHO};
use super::super::game::ForestGame;
use super::super::geom::{Dir, scene_cast};
use super::super::motor::{candidates, collider};
use super::super::scene_gen::COLLIDERS;
use crate::levels::rand::{rand_bool, rand_int, rand_range};

pub const DT: f32 = 1.0 / 60.0;

/// `yield return CupheadTime.WaitForSeconds(this, time)` (CupheadTime.waitForSeconds_cr): el hijo arranca en el mismo
/// cuadro (t += delta y cede mientras t < time) y el padre reanuda el cuadro siguiente al fin del hijo. Con time = 0
/// cuesta un cuadro (ver movers::MV_RESUME).
#[derive(Clone, Copy, Default)]
pub struct Wait {
    pub t: f32,
    pub time: f32,
    pub fin: bool,
}

impl Wait {
    pub fn start(time: f32, dt: f32) -> Wait {
        if 0.0 < time { Wait { t: dt, time, fin: false } } else { Wait { t: 0.0, time, fin: true } }
    }
    /// Un cuadro mas de espera: true = el padre reanuda en este cuadro.
    pub fn poll(&mut self, dt: f32) -> bool {
        if self.fin {
            return true;
        }
        if self.t < self.time {
            self.t += dt;
        } else {
            self.fin = true;
        }
        false
    }
}

/// AbstractCupheadCamera.CalculateContainsBounds(padding).Contains(p): centro = transform.position (con temblor).
pub fn cam_contains(c: &Cam, p: (f32, f32), pad: (f32, f32)) -> bool {
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    let (hw, hh) = (HALF_W + pad.0, ORTHO + pad.1);
    // Rect.Contains: xMin <= x < xMax, yMin <= y < yMax
    p.0 >= cx - hw && p.0 < cx + hw && p.1 >= cy - hh && p.1 < cy + hh
}

/// CupheadLevelCamera.Bounds: (xMin, xMax, yMin, yMax).
pub fn cam_bounds(c: &Cam) -> (f32, f32, f32, f32) {
    let (cx, cy) = (c.x + c.shake.0, c.y + c.shake.1);
    (cx - HALF_W, cx + HALF_W, cy - ORTHO, cy + ORTHO)
}

/// RectUtils.NewFromCenter(...).Contains(p).
pub fn rect_contains(cx: f32, cy: f32, w: f32, h: f32, p: (f32, f32)) -> bool {
    p.0 >= cx - w * 0.5 && p.0 < cx + w * 0.5 && p.1 >= cy - h * 0.5 && p.1 < cy + h * 0.5
}

/// MinMax.RandomFloat (UnityEngine.Random.Range(min, max)).
pub fn rnd(rng: &mut u32, mm: (f32, f32)) -> f32 {
    rand_range(rng, mm.0, mm.1)
}
/// UnityEngine.Random.Range(int, int) (max exclusivo).
pub fn rnd_int(rng: &mut u32, min: i32, max: i32) -> i32 {
    rand_int(rng, min, max)
}
/// MathUtils.RandomBool / Rand.Bool.
pub fn rnd_bool(rng: &mut u32) -> bool {
    rand_bool(rng)
}

/// Contacto de un cast: coordenada en el eje del cast, distancia y collider.
#[derive(Clone, Copy, Debug)]
pub struct Hit {
    pub point: f32,
    pub dist: f32,
    pub col: i16,
}

/// Physics2D.BoxCast (o Raycast con `half_lat` = 0) contra la capa `kind`: primer contacto.
pub fn cast(g: &ForestGame, kind: u8, d: Dir, o: (f32, f32), half_lat: f32, max: f32) -> Option<Hit> {
    let mut best: Option<Hit> = None;
    let mut nearest = f32::INFINITY.to_bits();
    for i in candidates::cast(kind, d, o.0, half_lat, max) {
        let (c, dx, dy) = collider(g, i);
        if c.kind != kind || !g.col_enabled(i) {
            continue;
        }
        if let Some(h) = scene_cast(i, &c, dx, dy, d, o, half_lat.max(1e-4), 0.5, max)
            && super::super::geom::nearer(h.distance, &mut nearest)
        {
            best = Some(Hit { point: h.point, dist: h.distance, col: i });
        }
    }
    best
}

/// Physics2D.BoxCastAll hacia abajo: contactos ordenados por distancia (hasta 8).
pub fn cast_all_down(g: &ForestGame, kind: u8, o: (f32, f32), half_lat: f32, max: f32, out: &mut [Hit; 8]) -> usize {
    let mut n = 0;
    for i in candidates::cast(kind, Dir::Down, o.0, half_lat, max) {
        let (c, dx, dy) = collider(g, i);
        if c.kind != kind || !g.col_enabled(i) {
            continue;
        }
        if let Some(h) = scene_cast(i, &c, dx, dy, Dir::Down, o, half_lat, 0.5, max)
            && n < out.len()
        {
            out[n] = Hit { point: h.point, dist: h.distance, col: i };
            n += 1;
        }
    }
    // Insercion estable sin heap. Los empates conservan el orden de los colliders.
    for i in 1..n {
        let mut j = i;
        while j > 0 && out[j - 1].dist > out[j].dist {
            out.swap(j - 1, j);
            j -= 1;
        }
    }
    n
}

/// El collider es una LevelPlatform con canFallThrough.
pub fn fall_through(col: i16) -> bool {
    col >= 0
        && (col as usize) < COLLIDERS.len()
        && COLLIDERS[col as usize].platform
        && COLLIDERS[col as usize].fall_through
}

/// Mover (PlatformingLevelMovingPlatform) del que cuelga el collider, si hay.
pub fn mover_of(col: i16) -> i8 {
    if col >= 0 && (col as usize) < COLLIDERS.len() && COLLIDERS[col as usize].platform {
        COLLIDERS[col as usize].mover
    } else {
        -1
    }
}

/// Circulo contra caja alineada.
pub fn circle_box(cx: f32, cy: f32, r: f32, bx: f32, by: f32, hw: f32, hh: f32) -> bool {
    let dx = (cx - bx).abs() - hw;
    let dy = (cy - by).abs() - hh;
    let (ex, ey) = (dx.max(0.0), dy.max(0.0));
    ex * ex + ey * ey <= r * r
}

pub fn box_box(ax: f32, ay: f32, ahw: f32, ahh: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    (ax - bx).abs() <= ahw + bhw && (ay - by).abs() <= ahh + bhh
}

/// MathUtils.AngleToDirection.
pub fn angle_dir(deg: f32) -> (f32, f32) {
    let r = deg * core::f32::consts::PI * 2.0 / 360.0;
    (crate::math::cosf(r), crate::math::sinf(r))
}
