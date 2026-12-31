//! Fase 4, `TrainLevelEngineBoss`: la locomotora va y viene; parrear su cola abre la puerta del corazon.
use super::cart::Cart;
use super::fx::{Effects, FxKind};
use super::props;
use super::*;

pub const HEART_R: f32 = 55.0;
pub const TAIL_R: f32 = 40.0;
pub const FIRE_R: f32 = 26.14;
pub const N_FIRES: usize = 24;
pub const N_DROPS: usize = 3;
pub const Y: f32 = 50.0;
const START_X: f32 = -1200.0;
const DROP_ROOT: (f32, f32) = (375.0, 180.0);
const DROP_HALF: (f32, f32) = (57.65, 20.26);
/// Vuelta de `run` y de `attack` (16 cuadros a 24 fps).
const CYCLE: f32 = 40.0;
const DROP_AT: f32 = 10.0;
/// `SpawnProjectile` en `anim_level_train_engine_boss_fire_spawn.anim` (0.0833 s = 5 cuadros).
const FIRE_WARM: f32 = 5.0;

/// Eventos de `anim_level_train_engine_boss_door.anim` (vuelta de 40 cuadros a 60 Hz sobre `engine.t`).
fn cross_grid(prev_f: f32, cur_f: f32, offset: f32, period: f32) -> bool {
    crate::math::floorf((cur_f - offset) / period) > crate::math::floorf((prev_f - offset) / period)
}

pub const CLOSED: u8 = 0;
pub const OPENING: u8 = 1;
pub const OPEN: u8 = 2;
pub const CLOSING: u8 = 3;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Drop {
    pub alive: bool,
    /// Ya gira y corre en horizontal (-1/1); 0 = aun sube y baja.
    pub dir: i8,
    pub x: f32,
    pub y: f32,
    vy: f32,
    pub t: f32,
}

impl Slot for Drop {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Drop {
    /// (semiancho, semialto); en vuelo vertical es un circulo de ese radio.
    pub fn half(&self) -> (f32, f32) {
        if self.dir != 0 {
            return DROP_HALF;
        }
        let r = 50.03 * (0.5 + 0.5 * (self.t / 0.4).min(1.0));
        (r, r)
    }

    pub fn touches_box(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let (w, h) = self.half();
        if self.dir != 0 {
            box_box(self.x, self.y, w, h, px, py, hw, hh)
        } else {
            circle_box(self.x, self.y, w, px, py, hw, hh)
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Engine {
    pub hp: f32,
    pub on: bool,
    pub x: f32,
    /// Segundos desde `StartBoss`.
    pub t: f32,
    leg: u8,
    leg_t: f32,
    from: f32,
    /// Ataque: segundos para el siguiente y, ya lanzado, cuanto lleva (< 0 = no).
    attack_wait: f32,
    pub attack_t: f32,
    pub door: u8,
    /// `desiredDoorState`: 1 = quiere abrir, 0 = quiere cerrar.
    door_want: u8,
    /// Segundos en el estado actual de la puerta.
    pub door_t: f32,
    open_for: f32,
    pub tail_on: bool,
    tail_t: f32,
    fire_t: f32,
    pub fires: Pool<Proj, N_FIRES>,
    pub drops: Pool<Drop, N_DROPS>,
}

impl Engine {
    pub fn new(hp: f32) -> Self {
        Engine {
            hp,
            on: false,
            x: START_X,
            t: 0.0,
            leg: 0,
            leg_t: 0.0,
            from: START_X,
            attack_wait: 0.0,
            attack_t: -1.0,
            door: CLOSED,
            door_want: 0,
            door_t: 0.0,
            open_for: 0.0,
            tail_on: false,
            tail_t: 0.0,
            fire_t: 0.0,
            fires: Pool::default(),
            drops: Pool::default(),
        }
    }

    pub fn start(&mut self) {
        self.on = true;
        self.attack_wait = -1.0;
    }

    pub fn kill(&mut self) {
        self.hp = 0.0;
        (self.tail_on, self.door, self.door_want, self.attack_t) = (false, CLOSED, 0, -1.0);
        (self.leg, self.leg_t, self.from) = (3, 0.0, self.x);
    }

    /// Segundos del ataque en curso; negativo = los que faltan (cayo o aun no cuenta: muchos).
    pub fn attack_clock(&self) -> f32 {
        match self.attack_t {
            t if t >= 0.0 => t,
            _ if self.attack_wait <= 0.0 || self.hp <= 0.0 => -9.0,
            _ => -self.attack_wait / 60.0,
        }
    }

    /// Centro del corazon.
    pub fn heart(&self) -> (f32, f32) {
        let (x, y) = pose::heart(self.t);
        (self.x + x, Y + y)
    }

    pub fn tail(&self) -> (f32, f32) {
        let (x, y) = pose::tail(self.t);
        (self.x + x, Y + y)
    }

    pub fn damageable(&self) -> bool {
        self.on && self.hp > 0.0 && (self.door == OPEN || self.door == CLOSING)
    }

    pub fn parry_tail(&mut self, p: &props::Engine) {
        if !self.tail_on {
            return;
        }
        self.tail_on = false;
        self.door_want = 1;
        let frac = (self.hp / p.hp).clamp(0.0, 1.0);
        self.open_for = (p.door_time.0 + (p.door_time.1 - p.door_time.0) * frac) * 60.0;
    }

    fn drive(&mut self, p: &props::Engine, dt: f32) {
        self.leg_t += dt;
        if self.hp <= 0.0 {
            // `die_cr`: a -300 y despues se mece entre -300 y 100
            let first = if self.leg == 3 { 2.5 * (-300.0 - self.from).abs() / 400.0 } else { 2.5 };
            let to = if self.leg == 4 { 100.0 } else { -300.0 };
            self.x = self.from + (to - self.from) * ease_in_out(self.leg_t / first.max(dt));
            if self.leg_t >= first {
                (self.leg, self.leg_t, self.from) = (if self.leg == 4 { 5 } else { 4 }, 0.0, to);
            }
            return;
        }
        let (to, secs) = match self.leg {
            0 => (p.min_x, 3.0),
            1 => (p.max_x, p.forward),
            _ => (p.min_x, p.back),
        };
        let k = (self.leg_t / secs).min(1.0);
        let k = if self.leg == 0 { ease_out_sine(k) } else { ease_in_out(k) };
        self.x = self.from + (to - self.from) * k;
        if reached(self.leg_t, secs * 60.0) {
            (self.leg, self.leg_t, self.from, self.x) = (if self.leg == 1 { 2 } else { 1 }, 0.0, to, to);
        }
    }

    fn attack(&mut self, p: &props::Engine, dt: f32) {
        if self.attack_t >= 0.0 {
            let before = self.attack_t;
            self.attack_t += dt;
            if !reached(before, DROP_AT) && reached(self.attack_t, DROP_AT) {
                let (x, y) = (self.x + DROP_ROOT.0, Y + DROP_ROOT.1);
                self.drops.add(Drop { alive: true, dir: 0, x, y, vy: p.drop_up, t: 0.0 });
            }
            if reached(self.attack_t, CYCLE) {
                (self.attack_t, self.attack_wait) = (-1.0, -1.0);
            }
            return;
        }
        if self.attack_wait < 0.0 {
            // `projectileDelay` y despues el final de la vuelta de `run` en curso
            self.attack_wait = crate::math::ceilf(p.drop_delay * 60.0 / CYCLE) * CYCLE;
        }
        self.attack_wait -= dt * 60.0;
        if self.attack_wait <= 0.01 {
            self.attack_t = 0.0;
        }
    }

    pub fn step(&mut self, p: &props::Engine, rng: &mut u32, fx: &mut Effects, dt: f32) {
        if !self.on {
            return;
        }
        let prev_f = self.t * 60.0;
        self.t += dt;
        let cur_f = self.t * 60.0;
        self.drive(p, dt);
        if self.hp <= 0.0 {
            return;
        }
        self.attack(p, dt);
        self.door_t += dt;
        // Eventos de `anim_level_train_engine_boss_door.anim` (24 fps: abrir 1/5/9/13, fin abrir 0/4/8/12, cerrar 15, fin 1)
        let open_started = cross_grid(prev_f, cur_f, 2.5, 10.0);
        let open_done = cross_grid(prev_f, cur_f, 0.0, 10.0);
        let close_started = cross_grid(prev_f, cur_f, 37.5, 40.0);
        let close_done = cross_grid(prev_f, cur_f, 2.5, 40.0);
        match self.door {
            OPENING if open_done => {
                (self.door, self.door_t, self.fire_t) = (OPEN, 0.0, FIRE_WARM);
            }
            OPEN => {
                self.fire_t -= dt * 60.0;
                if self.fire_t <= 0.0 {
                    self.fire_t += p.fire_delay * 60.0;
                    let (x, y) = self.heart();
                    fx.add(FxKind::FireSpawn, x, y);
                    let vx = rand_range(rng, p.fire_vx.0, p.fire_vx.1);
                    let vy = rand_range(rng, p.fire_vy.0, p.fire_vy.1);
                    self.fires.add(Proj { kind: 1, x, y, vx, vy, r: FIRE_R, ttl: 10.0, ..Proj::default() });
                }
                if reached(self.door_t, self.open_for) {
                    self.door_want = 0;
                }
                if self.door_want == 0 && close_started {
                    (self.door, self.door_t) = (CLOSING, 0.0);
                }
            }
            CLOSING if close_done => (self.door, self.door_t, self.tail_t) = (CLOSED, 0.0, 0.0),
            CLOSED if self.door_want == 1 && open_started => (self.door, self.door_t) = (OPENING, 0.0),
            CLOSED if self.door_want == 0 && !self.tail_on => {
                self.tail_t += dt;
                if reached(self.tail_t, p.tail_delay * 60.0) {
                    self.tail_on = true;
                }
            }
            _ => {}
        }
    }

    /// Fuego y proyectiles que ya salieron. `target` es el centro del jugador.
    pub fn step_shots(&mut self, p: &props::Engine, target: (f32, f32), cart: &Cart, fx: &mut Effects, dt: f32) {
        for f in self.fires.active_mut().iter_mut().filter(|f| f.kind != 0) {
            f.t += dt;
            f.x += f.vx * dt;
            f.y += f.vy * dt;
            f.vy -= p.fire_gravity * dt;
            if f.y < -300.0 || cart.touches(f.x, f.y, f.r) {
                f.kind = 0;
                fx.add(FxKind::FireDie, f.x, f.y);
            }
        }
        for d in self.drops.active_mut().iter_mut().filter(|d| d.alive) {
            d.t += dt;
            if d.dir == 0 {
                if d.y > target.1 {
                    d.y += d.vy * dt;
                    d.vy -= p.drop_gravity * dt;
                } else {
                    d.dir = if target.0 > d.x { 1 } else { -1 };
                    let flags = if d.dir < 0 { super::fx::FX_FLIP_X } else { 0 };
                    fx.add_flags(FxKind::BombDust, d.x, d.y, flags);
                }
            } else {
                d.x += d.dir as f32 * p.drop_speed * dt;
            }
            d.alive = d.x.abs() < 1000.0;
        }
        self.fires.trim();
        self.drops.trim();
    }
}
