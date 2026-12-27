//! MountainPlatformingLevelMiner (+ MinerSpawner, MinerRope y PickaxeProjectile). Baja 400 px por la cuerda en 1 s,
//! espera 0.4 s, salta a la plataforma, mira al jugador y lanza el pico, que vuelve a su mano.
use super::data::MINERS;
use super::types::*;
use super::util::{DT, cam_bounds, cast, rnd};
use super::{Ctx, SFX_MINER_CATCH, SFX_MINER_SPAWN, SFX_MINER_THROW};
use crate::levels::frogs::ease::{ease_in_sine, ease_out_sine};
use crate::levels::mountain::game::Terrain;
use crate::levels::mountain::geom::{Dir, GROUND};
use crate::math::{atan2f, cosf, sinf, sqrtf};

/// EnemyDatabase: miner.
pub const HP: f32 = 21.0;
const FLOAT_SPEED: f32 = 1000.0;
const DESCEND_TIME: f32 = 1.0;
const DESCEND: f32 = 400.0;
const ROPE_TIME: f32 = 0.5;
const SHOT_DELAY: (f32, f32) = (0.5, 1.0);
const SHOOT_SPEED: f32 = 550.0;
const DISTANCE: f32 = 650.0;
/// Miner.prefab: BoxCollider2D, Root, CatchRoot y Rope (locales).
const HALF: (f32, f32) = (50.345, 103.05);
const ROOT: (f32, f32) = (-76.0, 131.0);
const CATCH: (f32, f32) = (38.0, 308.6);
const ROPE_Y: f32 = 170.0;
/// Miner_Pickaxe.prefab: CircleCollider2D.
pub const PICK_R: f32 = 47.19;

/// Estados del Animator.
pub const A_HOLD: u8 = 0;
pub const A_JUMP_START: u8 = 1;
pub const A_JUMP_LOOP: u8 = 2;
pub const A_JUMP_END: u8 = 3;
pub const A_IDLE: u8 = 4;
pub const A_ATTACK: u8 = 5;
pub const A_CATCH: u8 = 6;
pub const A_TURN: u8 = 7;
const LEN: [f32; 8] = [1.0 / 3.0, 7.0 / 24.0, 5.0 / 24.0, 7.0 / 24.0, 0.5, 29.0 / 24.0, 0.25, 14.0 / 24.0];
const EV_THROW: f32 = 7.0 / 24.0;

/// Fases: spawner esperando, bajada, pausa en la cuerda, caida y en el suelo.
pub const P_WAIT: u8 = 0;
pub const P_DESCEND: u8 = 1;
pub const P_HANG: u8 = 2;
pub const P_DROP: u8 = 3;
pub const P_LAND: u8 = 4;
/// shoot_cr: fuera de camara, en minerShotDelay y con el pico en el aire.
pub const P_IDLE: u8 = 5;
pub const P_AIM: u8 = 6;
pub const P_SHOT: u8 = 7;

#[derive(Clone, Copy, Default)]
pub struct Miner {
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub anim: Anim,
    pub wait: Delay,
    /// MinerRope suelta: y y tiempo de PullRope (< 0 = sin cuerda propia).
    pub rope_x: f32,
    pub rope_y: f32,
    pub rope_sx: f32,
    pub rope_t: f32,
    pub phase: u8,
    /// _direction: 1 derecha, -1 izquierda.
    pub dir: i8,
    pub floating: bool,
    /// Trigger "Shoot" pendiente en el Animator.
    pub trig_shoot: bool,
    /// shoot_cr ya eligio jugador (look_direction_cr y face_direction_cr arrancan).
    pub aware: bool,
    /// isShooting: el pico salio.
    pub thrown: bool,
}

#[derive(Clone, Copy, Default)]
pub struct Pick {
    pub active: bool,
    /// Minero dueno; 255 = murio (el pico sigue de largo).
    pub owner: u8,
    /// 0 ida, 1 vuelta.
    pub leg: u8,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub from: (f32, f32),
    pub to: (f32, f32),
    pub back: (f32, f32),
    pub rot: f32,
}

/// Uno en vuelo por minero mas los que quedaron sin dueno (salen de los 3000 px en ~5.5 s).
pub const PICKS: usize = 8;

pub fn init(rng: &mut u32) -> [Miner; MINERS.len()] {
    core::array::from_fn(|i| Miner { wait: Delay::new(rnd(rng, MINERS[i].spawn)), rope_t: -1.0, ..Default::default() })
}

impl Miner {
    pub fn alive(&self) -> bool {
        self.phase != P_WAIT
    }
    /// localScale.x: Right = -1.
    pub fn sx(&self) -> f32 {
        -(self.dir as f32)
    }
    /// collider.bounds; los clips de la cuerda y del salto animan m_Offset.
    pub fn bounds(&self) -> (f32, f32, f32, f32) {
        let (ox, oy) = match self.anim.st {
            A_HOLD => (14.87, 202.7),
            A_JUMP_START => {
                let v = (self.anim.t / (2.0 / 24.0)).min(1.0);
                (14.87 + (33.7 - 14.87) * v, 175.98 + (162.6 - 175.98) * v)
            }
            A_JUMP_LOOP => (34.8, 164.4),
            _ => (14.87, 101.5),
        };
        (self.x + ox * self.sx(), self.y + oy, HALF.0, HALF.1)
    }
}

fn spawn(m: &mut Miner, i: usize, rng: &mut u32) {
    let d = &MINERS[i];
    let x = d.x + rnd(rng, (-d.range, d.range));
    let dir = if super::util::rnd_bool(rng) { -1 } else { 1 };
    *m = Miner {
        x,
        y: d.y,
        hp: HP,
        phase: P_DESCEND,
        dir,
        rope_t: m.rope_t,
        rope_x: m.rope_x,
        rope_y: m.rope_y,
        rope_sx: m.rope_sx,
        ..Default::default()
    };
}

/// FixedUpdate con floating = true: cae a floatSpeed y floatLand_cr lo pega al suelo (nunca sale de `landing`: el
/// Animator no tiene estado "Land", asi que no vuelve a moverse).
pub fn fixed(m: &mut Miner, g: &Terrain) {
    if !m.floating {
        return;
    }
    let o = m.y + 30.0;
    if let Some(h) = cast(g, GROUND, Dir::Down, (m.x, o), HALF.0, 2000.0)
        && o - h.point < 30.0
    {
        m.y = h.point;
        m.floating = false;
        return;
    }
    m.y -= FLOAT_SPEED * DT;
}

fn rope_free(m: &mut Miner, base_y: f32) {
    m.rope_sx = m.sx();
    m.rope_x = m.x + 14.0 * m.rope_sx;
    m.rope_y = base_y;
    m.rope_t = 0.0;
}

/// Corrutinas y Animator de un cuadro.
pub fn update(m: &mut Miner, i: usize, picks: &mut [Pick; PICKS], c: &mut Ctx, dt: f32) {
    if m.rope_t >= 0.0 {
        m.rope_t += dt;
        if m.rope_t > ROPE_TIME + dt {
            m.rope_t = -1.0;
        }
    }
    let d = &MINERS[i];
    match m.phase {
        P_WAIT => {
            if m.wait.poll(dt) {
                spawn(m, i, c.rng);
                *c.sfx |= SFX_MINER_SPAWN;
            }
            return;
        }
        P_DESCEND => {
            // t += Delta antes de colocar: el ultimo paso puede pasarse de 1 (Steam: queda en 235.28, no en 235)
            if m.wait.t < DESCEND_TIME - 1e-4 {
                m.wait.t += dt;
                m.y = lerp(d.y, d.y - DESCEND, in_out_sine(m.wait.t / DESCEND_TIME));
            } else {
                m.wait = Delay::new(0.4);
                m.wait.poll(dt);
                m.phase = P_HANG;
            }
        }
        P_HANG => {
            if m.wait.poll(dt) {
                m.anim.play(A_JUMP_START);
                m.floating = true;
                m.phase = P_DROP;
                return; // el trigger entra en el Animator de este cuadro con t = 0
            }
        }
        P_DROP => {
            if m.anim.st == A_JUMP_LOOP && !m.floating {
                m.anim.play(A_JUMP_END);
                rope_free(m, d.y - DESCEND);
                m.phase = P_LAND;
                return;
            }
        }
        P_LAND => {
            if m.anim.st == A_IDLE {
                m.phase = P_IDLE;
                shoot_wait(m, c);
            }
        }
        P_IDLE => shoot_wait(m, c),
        P_AIM => {
            if m.wait.poll(dt) {
                m.trig_shoot = true;
                m.thrown = false;
                m.phase = P_SHOT;
            }
        }
        _ => {
            // while (currentPickaxe != null || !isShooting)
            if m.thrown && !picks.iter().any(|p| p.active && p.owner as usize == i) {
                m.anim.play(A_CATCH);
                m.thrown = false;
                *c.sfx |= SFX_MINER_CATCH;
                m.phase = P_IDLE;
                return;
            }
        }
    }
    // face_direction_cr: Turn() si el jugador esta del otro lado y no ataca
    if m.aware && m.phase != P_SHOT && m.anim.st != A_TURN && (c.feet.0 - m.x) * (m.dir as f32) < 0.0 {
        m.anim.play(A_TURN);
        return;
    }
    animate(m, i, picks, c, dt);
}

fn shoot_wait(m: &mut Miner, c: &mut Ctx) {
    let (x0, x1, ..) = cam_bounds(c.cam);
    if m.x > x1 + 50.0 || m.x < x0 - 50.0 {
        return;
    }
    m.aware = true;
    m.wait = Delay::new(rnd(c.rng, SHOT_DELAY));
    m.phase = P_AIM;
}

fn animate(m: &mut Miner, i: usize, picks: &mut [Pick; PICKS], c: &mut Ctx, dt: f32) {
    if m.anim.st == A_ATTACK {
        // el clip no hace loop: se queda en el ultimo cuadro hasta Play("Catch")
        m.anim.t += dt;
        if fires(EV_THROW, m.anim.t, dt) {
            throw(m, i, picks, c.feet);
            *c.sfx |= SFX_MINER_THROW;
        }
        return;
    }
    if !m.anim.step(LEN[m.anim.st as usize], dt) {
        return;
    }
    m.anim.st = match m.anim.st {
        A_JUMP_START => A_JUMP_LOOP,
        A_JUMP_END | A_CATCH => A_IDLE,
        A_IDLE if m.trig_shoot => {
            m.trig_shoot = false;
            A_ATTACK
        }
        A_TURN => {
            // turn_cr cambia _direction y el evento Offset corrige el pivote: +47 hacia la izquierda
            m.dir = -m.dir;
            m.x += if m.dir < 0 { 47.0 } else { -47.0 };
            A_IDLE
        }
        s => s,
    };
}

/// ShootPickaxe: hacia los pies del jugador, 650 px.
fn throw(m: &mut Miner, i: usize, picks: &mut [Pick; PICKS], feet: (f32, f32)) {
    let from = (m.x + ROOT.0 * m.sx(), m.y + ROOT.1);
    let (dx, dy) = (feet.0 - from.0, feet.1 - from.1);
    let len = sqrtf(dx * dx + dy * dy).max(1e-5);
    let to = (from.0 + dx / len * DISTANCE, from.1 + dy / len * DISTANCE);
    m.thrown = true;
    if let Some(p) = picks.iter_mut().find(|p| !p.active) {
        *p = Pick {
            active: true,
            owner: i as u8,
            leg: 0,
            x: from.0,
            y: from.1,
            t: 0.0,
            from,
            to,
            back: (m.x + CATCH.0 * m.sx(), m.y + CATCH.1),
            rot: atan2f(dy, dx).to_degrees(),
        };
    }
}

/// throw_pickaxe_cr (WaitForFixedUpdate).
pub fn pick_fixed(p: &mut Pick, dt: f32) {
    let time = DISTANCE / SHOOT_SPEED;
    if p.leg == 0 {
        if p.t < time {
            p.t += dt;
            let v = ease_out_sine(0.0, 1.0, p.t / time);
            (p.x, p.y) = (lerp(p.from.0, p.to.0, v), lerp(p.from.1, p.to.1, v));
        } else {
            // `yield return wait` de mas en el extremo
            (p.x, p.y) = p.to;
            p.t = 0.0;
            p.leg = 1;
        }
        return;
    }
    if p.owner == 255 {
        let a = p.rot.to_radians();
        p.x -= cosf(a) * SHOOT_SPEED * dt;
        p.y -= sinf(a) * SHOOT_SPEED * dt;
        let (dx, dy) = (p.x - p.from.0, p.y - p.from.1);
        if dx * dx + dy * dy >= 3000.0 * 3000.0 {
            p.active = false; // AbstractProjectile.DestroyDistance
        }
    } else if p.t < time {
        p.t += dt;
        let v = ease_in_sine(0.0, 1.0, p.t / time);
        (p.x, p.y) = (lerp(p.to.0, p.back.0, v), lerp(p.to.1, p.back.1, v));
    } else {
        p.active = false;
    }
}

/// Die(): StopAllCoroutines, suelta la cuerda si aun colgaba y el spawner espera deathDelayTime.
pub fn die(m: &mut Miner, i: usize, picks: &mut [Pick; PICKS], rng: &mut u32) {
    let hung = matches!(m.phase, P_DESCEND | P_HANG | P_DROP);
    if hung {
        rope_free(m, if m.phase == P_DROP { MINERS[i].y - DESCEND } else { m.y });
    }
    for p in picks.iter_mut().filter(|p| p.active && p.owner as usize == i) {
        p.owner = 255;
    }
    m.phase = P_WAIT;
    m.wait = Delay::new(rnd(rng, MINERS[i].death));
}

/// MinerRope: colgada va con el minero; al soltarse (salto) se queda a esa altura y pull_up_rope_cr la sube hasta
/// startPos.y + 400 (Steam 233333: y fija de f24 a f42). Tercer valor: localScale.x.
pub fn rope(m: &Miner, i: usize) -> Option<(f32, f32, f32)> {
    let top = MINERS[i].y - DESCEND;
    if m.alive() && matches!(m.phase, P_DESCEND | P_HANG | P_DROP) {
        return Some((m.x + 14.0 * m.sx(), if m.phase == P_DROP { top } else { m.y } + ROPE_Y, m.sx()));
    }
    if m.rope_t < 0.0 {
        return None;
    }
    let y0 = m.rope_y + ROPE_Y;
    Some((m.rope_x, lerp(y0, MINERS[i].y + 400.0, m.rope_t / ROPE_TIME), m.rope_sx))
}
