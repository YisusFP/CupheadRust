//! Geometria de Forest Follies y `Physics2D.BoxCast` contra cajas giradas (todas las cajas del nivel son
//! BoxCollider2D trigger; `queriesHitTriggers` esta activo, asi que los casts del motor los ven).
//! Capas (LevelPlayerMotor: wallMask 1<<18, ceilingMask 1<<19, groundMask 1<<20).

use crate::math::{cosf, sinf};

pub const GROUND: u8 = 0;
pub const WALL: u8 = 1;
pub const CEIL: u8 = 2;

/// Caja del nivel. `rot` en grados (z). `mover` >= 0: (cx, cy) son relativos al origen de `MOVERS[mover]`.
#[derive(Clone, Copy, Debug)]
pub struct Col {
    pub kind: u8,
    /// Tiene LevelPlatform (plataforma de un sentido: solo esta en la capa de suelo).
    pub platform: bool,
    pub fall_through: bool,
    pub cx: f32,
    pub cy: f32,
    pub hw: f32,
    pub hh: f32,
    pub rot: f32,
    /// Escala x en mundo del transform (lossyScale.x): Move() suma vector * dt en localPosition del hijo.
    pub sx: f32,
    pub mover: i8,
    /// PlatformingLevelPlatformSag.sagAmount (0 = no se hunde).
    pub sag: f32,
}

/// PlatformingLevelMovingPlatform: `_offset` (posicion inicial) y path de dos puntos.
#[derive(Clone, Copy, Debug)]
pub struct Mover {
    pub ox: f32,
    pub oy: f32,
    pub p0: (f32, f32),
    pub p1: (f32, f32),
    pub speed: f32,
    pub going_up: bool,
    pub delay: f32,
}

/// TreePlatformingLevelMosquito: posicion de escena (startPos), YPositionUp, returnTime, reappearDelay, Type,
/// projectileShootsUP/ShootUpTime/Speed y la LevelPlatform hija relativa al mosquito (el mover del collider).
#[derive(Clone, Copy, Debug)]
pub struct Mosq {
    pub x: f32,
    pub y: f32,
    pub y_up: f32,
    pub return_time: f32,
    pub reappear: f32,
    pub kind: u8,
    pub shoots_up: bool,
    pub shoot_up_time: f32,
    pub speed: f32,
    pub plat: (f32, f32),
}

/// PlatformingLevelPitMoveTrigger: si el centro del jugador entra en [x0, x1) x [y0, y1) pone LevelPit.ExtraOffset.
#[derive(Clone, Copy, Debug)]
pub struct PitTrigger {
    pub x0: f32,
    pub y0: f32,
    pub x1: f32,
    pub y1: f32,
    pub offset: f32,
}

/// Transform local de Unity (posicion, giro z en grados, escala) de un nivel de la jerarquia de una LevelPlatform.
#[derive(Clone, Copy, Debug)]
pub struct Tr {
    pub x: f32,
    pub y: f32,
    pub rot: f32,
    pub sx: f32,
    pub sy: f32,
}

/// InverseTransformPoint nivel por nivel (raiz -> hoja): (p - pos) girado -rot / escala. Cada nivel redondea en
/// f32, igual que Unity: con Gameplay (2756.5527) / plataforma (8049.4473) / Collider (-24) el paso de 8.166667
/// queda en 8.166016 en x ~10 600 (traza 145127 f2199-2209); sumarlo en mundo da 8.166992.
pub fn chain_to_local(chain: &[Tr], px: f32, py: f32) -> (f32, f32) {
    let (mut x, mut y) = (px, py);
    for t in chain {
        let (rx, ry) = (x - t.x, y - t.y);
        if t.rot != 0.0 {
            let r = t.rot.to_radians();
            let (c, s) = (crate::math::cosf(r), crate::math::sinf(r));
            x = (rx * c + ry * s) / t.sx;
            y = (-rx * s + ry * c) / t.sy;
        } else {
            x = rx / t.sx;
            y = ry / t.sy;
        }
    }
    (x, y)
}

/// TransformPoint nivel por nivel (hoja -> raiz): pos + rot(escala * p).
pub fn chain_to_world(chain: &[Tr], lx: f32, ly: f32) -> (f32, f32) {
    let (mut x, mut y) = (lx, ly);
    for t in chain.iter().rev() {
        let (sx, sy) = (x * t.sx, y * t.sy);
        if t.rot != 0.0 {
            let r = t.rot.to_radians();
            let (c, s) = (crate::math::cosf(r), crate::math::sinf(r));
            x = t.x + (c * sx - s * sy);
            y = t.y + (s * sx + c * sy);
        } else {
            x = t.x + sx;
            y = t.y + sy;
        }
    }
    (x, y)
}

/// Vertices en mundo de una caja girada desplazada por (dx, dy).
pub fn corners(c: &Col, dx: f32, dy: f32) -> [(f32, f32); 4] {
    let r = c.rot * (core::f32::consts::PI / 180.0);
    corners_with_axes(c, dx, dy, (sinf(r), cosf(r)))
}

#[inline]
pub(super) fn corners_with_axes(c: &Col, dx: f32, dy: f32, (s, co): (f32, f32)) -> [(f32, f32); 4] {
    let (cx, cy) = (c.cx + dx, c.cy + dy);
    let ax = (co * c.hw, s * c.hw);
    let ay = (-s * c.hh, co * c.hh);
    [
        (cx - ax.0 - ay.0, cy - ax.1 - ay.1),
        (cx + ax.0 - ay.0, cy + ax.1 - ay.1),
        (cx + ax.0 + ay.0, cy + ax.1 + ay.1),
        (cx - ax.0 + ay.0, cy - ax.1 + ay.1),
    ]
}

/// Direcciones de cast.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Dir {
    Down,
    Up,
    Left,
    Right,
}

/// (lateral, avance) con el cast avanzando hacia `avance` decreciente.
#[inline]
fn to_local(d: Dir, p: (f32, f32)) -> (f32, f32) {
    match d {
        Dir::Down => (p.0, p.1),
        Dir::Up => (p.0, -p.1),
        Dir::Left => (p.1, p.0),
        Dir::Right => (p.1, -p.0),
    }
}

#[inline]
fn from_along(d: Dir, along: f32) -> f32 {
    match d {
        Dir::Down | Dir::Left => along,
        Dir::Up | Dir::Right => -along,
    }
}

/// Resultado de un BoxCast contra una caja: coordenada de contacto en el eje del cast (y para
/// Down/Up, x para Left/Right) y distancia recorrida.
#[derive(Clone, Copy, Debug)]
pub struct CastHit {
    pub point: f32,
    pub distance: f32,
}

/// Box2D separa las formas `b2_linearSlop` (0.005) al calcular el contacto de un cast: de lado, la caja del cast
/// toca una cara casi vertical 0.005 px antes. En la orilla derecha de Collider (2.0444 grados) eso sube el punto
/// de contacto 0.13 px (traza 135212 f4746: 319.3818 en Steam, 319.2496 sin el margen).
const CAST_SKIN: f32 = 0.005;

/// Physics2D.BoxCast de una caja alineada (centro `o`, medio-tamano lateral `half_lat` y 0.5 en el eje
/// del cast, como las cajas de 1 px del motor) contra una caja girada. `None` si no la toca en `max_dist`.
/// Si la caja ya se solapa al empezar, Unity devuelve distancia 0 y el contacto en la cara de salida.
#[allow(clippy::too_many_arguments)]
pub fn box_cast(
    c: &Col,
    dx: f32,
    dy: f32,
    d: Dir,
    o: (f32, f32),
    half_lat: f32,
    half_along: f32,
    max_dist: f32,
) -> Option<CastHit> {
    cast_impl::<true>(usize::MAX, c, dx, dy, d, o, half_lat, half_along, max_dist)
}

#[inline]
#[allow(clippy::too_many_arguments)]
pub(super) fn scene_cast(id: i16, c: &Col, dx: f32, dy: f32, d: Dir, o: (f32, f32),
                         half_lat: f32, half_along: f32, max_dist: f32) -> Option<CastHit> {
    cast_impl::<true>(id as usize, c, dx, dy, d, o, half_lat, half_along, max_dist)
}

#[allow(clippy::too_many_arguments)]
fn cast_impl<const FAST: bool>(
    id: usize,
    c: &Col,
    dx: f32,
    dy: f32,
    d: Dir,
    o: (f32, f32),
    half_lat: f32,
    half_along: f32,
    max_dist: f32,
) -> Option<CastHit> {
    let (ol, oa) = to_local(d, o);
    let (lmin, lmax) = (ol - half_lat - CAST_SKIN, ol + half_lat + CAST_SKIN);
    let lead = oa - half_along;
    // Moving platforms can cross bucket boundaries. Reject only boxes whose
    // conservative projection misses the strip, before sin/cos and clipping.
    let (lat, along) = to_local(d, (c.cx + dx, c.cy + dy));
    let extent = c.hw + c.hh + 1.0;
    if lat + extent < lmin || lat - extent > lmax
        || along + extent < lead - max_dist || along - extent > oa + half_along
    {
        return None;
    }
    // Clipping an axis-aligned box to a lateral strip leaves its along
    // interval intact. Keep inclusive edges and the original overlap rules.
    if FAST && c.rot == 0.0 {
        let (w, h) = match d {
            Dir::Left | Dir::Right => (c.hh, c.hw),
            _ => (c.hw, c.hh),
        };
        if lat + w < lmin || lat - w > lmax {
            return None;
        }
        return cast_interval(d, oa, lead, half_along, max_dist, along - h, along + h);
    }
    // Recorte Sutherland-Hodgman del poligono a la franja lateral [lmin, lmax].
    let mut poly: [(f32, f32); 8] = [(0.0, 0.0); 8];
    let mut n = 0usize;
    let rad = c.rot * (core::f32::consts::PI / 180.0);
    let axes = super::projectiles::axes(id, rad);
    for p in corners_with_axes(c, dx, dy, axes) {
        poly[n] = to_local(d, p);
        n += 1;
    }
    let mut tmp: [(f32, f32); 8] = [(0.0, 0.0); 8];
    for (bound, keep_ge) in [(lmin, true), (lmax, false)] {
        let mut m = 0usize;
        for i in 0..n {
            let a = poly[i];
            let b = poly[if i + 1 == n { 0 } else { i + 1 }];
            let ina = if keep_ge { a.0 >= bound } else { a.0 <= bound };
            let inb = if keep_ge { b.0 >= bound } else { b.0 <= bound };
            if ina && m < 8 {
                tmp[m] = a;
                m += 1;
            }
            if ina != inb && m < 8 {
                let t = (bound - a.0) / (b.0 - a.0);
                tmp[m] = (bound, a.1 + (b.1 - a.1) * t);
                m += 1;
            }
        }
        poly = tmp;
        n = m;
        if n == 0 {
            return None;
        }
    }
    let mut amax = f32::MIN;
    let mut amin = f32::MAX;
    for p in poly.iter().take(n) {
        amax = amax.max(p.1);
        amin = amin.min(p.1);
    }
    cast_interval(d, oa, lead, half_along, max_dist, amin, amax)
}

#[inline]
fn cast_interval(d: Dir, oa: f32, lead: f32, half_along: f32, max_dist: f32, amin: f32, amax: f32) -> Option<CastHit> {
    if amax <= lead {
        let dist = lead - amax;
        if dist > max_dist {
            return None;
        }
        Some(CastHit { point: from_along(d, amax), distance: dist })
    } else if amin < oa + half_along {
        // BoxCast que empieza solapado: Unity da distance 0 y el punto en el origen del cast (no en la cara de
        // delante): techo del arbol 150719 f6058, up.pos = centro del jugador.
        Some(CastHit { point: from_along(d, oa), distance: 0.0 })
    } else {
        None
    }
}

/// Un circulo (x, y, r) toca la caja girada `c` desplazada por (dx, dy) (punto mas cercano en el espacio local).
pub fn circle_hits_box(c: &Col, dx: f32, dy: f32, x: f32, y: f32, r: f32) -> bool {
    circle_with_axes(c, dx, dy, x, y, r, |rad| (sinf(rad), cosf(rad)))
}

#[inline]
pub(super) fn circle_with_axes(
    c: &Col, dx: f32, dy: f32, x: f32, y: f32, r: f32, axes: impl FnOnce(f32) -> (f32, f32),
) -> bool {
    let (rx, ry) = (x - (c.cx + dx), y - (c.cy + dy));
    let extent = c.hw + c.hh + r + 1.0;
    if rx.abs() > extent || ry.abs() > extent {
        return false;
    }
    // Most static tiles are axis-aligned. Keep the same clamp and radius test.
    let (lx, ly) = if c.rot == 0.0 {
        (rx, ry)
    } else {
        let rad = c.rot * (core::f32::consts::PI / 180.0);
        let (s, co) = axes(rad);
        (rx * co + ry * s, -rx * s + ry * co)
    };
    let (qx, qy) = (lx.clamp(-c.hw, c.hw), ly.clamp(-c.hh, c.hh));
    (lx - qx) * (lx - qx) + (ly - qy) * (ly - qy) <= r * r
}

// box_cast only returns nonnegative distances. Their IEEE-754 magnitudes
// sort as unsigned integers. Never speculatively compare the payload of a
// vacant Option on PSP (c.olt.s can trap on stale stack bits).
#[inline]
pub(super) fn nearer(distance: f32, best: &mut u32) -> bool {
    let key = distance.to_bits() & 0x7fff_ffff; // normalize signed zero
    if key < *best {
        *best = key;
        true
    } else {
        false
    }
}

#[test]
fn axis_cast_matches_clipped_scene_boxes() {
    super::projectiles::prepare();
    for (id, c) in super::scene_gen::COLLIDERS.iter().enumerate() {
        for d in [Dir::Left, Dir::Right, Dir::Down, Dir::Up] {
            for x in [-c.hw-25.0, -c.hw, 0.0, c.hw, c.hw+25.0] {
                for y in [-c.hh-1000.5, -c.hh, 0.0, c.hh, c.hh+0.5, c.hh+1000.5] {
                    let o = (c.cx + x + 8.25, c.cy + y - 3.5);
                    let hit = |h: CastHit| (h.point, h.distance);
                    assert_eq!(
                        scene_cast(id as i16, c, 8.25, -3.5, d, o, 25.0, 0.5, 1000.0).map(hit),
                        cast_impl::<false>(usize::MAX, c, 8.25, -3.5, d, o, 25.0, 0.5, 1000.0).map(hit)
                    );
                }
            }
        }
    }
}

#[test]
fn first_contact_and_equal_distances_keep_scene_order() {
    let mut best = f32::INFINITY.to_bits();
    assert!(!nearer(f32::from_bits(0x7f80_0001), &mut best));
    assert!(nearer(2000.0, &mut best));
    assert!(!nearer(2000.0, &mut best));
    assert!(nearer(0.125, &mut best));
    assert!(!nearer(0.25, &mut best));
    assert!(nearer(-0.0, &mut best));
    assert!(!nearer(0.0, &mut best));
}
