//! FunhousePlatformingLevelWall (PlatformingLevelBigEnemy): bloquea la camara, dispara besos con las bocinas y
//! abre las bocas (autos la primera, lengua la segunda). Se cruza por una boca abierta o matandola.

use super::*;
use crate::levels::boss::Bursts;
use crate::levels::funhouse::game::{game, game_ref, player_center};
use crate::math::sqrtf;

pub struct WallData {
    pub x: f32,
    pub y: f32,
    /// CircleCollider2D (offset).
    pub off: (f32, f32),
    pub pass_x: f32,
    pub hp: f32,
    pub horn_top: (f32, f32),
    pub horn_bottom: (f32, f32),
    pub top_delay: (f32, f32),
    pub bottom_delay: (f32, f32),
    pub open_delay: (f32, f32),
    pub tongue: bool,
}

pub const WALLS: [WallData; 2] = [
    WallData {
        x: 5832.0,
        y: 174.0,
        off: (-1.9, -3.5),
        pass_x: 5822.0,
        hp: 120.0,
        horn_top: (5770.0, 468.0),
        horn_bottom: (5780.0, -123.0),
        top_delay: (3.7, 4.7),
        bottom_delay: (4.6, 5.7),
        open_delay: (3.0, 4.1),
        tongue: false,
    },
    WallData {
        x: 23402.8,
        y: 158.97,
        off: (-1.07, 2.8),
        pass_x: 23422.8,
        hp: 90.0,
        horn_top: (23459.8, 462.0),
        horn_bottom: (23462.8, -115.0),
        top_delay: (3.5, 4.5),
        bottom_delay: (4.5, 5.7),
        open_delay: (2.5, 3.5),
        tongue: true,
    },
];
pub const RADIUS: f32 = 45.01;
const LOCK_DISTANCE: f32 = 800.0;
/// horn_attack_*: ShootProjectile* a los 0.5833 s de 1.3333.
const HORN: f32 = 0.5833;
const HORN_LEN: f32 = 1.3333;
/// Eye_Hit.
const EYE_HIT: f32 = 1.5;
/// LevelBossDeathExploder: 3 s de explosiones alrededor de (x + 115.3, y).
const BURSTS: f32 = 3.0;
const BURST_X: f32 = 115.3;
const BURST_RADIUS: f32 = 366.16;
const KISS_SPEED: f32 = 550.0;
/// Wall_Projectile_0: CircleCollider2D r 49.13.
pub const KISS_R: f32 = 49.13;
/// Open_Start de las bocas.
const OPEN_START: f32 = 0.3333;
/// Wall2: uh_oh antes de abrir (Steam 220413 f3272-3362).
const UH_OH: f32 = 1.5;
const MOUTH_OPEN: f32 = 1.5;
const CAR_GAP: f32 = 0.7;
const CAR_SPEED: f32 = 700.0;
const TONGUE_TIME: f32 = 1.5 + 0.3333;
const MOUTH_X: f32 = 6121.0;
/// topTransform / bottomTransform de la primera pared y de la lengua.
const MOUTH_Y: (f32, f32) = (536.0, -182.0);
pub const TONGUE_POS: (f32, f32, f32) = (22889.8, 460.0, -127.0);
pub const N_KISS: usize = 6;

pub const W_IDLE: u8 = 0;
pub const W_LOCKED: u8 = 1;
pub const W_DEAD: u8 = 2;

pub const M_CLOSED: u8 = 0;
pub const M_WARN: u8 = 1;
pub const M_OPENING: u8 = 2;
pub const M_OPEN: u8 = 3;

/// Lo que muestra la lengua (Intro, Tongue y Outro del Animator WallTongue).
pub const TONGUE_LOOP: f32 = 0.5417;
pub const TONGUE_OUT: f32 = 1.5;
/// *_Close.
pub const CLOSE: f32 = 0.3333;

#[derive(Clone, Copy)]
pub struct Wall {
    pub st: u8,
    pub hp: f32,
    pub mouth: u8,
    pub top: bool,
    pub t: f32,
    pub cars: u8,
    pub car_type: u8,
    /// Espera del siguiente bocinazo y tiempo de su animacion (-1 = ninguna): arriba, abajo.
    pub wait: [f32; 2],
    pub horn: [f32; 2],
    pub dead_t: f32,
    /// Tiempo en el estado actual de la boca.
    pub since: f32,
    /// Ya abrio alguna vez: M_CLOSED empieza con *_Close.
    pub shutting: bool,
    /// Eye_Hit (-1 = Eye_Idle) y si el disparador quedo puesto para otra vuelta.
    pub eye_t: f32,
    pub eye_again: bool,
    pub bursts: Bursts,
}

impl Wall {
    /// OnDamageTaken: SetTrigger("eyeHit").
    pub fn hurt(&mut self) {
        self.eye_again = self.eye_t >= 0.0;
        self.eye_t = self.eye_t.max(0.0);
    }

    fn mouth_to(&mut self, mouth: u8, t: f32) {
        (self.mouth, self.t, self.since) = (mouth, t, 0.0);
    }
}

#[derive(Clone, Copy)]
pub struct Kiss {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Walls {
    pub list: [Wall; 2],
    pub kisses: [Kiss; N_KISS],
}

pub fn init(rng: &mut u32) -> Walls {
    let mut list = [Wall {
        st: W_IDLE,
        hp: 0.0,
        mouth: M_CLOSED,
        top: false,
        t: 0.0,
        cars: 0,
        car_type: 0,
        wait: [0.0; 2],
        horn: [-1.0; 2],
        dead_t: 0.0,
        since: 0.0,
        shutting: false,
        eye_t: -1.0,
        eye_again: false,
        bursts: Bursts::default(),
    }; 2];
    for (w, d) in list.iter_mut().zip(WALLS.iter()) {
        w.hp = d.hp;
        w.top = coin(rng);
        w.wait = [range(rng, d.top_delay.0, d.top_delay.1), range(rng, d.bottom_delay.0, d.bottom_delay.1)];
        w.t = range(rng, d.open_delay.0, d.open_delay.1);
    }
    Walls { list, kisses: [Kiss { on: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, t: 0.0 }; N_KISS] }
}

pub fn circle(k: usize) -> (f32, f32, f32) {
    let d = &WALLS[k];
    (d.x + d.off.0, d.y + d.off.1, RADIUS)
}

/// Caja de la lengua mientras esta fuera (BoxCollider2D 504x52 offset (-252, 0)).
/// Solo aplica a la pared con lengua (`WALLS[k].tongue`) y acompana el despliegue y repliegue visual.
pub fn tongue(w: &Wall, k: usize) -> Option<(f32, f32, f32, f32)> {
    if !WALLS[k].tongue || w.st != W_LOCKED || w.mouth != M_OPEN || w.t >= TONGUE_TIME {
        return None;
    }
    let frac = if w.since < TONGUE_LOOP {
        (w.since / TONGUE_LOOP).clamp(0.0, 1.0)
    } else if w.since >= TONGUE_OUT {
        (1.0 - (w.since - TONGUE_OUT) / (TONGUE_TIME - TONGUE_OUT)).clamp(0.0, 1.0)
    } else {
        1.0
    };
    if frac <= 0.08 {
        return None;
    }
    let hw = 252.0 * frac;
    let y = if w.top { TONGUE_POS.1 } else { TONGUE_POS.2 };
    Some((TONGUE_POS.0 - hw, y, hw, 26.0))
}

/// Grupos de colliders de la pared `k`: (boca arriba, boca abajo, centro, muerta).
fn group(k: usize, i: usize) -> u8 {
    1 << (k * 4 + i)
}

pub fn die(state: &mut GameState, k: usize) {
    let g = game(state);
    let w = &mut g.en.walls.list[k];
    (w.st, w.mouth, w.dead_t) = (W_DEAD, M_CLOSED, 0.0);
    w.bursts.start();
    g.en.sfx |= SFX_WALL_DEATH;
    g.groups_on &= !(group(k, 0) | group(k, 1) | group(k, 2));
    g.groups_on |= group(k, 3);
    (g.autoscroll, g.stop_scroll) = (false, false);
    g.cam.locked = false;
}

/// camera_locking_cr + slide_camera_cr.
fn step_lock(state: &mut GameState, k: usize) {
    let d = &WALLS[k];
    let cx = player_center(state).0;
    let g = game(state);
    match g.en.walls.list[k].st {
        W_IDLE => {
            if cx - d.x > -LOCK_DISTANCE {
                g.en.walls.list[k].st = W_LOCKED;
                g.autoscroll = true;
                g.cam.locked = false;
            }
        }
        W_LOCKED => {
            if g.autoscroll && g.cam.x - d.x >= -500.0 {
                g.stop_scroll = true;
            }
            if cx > d.pass_x {
                die(state, k);
            }
        }
        _ => {}
    }
}

fn step_mouth(state: &mut GameState, k: usize, dt: f32) {
    let d = &WALLS[k];
    let g = game(state);
    let mut groups = g.groups_on;
    let xmax = super::super::camera::HALF_W;
    let cam_y = g.cam.y;
    let en = &mut g.en;
    let w = &mut en.walls.list[k];
    w.t -= if w.mouth == M_OPEN { -dt } else { dt };
    w.since += dt;
    let slot = group(k, if w.top { 0 } else { 1 });
    match w.mouth {
        M_CLOSED if w.t <= 0.0 => {
            if d.tongue {
                w.mouth_to(M_WARN, UH_OH);
                en.sfx |= SFX_WALL_OPEN;
            } else {
                w.mouth_to(M_OPENING, OPEN_START);
                en.sfx |= SFX_CAR_HONK;
                // SpawnHonk: borde derecho de la camara, a la altura de la boca
                en.fx.honk(xmax, if w.top { MOUTH_Y.0 } else { MOUTH_Y.1 } - cam_y, false);
            }
        }
        M_WARN if w.t <= 0.0 => w.mouth_to(M_OPENING, OPEN_START),
        M_OPENING if w.t <= 0.0 => {
            w.mouth_to(M_OPEN, 0.0);
            w.cars = 0;
            groups &= !slot;
            en.sfx |= if d.tongue { SFX_TONGUE } else { SFX_WALL_OPEN };
        }
        M_OPEN => {
            if !d.tongue && w.cars < 2 && w.t >= CAR_GAP * w.cars as f32 {
                // Car.Init(pos, 180): abajo va volteado
                let (y, flip) = if w.top { (MOUTH_Y.0, false) } else { (MOUTH_Y.1, true) };
                let idx = w.car_type;
                w.car_type = (w.car_type + 1) % 4;
                w.cars += 1;
                super::ducks::spawn_car(&mut en.ducks.cars, MOUTH_X, y, flip, idx, CAR_SPEED);
            }
            let open_for = if d.tongue { TONGUE_TIME + MOUTH_OPEN } else { 2.0 * CAR_GAP + MOUTH_OPEN };
            if w.t >= open_for {
                groups |= slot;
                w.top = !w.top;
                let wait = range(&mut en.rng, d.open_delay.0, d.open_delay.1);
                w.mouth_to(M_CLOSED, wait);
                w.shutting = true;
                en.sfx |= SFX_WALL_CLOSE;
            }
        }
        _ => {}
    }
    g.groups_on = groups;
}

fn step_horns(state: &mut GameState, k: usize, dt: f32) {
    let d = &WALLS[k];
    let target = player_center(state);
    // ShootProjectile* apunta a player.transform.position (los pies)
    let feet = (target.0, state.y);
    let en = &mut game(state).en;
    let Walls { list, kisses } = &mut en.walls;
    let w = &mut list[k];
    for i in 0..2 {
        let delay = if i == 0 { d.top_delay } else { d.bottom_delay };
        w.wait[i] -= dt;
        if w.wait[i] <= 0.0 {
            w.wait[i] = range(&mut en.rng, delay.0, delay.1);
            w.horn[i] = 0.0;
            en.sfx |= SFX_WALL_HORN;
        }
        if w.horn[i] >= 0.0 {
            let was = w.horn[i];
            w.horn[i] += dt;
            if w.horn[i] >= HORN_LEN {
                w.horn[i] = -1.0;
            }
            if was < HORN && w.horn[i] >= HORN {
                let p = if i == 0 { d.horn_top } else { d.horn_bottom };
                let (tx, ty) = (feet.0 - p.0, feet.1 - p.1);
                let n = sqrtf(tx * tx + ty * ty).max(1.0);
                if let Some(s) = kisses.iter_mut().find(|s| !s.on) {
                    *s = Kiss { on: true, x: p.0, y: p.1, vx: tx / n * KISS_SPEED, vy: ty / n * KISS_SPEED, t: 0.0 };
                }
                en.fx.horn(p.0, p.1);
            }
        }
    }
}

/// explode_cr, con el HitFlash de la pared en cada explosion.
fn step_dead(state: &mut GameState, k: usize, dt: f32) {
    let w = &mut game(state).en.walls.list[k];
    if w.st != W_DEAD {
        return;
    }
    w.dead_t += dt;
    if w.dead_t < BURSTS {
        let mut b = w.bursts;
        if b.step(state, (WALLS[k].x + BURST_X, WALLS[k].y), BURST_RADIUS, dt) {
            game(state).en.flash.hit(T_WALL, k as u8);
        }
        game(state).en.walls.list[k].bursts = b;
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    for k in 0..2 {
        step_lock(state, k);
        if game_ref(state).en.walls.list[k].st == W_LOCKED {
            step_horns(state, k, dt);
            step_mouth(state, k, dt);
        } else {
            step_dead(state, k, dt);
        }
        let w = &mut game(state).en.walls.list[k];
        if w.eye_t >= 0.0 {
            w.eye_t += dt;
            if w.eye_t >= EYE_HIT {
                w.eye_t = if w.eye_again { 0.0 } else { -1.0 };
                w.eye_again = false;
            }
        }
    }
    let v = view_of(state);
    for s in game(state).en.walls.kisses.iter_mut().filter(|s| s.on) {
        s.x += s.vx * dt;
        s.y += s.vy * dt;
        s.t += dt;
        if !v.contains(s.x, s.y, 200.0, 200.0) {
            s.on = false;
        }
    }
}
