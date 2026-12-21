//! Laser o haz con aviso: primero se dibuja sin lastimar (`telegraph_secs`) y luego dana (`active_secs`).
//!
//! `BeamSpec` es el ataque (solo lectura) y `Beam` su estado vivo, con todos los bytes en cero = apagado. El haz es un
//! rectangulo que nace en su origen y se extiende `length` px; dana con la misma `obb_box` que Hilda y la flor.
//! Anclado al jefe (`BeamAnchor::Boss`) lo sigue si se mueve, pero el angulo queda fijo desde que empieza el aviso:
//! lo que se avisa es lo que dispara.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::common::obb_box;
use super::proj::{angle_of, rotate};
use core::f32::consts::PI;

/// Respecto de que se mide el origen de un haz.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum BeamAnchor {
    /// Desplazamiento desde la posicion actual del jefe.
    Boss,
    /// Punto fijo de la arena.
    Arena,
}

/// Un haz en la linea de tiempo de una fase.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BeamSpec {
    /// Inicio del aviso, en segundos desde el inicio de la fase.
    pub at_time: f32,
    /// Cada cuantos segundos se repite (0 = una sola vez). Si vuelve a tocarle sin haber terminado, empieza de nuevo.
    pub repeat_every: f32,
    pub ox: f32,
    pub oy: f32,
    /// Grados (0 = derecha, contra reloj). Con `aim` se suman a la direccion del jugador.
    pub angle: f32,
    pub length: f32,
    /// Grosor total.
    pub width: f32,
    /// Segundos de aviso: se ve, no dana.
    pub telegraph_secs: f32,
    /// Segundos que dana despues del aviso.
    pub active_secs: f32,
    /// Bit `i` encendido = activo en la fase `i`.
    pub phase_mask: u8,
    pub anchor: BeamAnchor,
    /// Apunta al jugador en el instante en que empieza el aviso.
    pub aim: bool,
}

// Formato estable: forma parte del archivo de un `LevelSpec`.
const _: () = assert!(core::mem::size_of::<BeamSpec>() == 40);

impl BeamSpec {
    /// Casilla vacia (no se usa si `n_beams` no la cuenta).
    pub const NONE: BeamSpec = BeamSpec {
        at_time: 0.0,
        repeat_every: 0.0,
        ox: 0.0,
        oy: 0.0,
        angle: 0.0,
        length: 0.0,
        width: 0.0,
        telegraph_secs: 0.0,
        active_secs: 0.0,
        phase_mask: 0,
        anchor: BeamAnchor::Boss,
        aim: false,
    };

    /// Deja valores seguros; una repeticion nunca corta al haz anterior.
    pub fn sanitized(mut self) -> Self {
        for v in [
            &mut self.at_time,
            &mut self.length,
            &mut self.width,
            &mut self.telegraph_secs,
            &mut self.active_secs,
            &mut self.repeat_every,
        ] {
            *v = v.max(0.0);
        }
        if self.repeat_every > 0.0 {
            self.repeat_every = self.repeat_every.max(self.telegraph_secs + self.active_secs);
        }
        self
    }

    /// Origen en el mundo, con el jefe en `boss`.
    pub fn origin(&self, boss: (f32, f32)) -> (f32, f32) {
        match self.anchor {
            BeamAnchor::Boss => (boss.0 + self.ox, boss.1 + self.oy),
            BeamAnchor::Arena => (self.ox, self.oy),
        }
    }
}

/// Estado vivo de un haz.
#[repr(C)]
#[derive(Clone, Copy, Default, Debug, PartialEq)]
pub struct Beam {
    /// Segundos desde que empezo el aviso.
    pub t: f32,
    /// Grados, fijos desde el aviso.
    pub angle: f32,
    pub on: bool,
}

impl Beam {
    /// Empieza el aviso; `target` es el centro del jugador.
    pub fn start(spec: &BeamSpec, boss: (f32, f32), target: (f32, f32)) -> Self {
        let (ox, oy) = spec.origin(boss);
        let base = if spec.aim { angle_of(target.0 - ox, target.1 - oy) } else { 0.0 };
        Beam { t: 0.0, angle: base + spec.angle, on: true }
    }

    /// Avanza el reloj; se apaga solo al terminar.
    pub fn step(&mut self, spec: &BeamSpec, dt: f32) {
        if self.on {
            self.t += dt;
            self.on = self.t < spec.telegraph_secs + spec.active_secs;
        }
    }

    /// Donde esta y en que etapa, para dibujarlo y para el golpe (`None` = apagado).
    pub fn pose(&self, spec: &BeamSpec, boss: (f32, f32)) -> Option<BeamPose> {
        if !self.on {
            return None;
        }
        let (x, y) = spec.origin(boss);
        let active = self.t >= spec.telegraph_secs;
        Some(BeamPose { x, y, angle: self.angle, length: spec.length, width: spec.width, active })
    }
}

/// Un haz encendido en coordenadas del mundo.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BeamPose {
    /// Extremo de donde sale.
    pub x: f32,
    pub y: f32,
    pub angle: f32,
    pub length: f32,
    pub width: f32,
    /// Ya dana (false = es solo el aviso).
    pub active: bool,
}

impl BeamPose {
    /// Dana al jugador (centro `px`, `py`, semiejes `hw`, `hh`). El aviso nunca lo hace.
    pub fn hits_box(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let half = self.length * 0.5;
        let (dx, dy) = rotate(half, 0.0, self.angle);
        let rad = self.angle * (PI / 180.0);
        self.active && obb_box(self.x + dx, self.y + dy, half, self.width * 0.5, rad, px, py, hw, hh)
    }
}

#[cfg(test)]
mod tests;
