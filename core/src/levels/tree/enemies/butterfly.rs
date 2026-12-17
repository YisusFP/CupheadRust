//! TreePlatformingLevelButterflySpawner y sus 5 TreePlatformingLevelButterfly (prefab SmallButterfly): decorado que
//! vuela de un lado de la camara al otro; la rosa (color 3, hijo "Pink") lleva un ParrySwitch que el jugador puede
//! parrear (OnActivate -> Deactivate). Corrutinas con CupheadTime.Delta en el Update:
//! - spawner_cr: WaitForSeconds(6) desde Awake; con el jugador pasado startButterflies.x y por debajo de
//!   endButterflies.y toma una inactiva (cede un cuadro), la pone a 50 px fuera de la camara (Bounds) a la izquierda
//!   o a la derecha con y al azar, Init y WaitForSeconds(1.5..3).
//! - move_cr: avanza solo cuando frameTime pasa 1/12 s, y entonces velocity * Delta de ese cuadro (12 fps).
//! - switch_y_cr: WaitForSeconds(3..6) y la vy pasa a -vy con un Lerp de 1..2 s; otra vez.
//! - adjust_x_speed: WaitForSeconds(4..6) y luego su `while (t < time)` no suma t: vx queda en endVel para siempre.
//! - check_dist_cr: a mas de 2000 px de la camara, Deactivate.
//! El estado del Animator (P1..P4 y Counter) es solo dibujo: se guarda el estado elegido.

use super::super::camera::{Cam, HALF_W, ORTHO};
use super::cr::UWait;
use super::data::BUTTERFLY_SPAWNER;
use super::util::{rnd, rnd_int};

pub const BUTTERFLIES: usize = 5;
const INITIAL_DELAY: f32 = 6.0;
const CREATE_DELAY: f32 = 0.1;
const DELAY: (f32, f32) = (1.5, 3.0);
const VEL_X: (f32, f32) = (300.0, 600.0);
const VEL_Y: (i32, i32) = (100, 200);
const OFFSET: f32 = 50.0;
const FRAME_TIME: f32 = 1.0 / 12.0;
const MAX_DIST: f32 = 2000.0;
/// Rosa: color 3.
pub const PINK: u8 = 3;
/// Giro z del prefab (20 grados; con escala -1 pasa a -20).
pub const ROT: f32 = 20.0;
/// BoxCollider2D del ParrySwitch (hijo Pink): offset y medio tamano.
const PARRY_OFF: (f32, f32) = (3.6, 0.0);
const PARRY_HALF: (f32, f32) = (21.49 / 2.0, 33.8 / 2.0);

const B_ACTIVE: u8 = 1;
/// switch_y_cr esta en su Lerp.
const B_SWITCHING: u8 = 2;
/// adjust_x_speed paso su espera (vx fija en endVel).
const B_X_STUCK: u8 = 4;

#[derive(Clone, Copy, Default)]
pub struct Butterfly {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    frame_t: f32,
    /// switch_y_cr: t, time y startVel (endVel = -startVel).
    sy_t: f32,
    sy_time: f32,
    sy_start: f32,
    sy_wait: UWait,
    /// adjust_x_speed: endVel y su espera.
    ax_end: f32,
    ax_wait: UWait,
    pub flags: u8,
    /// SelectColor (1..4; 4 deja los tres sprites apagados).
    pub color: u8,
    /// transform.SetScale(+-1).
    pub scale: i8,
    /// Estado P1..P4 del Animator.
    pub anim: u8,
}

impl Butterfly {
    pub fn active(&self) -> bool {
        self.flags & B_ACTIVE != 0
    }
}

#[derive(Clone, Copy, Default)]
pub struct ButterflySpawner {
    /// instantiate_butterflies (0.1 s) y spawner_cr (6 s) desde Awake.
    create: UWait,
    wait: UWait,
    created: bool,
    /// spawner_cr: 0 = espera inicial / entre mariposas, 1 = mirando al jugador, 2 = ya eligio (cede un cuadro).
    phase: u8,
    pick: u8,
}

pub fn init() -> ButterflySpawner {
    ButterflySpawner {
        create: UWait::start(CREATE_DELAY, 0.0),
        wait: UWait::start(INITIAL_DELAY, 0.0),
        ..Default::default()
    }
}

/// Un Update del spawner y de las mariposas. `pc`: posicion (transform) del jugador.
pub fn update(
    sp: &mut ButterflySpawner,
    bs: &mut [Butterfly; BUTTERFLIES],
    rng: &mut u32,
    cam: &Cam,
    p: (f32, f32),
    dt: f32,
) {
    if !sp.created && sp.create.poll(dt) {
        // cinco instancias inactivas 10000 px por debajo del spawner (Start: maxCounter, solo dibujo)
        sp.created = true;
    }
    spawner(sp, bs, rng, cam, p, dt);
    let (cx, cy) = (cam.x + cam.shake.0, cam.y + cam.shake.1);
    for b in bs.iter_mut().filter(|b| b.active()) {
        step(b, rng, (cx, cy), dt);
    }
}

fn spawner(
    sp: &mut ButterflySpawner,
    bs: &mut [Butterfly; BUTTERFLIES],
    rng: &mut u32,
    cam: &Cam,
    p: (f32, f32),
    dt: f32,
) {
    match sp.phase {
        0 => {
            if sp.wait.poll(dt) {
                sp.phase = 1;
                look(sp, bs, p);
            }
        }
        1 => look(sp, bs, p),
        _ => {
            spawn(&mut bs[sp.pick as usize], rng, cam);
            // WaitForSeconds(delay.RandomFloat()) cuenta ya este cuadro
            sp.wait = UWait::start(rnd(rng, DELAY), dt);
            sp.phase = 0;
        }
    }
}

/// Cabeza del bucle: jugador pasado startButterflies, por debajo de endButterflies y una mariposa libre.
fn look(sp: &mut ButterflySpawner, bs: &[Butterfly; BUTTERFLIES], p: (f32, f32)) {
    if p.0 < BUTTERFLY_SPAWNER.start_x || p.1 > BUTTERFLY_SPAWNER.end_y {
        return;
    }
    if let Some(i) = bs.iter().position(|b| !b.active()) {
        sp.pick = i as u8;
        sp.phase = 2;
    }
}

fn spawn(b: &mut Butterfly, rng: &mut u32, cam: &Cam) {
    let (cx, cy) = (cam.x + cam.shake.0, cam.y + cam.shake.1);
    let on_left = rnd_int(rng, 0, 2) == 0;
    let y = rnd(rng, (cy - ORTHO + OFFSET, cy + ORTHO - OFFSET));
    let x = if on_left { cx - HALF_W - OFFSET } else { cx + HALF_W + OFFSET };
    let vx = rnd(rng, VEL_X);
    // (!Rand.Bool()) ? -(int)velocityY : (int)velocityY
    let up = rnd_int(rng, 0, 2) == 0;
    let vy = rnd_int(rng, VEL_Y.0, VEL_Y.1) as f32;
    let vy = if up { vy } else { -vy };
    let color = rnd_int(rng, 1, 5) as u8;
    *b = Butterfly {
        x,
        y,
        vx: if on_left { vx } else { -vx },
        vy,
        flags: B_ACTIVE,
        color,
        scale: if on_left { 1 } else { -1 },
        anim: rnd_int(rng, 1, 5) as u8,
        ..Default::default()
    };
    // switch_y_cr y adjust_x_speed hasta su primera espera (Setup las arranca en este cuadro)
    b.sy_time = rnd(rng, (1.0, 2.0));
    b.sy_start = b.vy;
    b.sy_wait = UWait::start(rnd(rng, (3.0, 6.0)), 0.0);
    let _ = rnd(rng, (1.0, 2.0));
    let end = rnd(rng, VEL_X);
    b.ax_end = if b.vx >= 0.0 { end } else { -end };
    b.ax_wait = UWait::start(rnd(rng, (4.0, 6.0)), 0.0);
}

fn step(b: &mut Butterfly, rng: &mut u32, cam: (f32, f32), dt: f32) {
    // check_dist_cr
    let (dx, dy) = (cam.0 - b.x, cam.1 - b.y);
    if crate::math::sqrtf(dx * dx + dy * dy) > MAX_DIST {
        b.flags = 0;
        return;
    }
    // move_cr
    b.frame_t += dt;
    if b.frame_t > FRAME_TIME {
        b.frame_t -= FRAME_TIME;
        b.x += b.vx * dt;
        b.y += b.vy * dt;
    }
    // switch_y_cr
    if b.flags & B_SWITCHING == 0 {
        if b.sy_wait.poll(dt) {
            b.flags |= B_SWITCHING;
            switch_y(b, rng, dt);
        }
    } else {
        switch_y(b, rng, dt);
    }
    // adjust_x_speed
    if b.flags & B_X_STUCK != 0 {
        b.vx = b.ax_end;
    } else if b.ax_wait.poll(dt) {
        b.flags |= B_X_STUCK;
        b.vx = b.ax_end;
    }
}

fn switch_y(b: &mut Butterfly, rng: &mut u32, dt: f32) {
    if b.sy_t < b.sy_time {
        b.sy_t += dt;
        b.vy = b.sy_start + (-b.sy_start - b.sy_start) * (b.sy_t / b.sy_time).min(1.0);
        return;
    }
    // velocity.y = endVel; t = 0; las velocidades se invierten; yield return null y otra espera
    b.vy = -b.sy_start;
    b.sy_start = b.vy;
    b.sy_t = 0.0;
    b.flags &= !B_SWITCHING;
    b.sy_wait = UWait::start(rnd(rng, (3.0, 6.0)), 0.0);
}

/// Parry contra el ParrySwitch de una mariposa rosa activa: (x, y) de su collider si lo alcanza el circulo (px, py, r).
pub fn parry(bs: &mut [Butterfly; BUTTERFLIES], px: f32, py: f32, r: f32) -> Option<(f32, f32)> {
    for b in bs.iter_mut().filter(|b| b.active() && b.color == PINK) {
        let s = b.scale as f32;
        let a = (ROT * s) * (core::f32::consts::PI / 180.0);
        let (sn, cs) = (crate::math::sinf(a), crate::math::cosf(a));
        // centro del collider: offset local con la escala y el giro del padre
        let (ox, oy) = (PARRY_OFF.0 * s, PARRY_OFF.1);
        let (cx, cy) = (b.x + ox * cs - oy * sn, b.y + ox * sn + oy * cs);
        // jugador en el espacio de la caja
        let (rx, ry) = (px - cx, py - cy);
        let (lx, ly) = (rx * cs + ry * sn, -rx * sn + ry * cs);
        let (qx, qy) = (lx.clamp(-PARRY_HALF.0, PARRY_HALF.0), ly.clamp(-PARRY_HALF.1, PARRY_HALF.1));
        if (lx - qx) * (lx - qx) + (ly - qy) * (ly - qy) <= r * r {
            // OnParryPostPause -> DispatchEvent -> Deactivate
            b.flags = 0;
            return Some((cx, cy));
        }
    }
    None
}
