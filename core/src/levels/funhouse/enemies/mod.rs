//! Enemigos de Funhouse Frazzle. Cada modulo cita su script C#; tiempos de animacion de los clips de Unity y
//! valores de `Resources/EnemyDatabase/data_enemies` y de la escena. Coordenadas en mundo.

pub mod cannon;
pub mod ducks;
pub mod flash;
pub mod fx;
pub mod hits;
pub mod jack;
pub mod jackbox;
pub mod rocket;
pub mod tuba;
pub mod wall;

use crate::types::*;

/// Bits de `Enemies::sfx` (uno por sonido de Funhouse Frazzle).
pub const SFX_CAR_HONK: u32 = 1;
pub const SFX_DUCK_DEATH: u32 = 1 << 1;
pub const SFX_BIG_DUCK_DEATH: u32 = 1 << 2;
pub const SFX_CANNON_SHOOT: u32 = 1 << 3;
pub const SFX_TUBA_ATTACK: u32 = 1 << 4;
pub const SFX_TUBA_DEATH: u32 = 1 << 5;
pub const SFX_ROCKET_EXPLODE: u32 = 1 << 6;
pub const SFX_JACK_DEATH: u32 = 1 << 7;
pub const SFX_JACKBOX_HEAD: u32 = 1 << 8;
pub const SFX_JACKBOX_SHOOT: u32 = 1 << 9;
pub const SFX_WALL_HORN: u32 = 1 << 10;
pub const SFX_WALL_OPEN: u32 = 1 << 11;
pub const SFX_WALL_CLOSE: u32 = 1 << 12;
pub const SFX_WALL_DEATH: u32 = 1 << 13;
pub const SFX_TONGUE: u32 = 1 << 14;

/// Tipo del blanco que toco la ultima bala.
pub const T_NONE: u8 = 0;
pub const T_DUCK: u8 = 1;
pub const T_ROCKET: u8 = 2;
pub const T_JACK: u8 = 3;
pub const T_JACKBOX: u8 = 4;
pub const T_TUBA: u8 = 5;
pub const T_WALL: u8 = 6;
/// Recibe la bala pero no tiene vida (StarCannon).
pub const T_CANNON: u8 = 7;

#[derive(Clone, Copy)]
pub struct Enemies {
    pub rng: u32,
    /// Solo para lo que se ve (poses al azar): no cambia la pelea.
    pub fx_rng: u32,
    pub sfx: u32,
    pub last_kind: u8,
    pub last_idx: u8,
    pub ducks: ducks::DuckCars,
    pub rockets: rocket::Rockets,
    pub jacks: jack::Jacks,
    pub boxes: jackbox::Boxes,
    pub cannons: cannon::Cannons,
    pub tubas: tuba::Tubas,
    pub walls: wall::Walls,
    pub fx: fx::Effects,
    pub flash: flash::Flashes,
}

/// Rectangulo visible de la camara (CupheadLevelCamera.Bounds).
#[derive(Clone, Copy)]
pub struct View {
    pub x: f32,
    pub y: f32,
    pub xmin: f32,
    pub xmax: f32,
}

impl View {
    pub fn contains(&self, x: f32, y: f32, px: f32, py: f32) -> bool {
        x >= self.xmin - px && x < self.xmax + px && (y - self.y).abs() <= super::camera::ORTHO + py
    }
}

pub fn view_of(state: &GameState) -> View {
    let (x, y) = super::game::camera_pos(state);
    View { x, y, xmin: x - super::camera::HALF_W, xmax: x + super::camera::HALF_W }
}

/// xorshift32 propio del nivel (UnityEngine.Random no se reproduce).
pub fn next(rng: &mut u32) -> u32 {
    let mut v = *rng;
    v ^= v << 13;
    v ^= v >> 17;
    v ^= v << 5;
    *rng = v;
    v
}
pub fn range(rng: &mut u32, a: f32, b: f32) -> f32 {
    a + (b - a) * ((next(rng) >> 8) as f32 / 16_777_216.0)
}
pub fn coin(rng: &mut u32) -> bool {
    next(rng) & 0x100 != 0
}

pub fn circle_box(c: (f32, f32, f32), b: (f32, f32, f32, f32)) -> bool {
    let (nx, ny) = (c.0.clamp(b.0 - b.2, b.0 + b.2), c.1.clamp(b.1 - b.3, b.1 + b.3));
    (c.0 - nx) * (c.0 - nx) + (c.1 - ny) * (c.1 - ny) <= c.2 * c.2
}
pub fn box_box(a: (f32, f32, f32, f32), b: (f32, f32, f32, f32)) -> bool {
    (a.0 - b.0).abs() <= a.2 + b.2 && (a.1 - b.1).abs() <= a.3 + b.3
}

pub fn init(seed: u32) -> Enemies {
    let mut rng = seed ^ 0x9E37_79B9;
    if rng == 0 {
        rng = 1;
    }
    Enemies {
        rng,
        fx_rng: (seed ^ 0x2545_F491).max(1),
        sfx: 0,
        last_kind: T_NONE,
        last_idx: 0,
        ducks: ducks::init(&mut rng),
        rockets: rocket::init(&mut rng),
        jacks: jack::init(&mut rng),
        boxes: jackbox::init(&mut rng),
        cannons: cannon::init(&mut rng),
        tubas: tuba::init(),
        walls: wall::init(&mut rng),
        fx: fx::Effects::new(seed),
        flash: flash::Flashes::default(),
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    let en = &mut super::game::game(state).en;
    en.fx.update(dt);
    en.flash.update(dt);
    ducks::update(state, dt);
    rocket::update(state, dt);
    jack::update(state, dt);
    jackbox::update(state, dt);
    cannon::update(state, dt);
    tuba::update(state, dt);
    wall::update(state, dt);
}
