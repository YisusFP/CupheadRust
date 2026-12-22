//! MountainPlatformingLevelMudman (grande y chico) y su spawner: brotan en el elevador en marcha, caminan a 193 px/s y
//! se deshacen a 70 px del borde o cuando el elevador se detiene.
use super::data::{MUD_BIG, MUD_DELAY, MUD_POINTS, MUD_SIZES, MUD_SMALL};
use super::ground::{self, Body, GroundProps};
use super::types::*;
use super::util::{rnd, rnd_int};
use super::{Ctx, SFX_MUD_SPAWN};
use crate::levels::mountain::game::Terrain;

/// EnemyDatabase: smallmudman / mudman.
const HP: [f32; 2] = [22.0, 50.0];
const PROPS: GroundProps = GroundProps { speed: 193.0, gravity: 1200.0, turn_dist: 70.0 };
/// Mudman_Small/Large.prefab: BoxCollider2D.
const OFF: [(f32, f32); 2] = [(10.2, 80.0), (20.5, 116.8)];
const HALF: [(f32, f32); 2] = [(40.75, 70.91), (59.885, 124.095)];

pub const A_INTRO: u8 = 0;
pub const A_IDLE: u8 = 1;
pub const A_OUTRO: u8 = 2;
const LEN: [[f32; 3]; 2] = [[25.0 / 24.0, 32.0 / 24.0, 18.0 / 24.0], [26.0 / 24.0, 32.0 / 24.0, 19.0 / 24.0]];
/// Evento Delete.
const EV_DELETE: [f32; 2] = [17.0 / 24.0, 18.0 / 24.0];

#[derive(Clone, Copy, Default)]
pub struct Mudman {
    pub b: Body,
    pub anim: Anim,
    pub hp: f32,
    pub active: bool,
    /// 0 chico, 1 grande.
    pub big: u8,
    pub col_on: bool,
    pub melting: bool,
    /// come_up_cr: espera el final de "Intro".
    pub rising: bool,
    /// Trigger "Outro" pendiente (Idle solo sale al final del clip).
    pub outro: bool,
    /// check_cr sigue viva (despawn_cr la detiene).
    pub check: bool,
    /// FrameDelayedCallback(base.Die, 1).
    pub dying: bool,
}

/// Oleadas de hasta 2 cada 3.3-4.3 s; cruzar los 988 px del elevador toma ~5.1 s + entrada y salida.
pub const MUD_POOL: usize = 8;

#[derive(Clone, Copy, Default)]
pub struct MudSpawner {
    pub on: bool,
    pub skip: bool,
    pub size_i: u8,
    pub big_i: u8,
    pub small_i: u8,
    pub wait: Delay,
}

impl Mudman {
    pub fn sx(&self) -> f32 {
        -(self.b.dir as f32)
    }
    pub fn bounds(&self) -> (f32, f32, f32, f32) {
        let k = self.big as usize;
        (self.b.x + OFF[k].0 * self.sx(), self.b.y + OFF[k].1, HALF[k].0, HALF[k].1)
    }
}

/// SpawnMudmen().
pub fn start(s: &mut MudSpawner, rng: &mut u32) {
    *s = MudSpawner {
        on: true,
        skip: true, // initialDelayRange 0-0: WaitForSeconds(0) cuesta el cuadro en que arranca
        size_i: rnd_int(rng, 0, MUD_SIZES.len() as i32) as u8,
        big_i: rnd_int(rng, 0, MUD_BIG.len() as i32) as u8,
        small_i: rnd_int(rng, 0, MUD_SMALL.len() as i32) as u8,
        wait: Delay::default(),
    };
}

pub fn spawner(s: &mut MudSpawner, pool: &mut [Mudman; MUD_POOL], moving: bool, c: &mut Ctx, dt: f32) {
    if !s.on {
        return;
    }
    if s.skip {
        s.skip = false;
        return;
    }
    if !s.wait.poll(dt) {
        return;
    }
    if !moving {
        s.on = false;
        return;
    }
    let big = MUD_SIZES[s.size_i as usize] == b'B';
    let points = if big { MUD_BIG[s.big_i as usize] } else { MUD_SMALL[s.small_i as usize] };
    for p in points.into_iter().filter(|&p| p > 0) {
        let (x, y) = MUD_POINTS[p as usize - 1];
        if let Some(m) = pool.iter_mut().find(|m| !m.active) {
            let b = Body::new(x, y, if p < 3 { 1 } else { -1 });
            *m = Mudman {
                b,
                hp: HP[big as usize],
                active: true,
                big: big as u8,
                melting: true,
                rising: true,
                check: true,
                ..Default::default()
            };
        }
    }
    *c.sfx |= SFX_MUD_SPAWN;
    if big {
        s.big_i = (s.big_i + 1) % MUD_BIG.len() as u8;
    } else {
        s.small_i = (s.small_i + 1) % MUD_SMALL.len() as u8;
    }
    s.size_i = (s.size_i + 1) % MUD_SIZES.len() as u8;
    s.wait = Delay::new(rnd(c.rng, MUD_DELAY));
    s.wait.poll(dt);
    s.skip = false;
}

pub fn fixed(m: &mut Mudman, g: &Terrain) {
    if m.melting || m.dying {
        return;
    }
    let hw = if m.col_on { HALF[m.big as usize].0 } else { 0.0 };
    if ground::fixed(&mut m.b, &PROPS, g, hw) {
        // Turn() -> StopAllCoroutines + despawn_cr
        m.melting = true;
        m.col_on = false;
        m.outro = true;
        m.check = false;
    }
}

pub fn update(m: &mut Mudman, moving: bool, dt: f32) {
    if m.dying {
        m.active = false;
        return;
    }
    let k = m.big as usize;
    if m.check && !moving {
        // check_cr: "Outro" y collider apagado al empezar el clip; el cuerpo sigue avanzando (melting = false)
        m.outro = true;
        if m.anim.st == A_OUTRO {
            m.col_on = false;
            m.check = false;
        }
    }
    if m.rising && m.anim.st != A_INTRO {
        m.rising = false;
        m.melting = false;
        m.col_on = true;
    }
    if m.anim.st == A_OUTRO {
        m.anim.t += dt;
        if m.anim.t >= EV_DELETE[k] - 1e-4 {
            m.active = false;
        }
        return;
    }
    if m.anim.step(LEN[k][m.anim.st as usize], dt) {
        m.anim.st = if m.anim.st == A_IDLE && m.outro { A_OUTRO } else { A_IDLE };
    }
}
