//! CircusPlatformingLevelBell (PlatformingLevelPathMovementEnemy, PingPong): campana que solo sirve para el parry.
use super::*;

/// pingpong_cr es la misma corrutina que la de las plataformas: mismos cuadros quietos en los extremos.
pub(super) fn path_mover(d: &PathDef, speed: f32) -> Mover {
    Mover { ox: d.x, oy: d.y, p0: d.p0, p1: d.p1, speed, going_up: true, delay: 0.0 }
}

/// Start(): MoveCallback(startPosition = 0.5) y, tras OnLevelStart, el tween que falta hasta 1.
pub(super) fn path_start(d: &PathDef, speed: f32) -> MoverState {
    let m = path_mover(d, speed);
    let half = 0.5 * movers::path_distance(&m) / speed;
    MoverState {
        x: d.x + (d.p0.0 + d.p1.0) * 0.5,
        y: d.y + (d.p0.1 + d.p1.1) * 0.5,
        going_up: true,
        phase: movers::MV_TWEEN,
        t: half,
    }
}

/// Clip Ring, que arranca con el parry.
pub const RING_LEN: f32 = 0.25;

#[derive(Clone, Copy)]
pub struct Bell {
    pub m: MoverState,
    /// timer_cr: tiempo con el collider apagado tras el parry (< 0 = encendido).
    pub off_t: f32,
    pub gone: bool,
}

impl Bell {
    pub fn col_on(&self) -> bool {
        !self.gone && self.off_t < 0.0
    }
}

pub fn init(d: &PathDef) -> Bell {
    Bell { m: path_start(d, BELL_SPEED), off_t: -1.0, gone: false }
}

pub fn update(b: &mut Bell, d: &PathDef, started: bool, dt: f32) {
    if b.off_t >= 0.0 {
        b.off_t = if b.off_t < BELL_COOLDOWN - EPS { b.off_t + dt } else { -1.0 };
    }
    if started {
        // El recorrido dura 0.55 s, 33 cuadros justos: en Steam media vuelta son 36 o 37 cuadros a partes iguales
        // (redondeo del deltaTime). Subir y bajar con velocidades apenas distintas da 36 + 37 y la misma fase media.
        let speed = if b.m.going_up { BELL_SPEED + 0.5 } else { BELL_SPEED - 0.5 };
        step_path(&path_mover(d, speed), &mut b.m, dt);
    }
}
