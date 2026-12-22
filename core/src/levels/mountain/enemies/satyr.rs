//! MountainPlatformingLevelSatyr y su spawner: sale de detras del suelo de un salto (750 px desde y = 0), aterriza y corre a
//! 500 px/s; se da la vuelta en los bordes y contra la pared (MountainPlatformingLevelWall).
use super::Ctx;
use super::data::SATYRS;
use super::ground::{self, Body, GroundProps};
use super::types::*;
use super::util::{cam_contains, rnd, rnd_int};
use super::{SFX_SATYR_LAND, SFX_SATYR_SPAWN};
use crate::levels::mountain::game::Terrain;

/// EnemyDatabase: satyr.
pub const HP: f32 = 4.0;
const PROPS: GroundProps = GroundProps { speed: 500.0, gravity: 2000.0, turn_dist: 10.0 };
const JUMP_HEIGHT: f32 = 750.0;
const JUMP_LENGTH: f32 = -20.0;
/// Satyr.prefab: BoxCollider2D.
const OFF: (f32, f32) = (6.7, 65.5);
const HALF: (f32, f32) = (26.85, 71.5);

pub const A_INTRO: u8 = 0;
pub const A_INTRO_CONTINUE: u8 = 1;
pub const A_SKIP: u8 = 2;
pub const A_SKIP_2: u8 = 3;
pub const A_TURN: u8 = 4;
pub const A_TURN_END: u8 = 5;
const LEN: [f32; 6] = [10.0 / 24.0, 9.0 / 24.0, 1.0, 1.0 / 24.0, 4.0 / 24.0, 25.0 / 24.0];

#[derive(Clone, Copy, Default)]
pub struct Satyr {
    pub b: Body,
    pub anim: Anim,
    pub hp: f32,
    /// change_layer_cr: 0.5 s con el collider apagado (y en la capa Background).
    pub layer_t: f32,
    pub active: bool,
    pub col_on: bool,
    pub entered: bool,
    /// Aterrizo: corre "Intro_Continue".
    pub landed: bool,
    /// Toca una pared (OnCollision Enter).
    pub at_wall: bool,
}

/// Con 6 spawners cada 2-5 s (3 en camara como mucho) y ~4 s de vida.
pub const SATYR_POOL: usize = 12;

#[derive(Clone, Copy, Default)]
pub struct SatyrSpawner {
    pub wait: Delay,
    pub dir_i: u8,
    /// `yield return null` del final del bucle.
    pub skip: bool,
}

pub fn init(rng: &mut u32) -> [SatyrSpawner; SATYRS.len()] {
    core::array::from_fn(|i| SatyrSpawner {
        dir_i: rnd_int(rng, 0, SATYRS[i].dirs.len() as i32) as u8,
        wait: Delay::new(rnd(rng, SATYRS[i].delay)),
        skip: false,
    })
}

impl Satyr {
    pub fn sx(&self) -> f32 {
        -(self.b.dir as f32)
    }
    pub fn bounds(&self) -> (f32, f32, f32, f32) {
        (self.b.x + OFF.0 * self.sx(), self.b.y + OFF.1, HALF.0, HALF.1)
    }
}

pub fn spawner(
    s: &mut SatyrSpawner,
    i: usize,
    pool: &mut [Satyr; SATYR_POOL],
    c: &mut Ctx,
    scroll: (f32, f32),
    dt: f32,
) {
    if s.skip {
        s.skip = false;
        s.wait = Delay::new(rnd(c.rng, SATYRS[i].delay));
    }
    if !s.wait.poll(dt) {
        return;
    }
    s.skip = true;
    let d = &SATYRS[i];
    let sc = if d.scroll { scroll } else { (0.0, 0.0) };
    let (x, y) = (d.x + sc.0 + rnd(c.rng, (-d.range, d.range)), d.y + sc.1);
    if !cam_contains(c.cam, (x, y), (0.0, 1000.0)) {
        return;
    }
    let dir = match d.dirs[s.dir_i as usize] {
        b'L' => -1,
        b'R' => 1,
        _ if c.feet.0 < x => -1,
        _ => 1,
    };
    s.dir_i = (s.dir_i + 1) % d.dirs.len() as u8;
    if let Some(e) = pool.iter_mut().find(|e| !e.active) {
        // Jump() arranca jump_cr antes de poner jumping = true: la corrutina se salta la espera y hace
        // SetPosition(y = directionManager.down.pos.y), que aun vale 0 (Steam: el salto siempre sale de y = 0)
        let mut b = Body::new(x, 0.0, dir);
        b.jump(JUMP_HEIGHT, JUMP_LENGTH, PROPS.gravity);
        *e = Satyr { b, hp: HP, active: true, ..Default::default() };
        *c.sfx |= SFX_SATYR_SPAWN;
    }
}

/// Turn(): turning = true y Play("Turn") (hasTurnAnimation).
fn turn(e: &mut Satyr) {
    e.b.turning = true;
    e.b.since_turn = 0.0;
    e.anim.play(A_TURN);
}

/// FixedUpdate y contacto con las paredes `walls` (centro y medios tamanos).
pub fn fixed(e: &mut Satyr, g: &Terrain, walls: &[Option<(f32, f32, f32, f32)>]) {
    let hw = if e.col_on { HALF.0 } else { 0.0 };
    if ground::fixed(&mut e.b, &PROPS, g, hw) {
        turn(e);
    }
    let b = e.bounds();
    let hit = e.col_on && walls.iter().flatten().any(|w| super::util::box_box(b.0, b.1, b.2, b.3, w.0, w.1, w.2, w.3));
    if hit && !e.at_wall {
        turn(e);
    }
    e.at_wall = hit;
}

pub fn update(e: &mut Satyr, c: &mut Ctx, dt: f32) {
    // Turn/Play desde FixedUpdate: el Animator lo muestra con t = 0 en este cuadro
    let fresh_turn = e.anim.st == A_TURN && e.anim.t == 0.0 && e.b.turning && e.b.since_turn == 0.0;
    super::offscreen(&mut e.active, &mut e.entered, true, (e.b.x, e.b.y), c.cam);
    if !e.col_on {
        e.layer_t += dt;
        e.col_on = e.layer_t > 0.5 - 1e-4 + dt;
    }
    if !e.landed && e.b.grounded {
        e.landed = true;
        e.b.landing = true;
        e.b.y = e.b.down_y;
        e.anim.play(A_INTRO_CONTINUE);
        *c.sfx |= SFX_SATYR_LAND;
        return;
    }
    if e.b.landing && e.anim.st != A_INTRO_CONTINUE {
        e.b.landing = false;
    }
    if fresh_turn {
        e.b.since_turn = 1e-6; // solo marca que el cuadro inicial ya paso
        return;
    }
    if !e.anim.step(LEN[e.anim.st as usize], dt) {
        return;
    }
    e.anim.st = match e.anim.st {
        A_INTRO_CONTINUE | A_SKIP_2 | A_TURN_END => A_SKIP,
        A_SKIP => A_SKIP_2,
        A_TURN => {
            // turn_cr: cambia de lado al terminar el clip
            e.b.dir = -e.b.dir;
            e.b.turning = false;
            A_TURN_END
        }
        s => s,
    };
}
