//! Roundabout (WeaponBoomerang + WeaponBoomerangProjectile.basic_cr), disparo basico.
//! WeaponProperties.LevelWeaponBoomerang.Basic: fireRate 0.25, speed 1400, damage 8.5,
//! xDistance "550,450,520,480", yDistance "100,50,80,70".
use crate::levels::frogs::ease::{ease_in_sine, ease_out_sine};
use crate::math::{cosf, sinf};

pub const SPEED: f32 = 1400.0;
pub const DAMAGE: f32 = 8.5;
pub const DISTANCES: [(f32, f32); 4] = [(550.0, 100.0), (450.0, 50.0), (520.0, 80.0), (480.0, 70.0)];

#[derive(Clone, Copy, Default, Debug)]
pub struct BoomerangShot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub fwd: (f32, f32),
    pub lat: (f32, f32),
    pub fwd_dist: f32,
    pub lat_dist: f32,
    pub stage: u8, // 0 ida, 1 regreso, 2 recto hacia atras
    pub t: f32,
    pub seg_start: (f32, f32),
    pub origin: (f32, f32),
}

/// Indice que avanza en cada disparo (distanceIndex arranca en Random.Range(0, 4)).
pub fn fire_basic(x: f32, y: f32, aim_deg: f32, look_x: f32, dist_index: &mut usize) -> BoomerangShot {
    *dist_index = (*dist_index + 1) % DISTANCES.len();
    let (fd, ld) = DISTANCES[*dist_index];
    let r = aim_deg.to_radians();
    let fwd = (cosf(r), sinf(r));
    let lat = (-fwd.1 * look_x, fwd.0 * look_x);
    // Start -> basic_cr: la primera vuelta de move_cr (t = 0, posicion = inicio) ya corre al nacer, asi que el
    // primer FixedUpdate ya avanza (Steam veggies 180758 f1434 nace, f1435 ya se movio 23.3 px).
    BoomerangShot {
        active: true,
        x,
        y,
        fwd,
        lat,
        fwd_dist: fd,
        lat_dist: ld,
        stage: 0,
        t: 1.0 / 60.0,
        seg_start: (x, y),
        origin: (x, y),
    }
}

fn move_time(s: &BoomerangShot) -> f32 {
    s.fwd_dist / SPEED * core::f32::consts::FRAC_PI_2
}

fn seg_end(s: &BoomerangShot) -> (f32, f32) {
    let (ox, oy) = s.origin;
    if s.stage == 0 {
        (ox + s.fwd.0 * s.fwd_dist + s.lat.0 * s.lat_dist * 0.5, oy + s.fwd.1 * s.fwd_dist + s.lat.1 * s.lat_dist * 0.5)
    } else {
        (ox + s.lat.0 * s.lat_dist, oy + s.lat.1 * s.lat_dist)
    }
}

/// move_cr: posicion = inicio + fwd*ease(f) + lat*ease(l); al acabar se pega al destino.
pub fn update(s: &mut BoomerangShot, dt: f32) {
    if !s.active {
        return;
    }
    if s.stage == 2 {
        s.x -= s.fwd.0 * SPEED * dt;
        s.y -= s.fwd.1 * SPEED * dt;
        return;
    }
    let time = move_time(s);
    let end = seg_end(s);
    if s.t < time {
        let (rx, ry) = (end.0 - s.seg_start.0, end.1 - s.seg_start.1);
        let fm = s.fwd.0 * rx + s.fwd.1 * ry;
        let lm = s.lat.0 * rx + s.lat.1 * ry;
        let v = s.t / time;
        let (fe, le) = if s.stage == 0 {
            (ease_out_sine(0.0, fm, v), ease_in_sine(0.0, lm, v))
        } else {
            (ease_in_sine(0.0, fm, v), ease_out_sine(0.0, lm, v))
        };
        s.x = s.seg_start.0 + s.fwd.0 * fe + s.lat.0 * le;
        s.y = s.seg_start.1 + s.fwd.1 * fe + s.lat.1 * le;
        s.t += dt;
    } else {
        // move_cr pega la posicion al destino y basic_cr sigue sin ceder: el tramo siguiente hace su vuelta con
        // t = 0 (misma posicion) y el vuelo final ya suma su primer AddPosition en este cuadro.
        s.x = end.0;
        s.y = end.1;
        s.stage += 1;
        s.t = dt;
        s.seg_start = end;
        if s.stage == 2 {
            s.x -= s.fwd.0 * SPEED * dt;
            s.y -= s.fwd.1 * SPEED * dt;
        }
    }
}
