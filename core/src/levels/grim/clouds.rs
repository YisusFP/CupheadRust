//! Nubes: plataformas de un solo sentido que pasan sin parar sobre el foso (`DragonLevelPlatformManager`).
//!
//! Candidato a subir a LevelKit: flujo de plataformas generado desde listas de texto, y subirse/bajarse de ellas
//! con `Rider` + `Pit`. Las alturas de Unity (`360 - posicion`) caen en tres franjas: alta, media y baja.
use super::super::pit;
use super::super::rider::leave_ground;
use super::props::Clouds;
use super::*;

/// `maxPlatforms`.
pub const N_CLOUDS: usize = 20;
/// Collider de `Dragon_Cloud_Platform`: 200x40 con desplazamiento (-7, -10).
pub const CLOUD_HALF_W: f32 = 100.0;
const CLOUD_DX: f32 = -7.0;
const CLOUD_TOP: f32 = 10.0;
/// Medio ancho del sprite: nacen y mueren a esta distancia del borde (Steam: x de -787.7 a 780.6).
const SPRITE_HALF_W: f32 = 144.5;
/// `Pit` de `scene_level_dragon.unity`.
pub const PIT_Y: f32 = -415.0;
/// Segundos de `speed_cr`: las nubes arrancan de 0 a su velocidad.
const RAMP_SECS: f32 = 3.0;
/// Las 8 nubes ya puestas en la escena.
const START: [(f32, f32); 8] = [
    (-488.0, -161.0),
    (-180.0, -250.0),
    (-222.0, 21.0),
    (-472.0, 198.0),
    (48.0, 158.0),
    (169.0, -195.0),
    (358.0, -10.0),
    (560.0, 242.0),
];

/// Una nube: su `transform` y cuanto se movio el ultimo cuadro.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Cloud {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub dx: f32,
}

impl Slot for Cloud {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Cloud {
    /// Tapa y centro del collider.
    pub fn top(&self) -> f32 {
        self.y + CLOUD_TOP
    }

    pub fn center_x(&self) -> f32 {
        self.x + CLOUD_DX
    }

    /// La superficie que entiende `Rider`, con el movimiento del ultimo cuadro.
    fn surface(&self) -> MovingPlatform {
        let mut p = MovingPlatform::new(self.center_x() - self.dx, self.top(), CLOUD_HALF_W);
        if self.dx != 0.0 {
            p.move_to(self.center_x(), self.top(), 1.0, Ease::Linear);
            p.step(1.0);
        }
        p
    }
}

/// `spawn_platforms`: elige una lista, la recorre y la quita hasta que solo queda una.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Stream {
    pub pool: Pool<Cloud, N_CLOUDS>,
    /// Listas que quedan (bit por lista).
    left: u8,
    line: u8,
    at: u8,
    wait: f32,
    /// `run_delay_cr`: no nacen nubes mientras sea positivo.
    hold: f32,
    age: f32,
}

fn nth_line(left: u8, n: i32) -> u8 {
    (0..7u8).filter(|i| left & (1 << i) != 0).nth(n.max(0) as usize).unwrap_or(0)
}

impl Stream {
    pub fn new(c: &Clouds, rng: &mut u32) -> Self {
        let line = rand_int(rng, 0, 7) as u8;
        let at = rand_int(rng, 0, c.lines[line as usize].split(',').count() as i32) as u8;
        let mut pool = Pool::default();
        for (x, y) in START {
            pool.add(Cloud { alive: true, x, y, dx: 0.0 });
        }
        Stream { pool, left: 0x7F, line, at, wait: 0.0, hold: c.speed / 200.0, age: 0.0 }
    }

    /// Cambio de estado del jefe: `UpdateProperties` vuelve a pausar el nacimiento.
    pub fn repause(&mut self, c: &Clouds) {
        self.hold = c.speed / 200.0;
    }

    pub fn step(&mut self, c: &Clouds, rng: &mut u32, dt: f32) {
        self.age += dt;
        let sign = if c.moving_right { 1.0 } else { -1.0 };
        let dx = sign * c.speed * (self.age / RAMP_SECS).min(1.0) * dt;
        let edge = 640.0 + SPRITE_HALF_W;
        for cl in self.pool.active_mut().iter_mut().filter(|cl| cl.alive) {
            cl.x += dx;
            cl.dx = dx;
            if cl.x * sign >= edge {
                cl.alive = false;
            }
        }
        if self.hold > 0.0 {
            self.hold -= dt;
            return;
        }
        self.wait -= dt;
        if self.wait > 0.0 {
            return;
        }
        let line = c.lines[self.line as usize];
        let token = line.split(',').nth(self.at as usize).unwrap_or("");
        if let Some(d) = token.strip_prefix('D') {
            self.wait += script::num(d);
        } else {
            let y = 360.0 - script::num(token);
            self.pool.add(Cloud { alive: true, x: -sign * edge, y, dx: 0.0 });
            self.wait += c.delay;
        }
        if (self.at as usize) + 1 < line.split(',').count() {
            self.at += 1;
        } else {
            self.at = 0;
            self.left &= !(1 << self.line);
            if self.left == 0 {
                self.left = 0x7F;
            }
            self.line = nth_line(self.left, rand_int(rng, 0, self.left.count_ones() as i32));
        }
    }

    fn surface(&self, i: usize) -> Option<MovingPlatform> {
        let cl = &self.pool.all()[i];
        cl.alive.then(|| cl.surface())
    }
}

impl GrimState {
    pub(super) fn before_player(&mut self, state: &mut GameState) {
        let floor = pit::no_floor(PIT_Y);
        // el motor llama a este enganche varias veces por cuadro; el foso se revisa solo la primera
        if core::mem::take(&mut self.pit_check) {
            if state.grounded && self.rider.riding(N_CLOUDS).is_none() {
                leave_ground(state, floor);
            }
            if pit::before_player(state, PIT_Y) {
                self.rider.ignore = -1;
            }
        }
        let mut rider = self.rider;
        let x = state.x;
        rider.before_player(state, N_CLOUDS, floor, |i| self.clouds.surface(i).filter(|p| p.in_reach(x)));
        if state.grounded && rider.ride >= 0 {
            state.x = state.x.clamp(X_BOUNDS.0, X_BOUNDS.1);
        }
        self.rider = rider;
    }

    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let mut rider = self.rider;
        let x = state.x;
        rider.after_player(state, N_CLOUDS, floor_y(), |i| self.clouds.surface(i).filter(|p| p.in_reach(x)));
        self.rider = rider;
    }
}

/// `ground_y` cuando no hay nube debajo.
pub fn floor_y() -> f32 {
    pit::no_floor(PIT_Y)
}

/// El jugador esta parado sobre una nube.
#[allow(dead_code)] // lo llamara `player/update.rs`
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, N_CLOUDS, |i| g.clouds.surface(i))
}

/// Abajo + salto: atraviesa la nube hacia abajo.
#[allow(dead_code)]
pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, N_CLOUDS, floor_y());
    game(state).rider = rider;
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    g.before_player(state);
    *game(state) = g;
}
