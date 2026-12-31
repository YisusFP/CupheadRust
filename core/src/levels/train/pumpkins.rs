//! `TrainLevelPumpkin`: cruza arriba cargando un bloque rosa y lo suelta sobre una valvula.
use super::cart::{self, Cart};
use super::fx::{Effects, FxKind};
use super::props;
use super::*;

pub const N_PUMPKINS: usize = 4;
pub const N_BRICKS: usize = 4;
pub const R: f32 = 48.64;
pub const BRICK_HALF: (f32, f32) = (41.0, 16.5);
const SPAWN_X: f32 = 840.0;
const Y: f32 = 280.0;
/// Centro del circulo sobre el `transform`.
const CENTER_DY: f32 = 7.09;
/// Bloque colgado respecto del `transform` de la calabaza (collider (-3, -57), espejado).
const HOLD: (f32, f32) = (3.0, -57.0);
const FALL_TO: f32 = -340.0;
const BRICK_DEATH: f32 = -325.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Pumpkin {
    pub alive: bool,
    pub holding: bool,
    /// Muerta: solo queda su animacion.
    pub dying: bool,
    rising: bool,
    pub hp: f32,
    pub x: f32,
    pub y: f32,
    pub dir: f32,
    /// Valvula sobre la que suelta.
    side: u8,
    pub t: f32,
    pub flash: f32,
    rise: f32,
}

impl Slot for Pumpkin {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Pumpkin {
    pub fn circle(&self) -> (f32, f32, f32) {
        (self.x, self.y + CENTER_DY, R)
    }

    /// Centro del bloque que carga, que se mece 20 px cada 0.4 s.
    pub fn held(&self) -> (f32, f32) {
        let p = fmod(self.t, 0.8) / 0.4;
        let k = if p < 1.0 { ease_in_out(p) } else { 1.0 - ease_in_out(p - 1.0) };
        (self.x + HOLD.0 * self.dir, self.y + HOLD.1 - 20.0 * k)
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Brick {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    from: f32,
    t: f32,
}

impl Slot for Brick {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Pumpkins {
    pub list: Pool<Pumpkin, N_PUMPKINS>,
    pub bricks: Pool<Brick, N_BRICKS>,
    wait: f32,
    dir: f32,
}

impl Pumpkins {
    pub fn new(rng: &mut u32) -> Self {
        let dir = if rand_int(rng, 0, 2) == 0 { -1.0 } else { 1.0 };
        Pumpkins { list: Pool::default(), bricks: Pool::default(), wait: -1.0, dir }
    }

    /// El bloque colgado de la calabaza `i` pasa a caer (o desaparece, si `fall` es falso).
    pub fn release(&mut self, i: usize, fall: bool) {
        let p = &mut self.list[i];
        if !p.holding {
            return;
        }
        let (x, y) = p.held();
        p.holding = false;
        if fall {
            p.rising = true;
            p.rise = 1.0;
            self.bricks.add(Brick { alive: true, x, y, from: y, t: 0.0 });
        }
    }

    pub fn kill(&mut self, i: usize) {
        self.release(i, true);
        let p = &mut self.list[i];
        (p.dying, p.t) = (true, 0.0);
    }

    fn spawn(&mut self, p: &props::Pumpkins, specter_stage: bool) {
        let dir = self.dir;
        self.dir = -dir;
        // con el fantasma vivo apuntan siempre a la valvula derecha; despues, segun hacia donde salga la que sigue
        let side = if specter_stage || self.dir < 0.0 { cart::RIGHT } else { cart::LEFT };
        self.list.add(Pumpkin {
            alive: true,
            holding: true,
            hp: p.hp,
            x: -SPAWN_X * dir,
            y: Y,
            dir,
            side,
            ..Pumpkin::default()
        });
    }

    pub fn step(
        &mut self,
        p: &props::Pumpkins,
        on: bool,
        specter_stage: bool,
        cart: &mut Cart,
        fx: &mut Effects,
        dt: f32,
    ) {
        if self.wait < 0.0 {
            self.wait = p.delay;
        }
        self.wait -= dt;
        if self.wait <= 0.0 {
            // 235541: una cada 312 cuadros con `delay` = 5 s
            self.wait += p.delay + 0.2;
            if on {
                self.spawn(p, specter_stage);
            }
        }
        for i in 0..self.list.used() {
            let b = &mut self.list[i];
            if !b.alive {
                continue;
            }
            b.t += dt;
            b.flash -= dt;
            if b.dying {
                // `Die()` detiene `x_cr` y llama a `Drop()`, que arranca `y_cr` mientras corre el clip.
                b.y += b.rise * dt;
                b.rise *= 1.1;
                b.alive = !reached(b.t, 25.0);
                continue;
            }
            b.x += p.speed * b.dir * dt;
            if b.rising {
                b.y += b.rise * dt;
                b.rise *= 1.1;
            }
            b.alive = b.y <= 720.0 && b.x * b.dir <= SPAWN_X + 60.0;
            let target = cart.valve(b.side).0;
            if b.holding && (b.x - target) * b.dir > 0.0 {
                self.release(i, true);
            }
        }
        for b in self.bricks.active_mut().iter_mut().filter(|b| b.alive) {
            b.t += dt;
            b.y = b.from + (FALL_TO - b.from) * ease_in_sine(b.t / p.fall);
            let (hw, hh) = BRICK_HALF;
            let valve = [cart::LEFT, cart::RIGHT].into_iter().find(|&s| {
                let (vx, vy) = cart.valve(s);
                !cart.moving && circle_box(vx, vy, cart::VALVE_R, b.x, b.y, hw, hh)
            });
            if let Some(side) = valve {
                cart.activate(side);
                b.alive = false;
            } else if b.y < BRICK_DEATH || box_box(b.x, b.y, hw, hh, cart.x, cart.y - 40.0, cart::HALF_W, 25.0) {
                b.alive = false;
            }
            if !b.alive {
                fx.add(FxKind::BrickDie, b.x, b.y);
            }
        }
        self.list.trim();
        self.bricks.trim();
    }
}
