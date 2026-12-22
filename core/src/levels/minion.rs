//! Esbirros: enemigos secundarios con vida propia que patrullan, persiguen al jugador o caen al suelo.
//!
//! `MinionSpec` es la ficha (solo lectura) y `Minion` el que esta vivo (`Copy`, `Slot` de un `Pool`), que recuerda en
//! `tag` de que ficha salio. El nivel lo mueve, le resta vida con `damage` y decide que pasa al morir.
//!
//! Hay tres maneras de moverlo, y las tres llevan su reloj y su destello:
//! - `step`: el movimiento de su ficha (`MinionMove`);
//! - `follow`: una trayectoria (`Path`), para uno que salta, rueda o vuela por un camino conocido;
//! - `fly`: el vuelo de un `Proj`, para un proyectil que se puede destruir (los perros globo de Beppi).
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::boss::HIT_FLASH_TIME;
use super::hitbox::{HitRole, PlacedBox, Shape, ShapeKind};
use super::path::Path;
use super::platform::Ease;
use super::pool::Slot;
use super::proj::{Motion, Proj, unit_to};
use crate::math::floorf;

/// Como se mueve un esbirro.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum MinionMove {
    /// Va y viene entre donde aparecio y ese punto mas (`dx`, `dy`), `secs` segundos por trayecto y frenando en los
    /// extremos (`secs` 0 = quieto).
    Patrol { dx: f32, dy: f32, secs: f32 },
    /// Persigue al jugador a `speed` px/s; si no vuela (`fly`), solo a lo ancho.
    Chase { speed: f32, fly: bool },
    /// Cae a `gravity` px/s^2 mientras avanza a `vx` px/s y, al llegar al suelo, sigue caminando.
    Fall { gravity: f32, vx: f32 },
}

/// Ficha de un esbirro en la linea de tiempo de una fase.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct MinionSpec {
    /// Primera aparicion, en segundos desde el inicio de la fase.
    pub at_time: f32,
    /// Cada cuantos segundos aparece otro (0 = uno solo).
    pub repeat_every: f32,
    /// Donde aparece su centro (en la arena, o desde el jefe con `from_boss`).
    pub x: f32,
    pub y: f32,
    /// Semiejes; un circulo usa `half_w` como radio e ignora `half_h`.
    pub half_w: f32,
    pub half_h: f32,
    pub hp: f32,
    /// Segundos antes de irse sin explotar (0 = se queda).
    pub ttl: f32,
    pub motion: MinionMove,
    /// Sonido al destruirlo (bits `SFX_*`, 0 = ninguno).
    pub death_sfx: u32,
    /// Bit `i` encendido = existe en la fase `i`.
    pub phase_mask: u8,
    /// Cuantos de esta ficha puede haber vivos a la vez (0 = sin limite). Una aparicion que no cabe se pierde.
    pub max_alive: u8,
    pub from_boss: bool,
    /// Lastima al jugador al tocarlo.
    pub contact: bool,
    /// Un parry lo destruye.
    pub parryable: bool,
    /// La vida que pierde por las balas tambien se le resta al jefe.
    pub shares_boss_hp: bool,
    /// Caja o circulo. El formato `.chlvl` todavia solo guarda cajas.
    pub shape: ShapeKind,
}

// Formato estable: forma parte del archivo de un `LevelSpec`.
const _: () = assert!(core::mem::size_of::<MinionMove>() == 16);
const _: () = assert!(core::mem::size_of::<MinionSpec>() == 60);

impl MinionSpec {
    /// Ficha vacia (no se usa si `n_minions` no la cuenta).
    pub const NONE: MinionSpec = MinionSpec {
        at_time: 0.0,
        repeat_every: 0.0,
        x: 0.0,
        y: 0.0,
        half_w: 0.0,
        half_h: 0.0,
        hp: 1.0,
        ttl: 0.0,
        motion: MinionMove::Patrol { dx: 0.0, dy: 0.0, secs: 0.0 },
        death_sfx: 0,
        phase_mask: 0,
        max_alive: 0,
        from_boss: false,
        contact: true,
        parryable: false,
        shares_boss_hp: false,
        shape: ShapeKind::Box,
    };

    /// Ficha de un esbirro redondo de radio `r`.
    pub const fn circle(r: f32) -> Self {
        MinionSpec { half_w: r, half_h: r, shape: ShapeKind::Circle, ..MinionSpec::NONE }
    }

    /// Su forma, para las cajas de golpe y la vista.
    pub fn form(&self) -> Shape {
        match self.shape {
            ShapeKind::Box => Shape::Box { hw: self.half_w, hh: self.half_h },
            ShapeKind::Circle => Shape::Circle { r: self.half_w },
        }
    }

    /// De su centro a sus pies.
    fn foot(&self) -> f32 {
        if self.shape == ShapeKind::Circle { self.half_w } else { self.half_h }
    }

    /// Deja valores seguros.
    pub fn sanitized(mut self) -> Self {
        for v in [&mut self.at_time, &mut self.repeat_every, &mut self.half_w, &mut self.half_h, &mut self.ttl] {
            *v = v.max(0.0);
        }
        self.hp = self.hp.max(1.0);
        self
    }
}

/// Un esbirro vivo.
#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct Minion {
    pub alive: bool,
    /// Ficha de la que salio.
    pub tag: u8,
    pub x: f32,
    pub y: f32,
    /// Donde aparecio.
    pub x0: f32,
    pub y0: f32,
    pub vy: f32,
    pub hp: f32,
    /// Segundos desde que aparecio.
    pub t: f32,
    /// Destello de golpe que le queda (para la vista).
    pub flash: f32,
}

const _: () = assert!(core::mem::size_of::<Minion>() == 36);

impl Slot for Minion {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Minion {
    pub fn spawn(spec: &MinionSpec, tag: u8, boss: (f32, f32)) -> Self {
        let (bx, by) = if spec.from_boss { boss } else { (0.0, 0.0) };
        let (x, y) = (bx + spec.x, by + spec.y);
        Minion { alive: true, tag, x, y, x0: x, y0: y, vy: 0.0, hp: spec.hp, t: 0.0, flash: 0.0 }
    }

    /// Solo su reloj y su destello: un cuadro sin moverse.
    pub fn tick(&mut self, dt: f32) {
        self.t += dt;
        self.flash = (self.flash - dt).max(0.0);
    }

    /// Un cuadro por la trayectoria `path`, que empezo cuando aparecio. True = ya llego a su final.
    pub fn follow(&mut self, path: &impl Path, dt: f32) -> bool {
        self.tick(dt);
        (self.x, self.y) = path.at(self.t);
        path.done(self.t)
    }

    /// Un cuadro volando como el proyectil `body`: el pone el movimiento y el esbirro, la vida. `target` y `floor` son los
    /// de `Proj::step`.
    pub fn fly(&mut self, body: &mut Proj, motion: &Motion, target: (f32, f32), floor: f32, dt: f32) {
        self.tick(dt);
        body.step(motion, target, floor, dt);
        (self.x, self.y) = (body.x, body.y);
    }

    /// Un cuadro del movimiento de su ficha. `target` es el centro del jugador y `floor` la altura del suelo.
    pub fn step(&mut self, spec: &MinionSpec, target: (f32, f32), floor: f32, dt: f32) {
        self.tick(dt);
        match spec.motion {
            MinionMove::Patrol { dx, dy, secs } => {
                if secs > 0.0 {
                    // 0..1 de ida y 1..2 de vuelta
                    let u = self.t / secs;
                    let u = u - 2.0 * floorf(u * 0.5);
                    let k = Ease::InOutSine.apply(if u <= 1.0 { u } else { 2.0 - u });
                    (self.x, self.y) = (self.x0 + dx * k, self.y0 + dy * k);
                }
            }
            MinionMove::Chase { speed, fly } => {
                let (tx, ty) = (target.0, if fly { target.1 } else { self.y });
                let (dx, dy) = (tx - self.x, ty - self.y);
                let step = speed * dt;
                if dx * dx + dy * dy <= step * step {
                    (self.x, self.y) = (tx, ty); // ya lo alcanzo: no tiembla alrededor
                } else {
                    let (ux, uy) = unit_to(self.x, self.y, tx, ty);
                    self.x += ux * step;
                    self.y += uy * step;
                }
            }
            MinionMove::Fall { gravity, vx } => {
                self.x += vx * dt;
                self.y += self.vy * dt - 0.5 * gravity * dt * dt;
                self.vy -= gravity * dt;
                let rest = floor + spec.foot();
                if self.y <= rest {
                    (self.y, self.vy) = (rest, 0.0);
                }
            }
        }
    }

    /// Se le acabo el tiempo.
    pub fn expired(&self, spec: &MinionSpec) -> bool {
        spec.ttl > 0.0 && self.t >= spec.ttl
    }

    /// Le resta vida. Devuelve cuanta perdio de verdad (nunca mas de la que tenia); muere al llegar `hp` a cero.
    pub fn damage(&mut self, dmg: f32) -> f32 {
        let took = dmg.max(0.0).min(self.hp);
        self.hp -= took;
        if took > 0.0 {
            self.flash = HIT_FLASH_TIME;
        }
        took
    }

    /// Su caja de golpe en el mundo: recibe balas y, segun su ficha, lastima.
    pub fn body(&self, spec: &MinionSpec) -> PlacedBox {
        let role = if spec.contact { HitRole::Both } else { HitRole::Hurt };
        PlacedBox { x: self.x, y: self.y, shape: spec.form(), role }
    }

    pub fn touches_circle(&self, spec: &MinionSpec, cx: f32, cy: f32, r: f32) -> bool {
        self.alive && self.body(spec).touches_circle(cx, cy, r)
    }

    /// Contra una caja de centro (`px`, `py`) y semiejes (`hw`, `hh`).
    pub fn touches_box(&self, spec: &MinionSpec, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        self.alive && self.body(spec).touches_box(px, py, hw, hh)
    }
}

#[cfg(test)]
mod tests;
