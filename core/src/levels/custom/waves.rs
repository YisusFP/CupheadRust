//! Formaciones de esbirros, los que disparan y el jefe que recorre una ruta: lo que hace falta para un nivel de avion.
//!
//! - `WaveSpec`: `count` esbirros de la misma ficha, uno cada `gap` segundos y separados (`dx`, `dy`), que siguen una
//!   ruta. Una ficha que solo sale en oleadas se deja sin fases, para que ademas no aparezca por su cuenta.
//! - `GunSpec`: los esbirros de una ficha descargan un disparador (normalmente `manual`) desde donde estan.
//! - `RideSpec`: el jefe recorre una ruta, hasta el siguiente `MoveSpec` o `RideSpec`.
use super::super::minion::Minion;
use super::super::platform::Ease;
use super::routes::RouteSpec;
use super::state::CustomState;
use super::{MAX_WAVES, MIN_REPEAT};

/// `route` de algo que no sigue ninguna.
pub const NO_ROUTE: u8 = u8::MAX;

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct WaveSpec {
    /// Primer esbirro, en segundos desde el inicio de la fase.
    pub at_time: f32,
    /// Cada cuantos segundos viene otra oleada (0 = una sola; nunca antes de que salga entera la anterior).
    pub repeat_every: f32,
    /// Segundos entre un esbirro y el siguiente (0 = todos juntos).
    pub gap: f32,
    /// Cuanto se corre cada esbirro respecto del anterior: con `gap` 0 dibuja una fila, una columna o una diagonal.
    pub dx: f32,
    pub dy: f32,
    /// Ficha (`LevelSpec::minions`).
    pub minion: u8,
    pub count: u8,
    /// Ruta (`LevelSpec::routes`) que siguen, o `NO_ROUTE`: el movimiento de su ficha.
    pub route: u8,
    /// Bit `i` encendido = activa en la fase `i`.
    pub phase_mask: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct GunSpec {
    /// Primer tiro, en segundos desde que aparece el esbirro.
    pub at_time: f32,
    /// Cada cuantos segundos repite (0 = un solo tiro).
    pub repeat_every: f32,
    /// Ficha de los que disparan.
    pub minion: u8,
    /// Disparador que descargan. Su `spawn_dx`, `spawn_dy` se miden desde el esbirro.
    pub trigger: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct RideSpec {
    pub at_time: f32,
    /// Cada cuantos segundos vuelve a empezarla (0 = una sola vez).
    pub repeat_every: f32,
    /// Segundos que tarda en pasar de donde esta a la ruta (0 = de golpe).
    pub enter_secs: f32,
    pub route: u8,
    pub phase_mask: u8,
}

const _: () = assert!(core::mem::size_of::<WaveSpec>() == 24);
const _: () = assert!(core::mem::size_of::<GunSpec>() == 12);
const _: () = assert!(core::mem::size_of::<RideSpec>() == 16);

fn repeat(v: f32) -> f32 {
    if v <= 0.0 { 0.0 } else { v.max(MIN_REPEAT) }
}

impl WaveSpec {
    pub const NONE: WaveSpec = WaveSpec {
        at_time: 0.0,
        repeat_every: 0.0,
        gap: 0.0,
        dx: 0.0,
        dy: 0.0,
        minion: 0,
        count: 1,
        route: NO_ROUTE,
        phase_mask: 0,
    };

    /// Lo que tarda en salir entera.
    pub fn span(&self) -> f32 {
        self.gap * (self.count.max(1) - 1) as f32
    }

    pub fn sanitized(mut self) -> Self {
        self.count = self.count.max(1);
        self.at_time = self.at_time.max(0.0);
        self.gap = self.gap.max(0.0);
        self.repeat_every = repeat(self.repeat_every);
        if self.repeat_every > 0.0 {
            self.repeat_every = self.repeat_every.max(self.span() + MIN_REPEAT);
        }
        self
    }
}

impl GunSpec {
    pub const NONE: GunSpec = GunSpec { at_time: 0.0, repeat_every: 0.0, minion: 0, trigger: 0 };

    pub fn sanitized(mut self) -> Self {
        self.at_time = self.at_time.max(0.0);
        self.repeat_every = repeat(self.repeat_every);
        self
    }

    /// Le toca disparar entre `t0` (sin incluirlo) y `t1`, los segundos de vida del esbirro en este cuadro.
    fn due(&self, t0: f32, t1: f32) -> bool {
        if t1 < self.at_time {
            return false;
        }
        let t0 = if t0 <= 0.0 { -1.0 } else { t0 }; // en su primer cuadro tambien cuenta el instante 0
        if t0 < self.at_time || self.repeat_every <= 0.0 {
            return t0 < self.at_time;
        }
        let shots = |t: f32| ((t - self.at_time) / self.repeat_every) as u32;
        shots(t1) > shots(t0)
    }
}

impl RideSpec {
    pub const NONE: RideSpec = RideSpec { at_time: 0.0, repeat_every: 0.0, enter_secs: 0.0, route: 0, phase_mask: 0 };

    pub fn sanitized(mut self) -> Self {
        self.at_time = self.at_time.max(0.0);
        self.enter_secs = self.enter_secs.max(0.0);
        self.repeat_every = repeat(self.repeat_every);
        self
    }
}

/// Lo que un esbirro de este nivel recuerda ademas de lo de `Minion`, en la misma casilla.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Flyer {
    /// Velocidad con la que se movio en el ultimo cuadro (px/s), para girar o voltear su dibujo.
    pub vx: f32,
    pub vy: f32,
    pub route: u8,
}

impl Flyer {
    pub const NONE: Flyer = Flyer { vx: 0.0, vy: 0.0, route: NO_ROUTE };
}

/// Una oleada que esta saliendo.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub(super) struct Outgoing {
    next: f32,
    sent: u8,
    /// Los que faltan (0 = ninguna en curso).
    left: u8,
}

/// El jefe sobre una ruta (`route` = `NO_ROUTE`: no va en ninguna).
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub(super) struct Riding {
    from: (f32, f32),
    t: f32,
    enter: f32,
    route: u8,
}

impl Riding {
    pub(super) const NONE: Riding = Riding { from: (0.0, 0.0), t: 0.0, enter: 0.0, route: NO_ROUTE };
}

impl CustomState {
    fn route(&self, i: u8) -> Option<&'static RouteSpec> {
        self.spec().active_routes().get(i as usize)
    }

    /// Guarda un esbirro nuevo con su ruta. False = no cupo.
    pub(super) fn launch(&mut self, mut m: Minion, route: u8) -> bool {
        if let Some(r) = self.route(route) {
            (m.x, m.y) = r.at(0.0, (m.x0, m.y0));
        }
        let Some(i) = self.minions.add(m) else { return false };
        self.flyers[i] = Flyer { route, ..Flyer::NONE };
        true
    }

    /// Un cuadro del esbirro `m` por su ruta. False = no lleva ninguna. Al terminarla se va sin explotar.
    pub(super) fn follow_route(&self, i: usize, m: &mut Minion, dt: f32) -> bool {
        let Some(r) = self.route(self.flyers[i].route) else { return false };
        m.tick(dt);
        (m.x, m.y) = r.at(m.t, (m.x0, m.y0));
        m.alive = !r.done(m.t);
        true
    }

    /// Empieza las oleadas que ya tocan y suelta a los que les toca salir.
    pub(super) fn send_waves(&mut self) {
        let spec = self.spec();
        for (i, w) in spec.active_waves().iter().enumerate() {
            if self.next_wave.take(i, self.phase_t, w.repeat_every) {
                self.waves[i] = Outgoing { next: self.phase_t, sent: 0, left: w.count };
            }
            let Some(s) = spec.active_minions().get(w.minion as usize) else { continue };
            while self.waves[i].left > 0 && self.phase_t >= self.waves[i].next {
                let o = &mut self.waves[i];
                let k = o.sent as f32;
                (o.next, o.sent, o.left) = (o.next + w.gap, o.sent + 1, o.left - 1);
                let mut m = Minion::spawn(s, w.minion, self.boss_pos());
                (m.x0, m.y0) = (m.x0 + w.dx * k, m.y0 + w.dy * k);
                (m.x, m.y) = (m.x0, m.y0);
                let room = s.max_alive == 0 || self.count_minions(w.minion) < s.max_alive as usize;
                if room {
                    self.launch(m, w.route);
                }
            }
        }
    }

    pub(super) fn stop_waves(&mut self) {
        self.waves = [Outgoing::default(); MAX_WAVES];
    }

    /// Los esbirros con arma disparan. `dt` es lo que avanzo su reloj en este cuadro.
    pub(super) fn fire_guns(&mut self, dt: f32, px: f32, py: f32) {
        let spec = self.spec();
        for i in 0..self.minions.used() {
            let Some((m, _)) = self.minion(i) else { continue };
            for g in spec.active_guns().iter().filter(|g| g.minion == m.tag) {
                if !g.due(m.t - dt, m.t) {
                    continue;
                }
                if let Some(t) = spec.active_triggers().get(g.trigger as usize) {
                    self.emit_from(g.trigger as usize, t, (m.x, m.y), px, py);
                }
            }
        }
    }

    /// Empieza las rutas del jefe que ya tocan.
    pub(super) fn fire_rides(&mut self) {
        for (i, r) in self.spec().active_rides().iter().enumerate() {
            if self.next_ride.take(i, self.phase_t, r.repeat_every) && self.route(r.route).is_some() {
                let from = self.boss_pos();
                self.freeze_boss(); // suelta el movimiento que llevaba
                self.riding = Riding { from, t: 0.0, enter: r.enter_secs, route: r.route };
            }
        }
    }

    /// Un cuadro del jefe por su ruta, si va en una.
    pub(super) fn ride(&mut self, dt: f32) {
        let Some(route) = self.route(self.riding.route) else { return };
        self.riding.t += dt;
        let r = self.riding;
        let (x, y) = route.at(r.t, r.from);
        let k = if r.t < r.enter { Ease::InOutSine.apply(r.t / r.enter) } else { 1.0 };
        self.body.move_to(r.from.0 + (x - r.from.0) * k, r.from.1 + (y - r.from.1) * k, 0.0, Ease::Linear);
    }
}
