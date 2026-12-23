//! FunhousePlatformingLevelJackSpawner y ...Jack: caen (o suben), y tras 2.5 s persiguen al jugador.

use super::*;
use crate::levels::funhouse::game::{game, player_center};
use crate::math::{sinf, sqrtf};

/// (x, y, initialSpawnTime, spawnTime, xRange, isBottom) de los 6 JackSpawner de la escena.
type Spawner = (f32, f32, (f32, f32), (f32, f32), f32, bool);
pub const SPAWNERS: [Spawner; 6] = [
    (15082.0, -368.03, (0.0, 1.0), (8.0, 9.0), 50.0, true),
    (15624.8, 726.97, (0.0, 1.0), (9.0, 11.0), 25.0, false),
    (16764.8, 726.97, (0.0, 1.0), (8.0, 9.0), 50.0, false),
    (17755.8, 726.97, (1.0, 2.0), (8.0, 9.0), 50.0, false),
    (19445.8, -368.03, (0.0, 1.0), (8.0, 9.0), 25.0, true),
    (20041.8, 726.97, (1.0, 2.0), (8.0, 9.0), 50.0, false),
];
const LAUNCH: f32 = 200.0;
const HOMING: f32 = 200.0;
const BEFORE_HOMING: f32 = 2.5;
const EASE: f32 = 1.0;
const ROTATION: f32 = 200.0;
const LIFE: f32 = 9999.0 + EASE + BEFORE_HOMING;
pub const RADIUS: f32 = 44.66;
pub const HP: f32 = 2.0;
pub const N: usize = 8;

#[derive(Clone, Copy)]
pub struct Jack {
    pub on: bool,
    pub pink: bool,
    pub entered: bool,
    /// launchVelocity hacia arriba (isBottom).
    pub up: bool,
    pub x: f32,
    pub y: f32,
    pub dx: f32,
    pub dy: f32,
    pub t: f32,
    pub hp: f32,
    /// Toco al jugador: muere al cuadro siguiente, con el dano ya hecho.
    pub touched: bool,
    pub pose: u8,
    pub pose_t: f32,
    /// switch_cr: segundos hasta el siguiente OnSwitch.
    pub switch: f32,
}

/// Idle_A, Trans_A_B, Idle_B y Trans_B_A del Animator, con su duracion (en el verde A y B estan cambiados).
pub const POSES: u8 = 4;
fn pose_len(pose: u8, pink: bool) -> f32 {
    match pose {
        1 => 0.5,
        3 => 0.5417,
        p if (p == 0) == pink => 0.3333,
        _ => 0.625,
    }
}

const OFF: Jack = Jack {
    on: false,
    pink: false,
    entered: false,
    up: false,
    x: 0.0,
    y: 0.0,
    dx: 0.0,
    dy: 0.0,
    t: 0.0,
    hp: 0.0,
    touched: false,
    pose: 0,
    pose_t: 0.0,
    switch: 0.0,
};

impl Jack {
    fn step_pose(&mut self, rng: &mut u32, dt: f32) {
        self.pose_t += dt;
        self.switch -= dt;
        let len = pose_len(self.pose, self.pink);
        if self.pose_t < len {
            return;
        }
        self.pose_t -= len;
        if self.pose & 1 == 1 {
            self.pose = (self.pose + 1) % POSES;
        } else if self.switch <= 0.0 {
            self.pose += 1;
            self.switch = range(rng, 1.5, 3.0);
        }
    }

    pub fn die(&mut self, sfx: &mut u32, fx: &mut fx::Effects) {
        self.on = false;
        *sfx |= SFX_JACK_DEATH;
        fx.explosion(self.x, self.y);
    }
}

#[derive(Clone, Copy)]
pub struct Jacks {
    pub timer: [f32; 6],
    pub list: [Jack; N],
}

pub fn init(rng: &mut u32) -> Jacks {
    let mut timer = [0.0; 6];
    for (t, s) in timer.iter_mut().zip(SPAWNERS.iter()) {
        *t = range(rng, s.2.0, s.2.1);
    }
    Jacks { timer, list: [OFF; N] }
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let c = player_center(state);
    let alive = state.hp > 0;
    let (_, hw, hh) = player_collider_box(state.y, state.p_collider);
    let body = (c.0, c.1, hw, hh);
    let en = &mut game(state).en;
    for (t, s) in en.jacks.timer.iter_mut().zip(SPAWNERS.iter()) {
        if *t > 0.0 {
            *t -= dt;
            continue;
        }
        // CupheadLevelCamera.ContainsPoint(pos, (0, 1000)): espera hasta que el spawner entre en pantalla
        let x = s.0 + range(&mut en.rng, -s.4, s.4);
        if !v.contains(x, s.1, 0.0, 1000.0) {
            continue;
        }
        let pink = coin(&mut en.rng);
        let up = s.5;
        if let Some(j) = en.jacks.list.iter_mut().find(|j| !j.on) {
            let dy = if up { 1.0 } else { -1.0 };
            let switch = range(&mut en.fx_rng, 1.5, 3.0);
            *j = Jack { on: true, pink, up, x, y: s.1, dy, hp: HP, switch, ..OFF };
            *t = range(&mut en.rng, s.3.0, s.3.1);
        }
    }
    for j in en.jacks.list.iter_mut().filter(|j| j.on) {
        j.t += dt;
        j.step_pose(&mut en.fx_rng, dt);
        if j.touched {
            j.die(&mut en.sfx, &mut en.fx);
            continue;
        }
        if alive {
            let (tx, ty) = (c.0 - j.x, c.1 - j.y);
            let d = sqrtf(tx * tx + ty * ty);
            if d > 0.0 {
                let k = (dt * ROTATION).min(1.0);
                let (nx, ny) = (j.dx + (tx / d - j.dx) * k, j.dy + (ty / d - j.dy) * k);
                let n = sqrtf(nx * nx + ny * ny);
                if n > 0.0 {
                    (j.dx, j.dy) = (nx / n, ny / n);
                }
            }
        }
        let (hx, hy) = (j.dx * HOMING, j.dy * HOMING);
        let ly = if j.up { LAUNCH } else { -LAUNCH };
        let (vx, vy) = if j.t < BEFORE_HOMING {
            (0.0, ly)
        } else if j.t < BEFORE_HOMING + EASE {
            let k = sinf((j.t - BEFORE_HOMING) / EASE * core::f32::consts::FRAC_PI_2);
            (hx * k, ly + (hy - ly) * k)
        } else {
            (hx, hy)
        };
        j.x += vx * dt;
        j.y += vy * dt;
        j.touched = alive && circle_box((j.x, j.y, RADIUS), body);
        if v.contains(j.x, j.y, 0.0, 0.0) {
            j.entered = true;
        }
        if (j.entered && !v.contains(j.x, j.y, 100.0, 100.0)) || j.t >= LIFE {
            j.on = false;
        }
    }
    // OnCollision: dos Jack que se tocan mueren
    for a in 0..N {
        for b in a + 1..N {
            let (p, q) = (en.jacks.list[a], en.jacks.list[b]);
            let (dx, dy) = (p.x - q.x, p.y - q.y);
            if p.on && q.on && dx * dx + dy * dy <= 4.0 * RADIUS * RADIUS {
                en.jacks.list[a].die(&mut en.sfx, &mut en.fx);
                en.jacks.list[b].die(&mut en.sfx, &mut en.fx);
            }
        }
    }
}
