//! MountainPlatformingLevelScale (balanzas) y MountainPlatformingLevelElevatorHandler (elevador). Las dos mueven
//! colliders: corren al inicio del tick (game::step_platforms) con las fases del cuadro anterior en su orden de Unity:
//! WaitForFixedUpdate (tras la fisica) y luego las corrutinas de Update.
use super::camera::{OFFSET_LEFT, OFFSET_NONE, OFFSET_RIGHT};
use super::enemies::data::{ELEVATOR, SCALES};
use super::enemies::types::{Delay, ScaleDef};
use super::enemies::util::box_box;
use super::game::Terrain;
use super::scene_gen::{DOOR_COLS, MOVERS, MV_ELEVATOR, MV_SCALE};
use crate::math::sqrtf;

/// ScaleState.
pub const SCALE_RIGHT_DOWN: u8 = 0;
pub const SCALE_LEFT_DOWN: u8 = 1;
pub const SCALE_STILL: u8 = 2;

/// Fases de wait_cr / move_cr.
pub const EL_INIT: u8 = 0;
pub const EL_WAIT: u8 = 1;
pub const EL_SHAKE: u8 = 2;
/// `while (scrollingObject.y < middle.y)`.
pub const EL_UP: u8 = 3;
/// `while (t < time)` con el fondo en bucle.
pub const EL_LOOP: u8 = 4;
/// `while (easeingTime < endTime)`.
pub const EL_EASE: u8 = 5;
pub const EL_OFFSET: u8 = 6;
pub const EL_UNLOCK: u8 = 7;
pub const EL_DONE: u8 = 8;

/// Avisos de `elevator` para quien lleva la camara, el sonido y los spawners.
pub const EV_START: u8 = 1;
pub const EV_MOVE: u8 = 2;
pub const EV_END: u8 = 4;

#[derive(Clone, Copy, Default)]
pub struct Machines {
    /// ScaleState de cada balanza.
    pub scale: [u8; SCALES.len()],
    pub phase: u8,
    /// elevatorIsMoving.
    pub moving: bool,
    pub wait: Delay,
    /// t de `while (t < time)` y despues easeingTime.
    pub t: f32,
    pub end_time: f32,
    pub speed: f32,
}

pub fn init() -> Machines {
    Machines { scale: [SCALE_STILL; SCALES.len()], wait: Delay::new(1.0), speed: ELEVATOR.speed, ..Default::default() }
}

/// check_scale_cr con un solo jugador. `l`/`r` = y de cada plato, `l0`/`r0` = reposo.
fn scale(d: &ScaleDef, st: &mut u8, on: (bool, bool), y: (&mut f32, &mut f32), rest: (f32, f32), dt: f32) {
    let step = d.speed * dt;
    let (l, r) = y;
    let (l0, r0) = rest;
    if on.1 {
        if !on.0 {
            if *r > r0 - d.change {
                *r -= step;
                *st = SCALE_RIGHT_DOWN;
            }
            if *l < l0 + d.change {
                *l += step;
            }
        }
    } else {
        if *r < r0 {
            *r += step;
            *st = SCALE_LEFT_DOWN;
        } else if !on.0 {
            *st = SCALE_STILL;
        }
        if *l > l0 {
            *l -= step;
        }
    }
    if on.0 {
        if !on.1 {
            if *l > l0 - d.change {
                *l -= step;
                *st = SCALE_LEFT_DOWN;
            }
            if *r < r0 + d.change {
                *r += step;
            }
        }
    } else {
        if *l < l0 {
            *l += step;
            *st = SCALE_RIGHT_DOWN;
        } else if !on.1 {
            *st = SCALE_STILL;
        }
        if *r > r0 {
            *r -= step;
        }
    }
}

/// Balanzas: ScalePart.steppedOn = la caja del plato toca el collider del jugador `p` (centro y medios tamanos).
pub fn step_scales(g: &mut Terrain, p: (f32, f32, f32, f32), dt: f32) {
    for (i, d) in SCALES.iter().enumerate() {
        let (a, b) = (MV_SCALE + 2 * i, MV_SCALE + 2 * i + 1);
        let touch = |k: usize| {
            let m = &g.movers[k];
            box_box(m.x + d.off.0, m.y + d.off.1, d.half.0, d.half.1, p.0, p.1, p.2, p.3)
        };
        let on = (touch(a), touch(b));
        let (mut l, mut r) = (g.movers[a].y, g.movers[b].y);
        scale(d, &mut g.mach.scale[i], on, (&mut l, &mut r), (MOVERS[a].oy, MOVERS[b].oy), dt);
        g.movers[a].y = l;
        g.movers[b].y = r;
    }
}

/// `pos -= AngleToDirection(-45) * speed * FixedDelta`.
fn climb(g: &mut Terrain, dt: f32) {
    const C: f32 = core::f32::consts::FRAC_1_SQRT_2;
    let s = g.mach.speed;
    let m = &mut g.movers[MV_ELEVATOR];
    m.x -= C * s * dt;
    m.y += C * s * dt;
}

/// Un cuadro de wait_cr, lock_camera_cr, move_cr y easeTime. `px` = transform.position.x del jugador.
pub fn step_elevator(g: &mut Terrain, px: f32, dt: f32) -> u8 {
    let total = {
        let (dx, dy) = (ELEVATOR.point_a.0 - ELEVATOR.start.0, ELEVATOR.point_a.1 - ELEVATOR.start.1);
        sqrtf(dx * dx + dy * dy)
    };
    let mut ev = 0;
    match g.mach.phase {
        EL_INIT => {
            if g.mach.wait.poll(dt) {
                g.mach.phase = EL_WAIT;
                return step_elevator(g, px, dt);
            }
        }
        EL_WAIT => {
            if px > ELEVATOR.trigger_x {
                g.cam.locked = true;
                for c in DOOR_COLS {
                    g.set_col_enabled(c, true);
                }
                g.mach.wait = Delay::new(0.9);
                g.mach.wait.poll(dt);
                g.mach.phase = EL_SHAKE;
                ev |= EV_START;
            } else {
                // lock_camera_cr: LockCamera(camara > triggerPoint) y suelta si el jugador esta antes
                g.cam.locked = false;
            }
        }
        EL_SHAKE => {
            if g.mach.wait.poll(dt) {
                g.mach.moving = true;
                g.mach.phase = EL_UP;
                climb(g, dt);
                ev |= EV_MOVE;
            }
        }
        EL_UP => {
            // middle.y = mitad del camino de ScrollingPieces a pointA
            let middle = (ELEVATOR.start.1 + ELEVATOR.point_a.1) * 0.5;
            if g.movers[MV_ELEVATOR].y < middle {
                climb(g, dt);
            } else {
                g.mach.t = dt;
                g.mach.phase = EL_LOOP;
            }
        }
        EL_LOOP => {
            if g.mach.t < ELEVATOR.time {
                g.mach.t += dt;
            } else {
                g.mach.end_time = total / ELEVATOR.speed;
                // StartCoroutine(easeTime): su primer paso va antes del primer `pos -=` de move_cr
                g.mach.t = 0.0;
                ease_speed(g, dt);
                climb(g, dt);
                g.mach.phase = EL_EASE;
            }
        }
        EL_EASE => {
            if g.mach.t < g.mach.end_time {
                climb(g, dt);
                ease_speed(g, dt);
            } else {
                g.mach.moving = false;
                // OffsetCamera(true, jugador a la izquierda de la camara)
                g.cam.offset = if px < g.cam.x + g.cam.shake.0 { OFFSET_LEFT } else { OFFSET_RIGHT };
                g.mach.wait = Delay::new(0.5);
                g.mach.wait.poll(dt);
                g.mach.phase = EL_OFFSET;
                ev |= EV_END;
            }
        }
        EL_OFFSET => {
            if g.mach.wait.poll(dt) {
                g.cam.offset = OFFSET_NONE;
                g.mach.wait = Delay::new(0.5);
                g.mach.wait.poll(dt);
                g.mach.phase = EL_UNLOCK;
            }
        }
        EL_UNLOCK => {
            if g.mach.wait.poll(dt) {
                g.cam.locked = false;
                g.mach.phase = EL_DONE;
            }
        }
        _ => {}
    }
    ev
}

/// easeTime(endTime): speed = Lerp(startSpeed, 0, easeingTime / time).
fn ease_speed(g: &mut Terrain, dt: f32) {
    let m = &mut g.mach;
    if m.t < m.end_time {
        m.t += dt;
        m.speed = ELEVATOR.speed * (1.0 - (m.t / m.end_time).clamp(0.0, 1.0));
    }
}
