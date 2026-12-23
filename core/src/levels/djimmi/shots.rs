//! Proyectiles sencillos de todas las fases en un solo `Pool<Proj>`; `tag` dice cual es.
use super::consts::*;
use super::fx::FxKind;
use super::state::DjimmiState;
use crate::levels::common::{Motion, Proj};
use crate::levels::proj::{angle_of, rotate};
use crate::math::{atan2f, sinf, sqrtf, wrap_degrees};

pub const T_GEM: u8 = 1;
pub const T_GEM_BIG: u8 = 2;
/// Gatito (MiniCat): persigue `bounces / 10` segundos.
pub const T_MINI: u8 = 3;
pub const T_SKULL: u8 = 4;
/// Bala grande de la marioneta.
pub const T_PUPPET: u8 = 5;
pub const T_SPREAD: u8 = 6;
/// Bala de las bocas del sombrero.
pub const T_CHILD: u8 = 7;
/// Ojo del corazon del sarcofago; `bounces` = 1 el de arriba.
pub const T_HEART: u8 = 8;
pub const T_TINY: u8 = 9;

/// Un proyectil nuevo (`pink` = parreable). `None` si el pool esta lleno.
pub fn add(g: &mut DjimmiState, tag: u8, pink: bool, at: (f32, f32), v: (f32, f32), r: f32) -> Option<usize> {
    let kind = if pink { 2 } else { 1 };
    g.shots.add(Proj { kind, tag, x: at.0, y: at.1, vx: v.0, vy: v.1, r, ttl: 30.0, ..Default::default() })
}

pub fn offscreen(x: f32, y: f32) -> bool {
    x.abs() > 640.0 + OFFSCREEN || y.abs() > 360.0 + OFFSCREEN
}

/// Gira la velocidad una fraccion `MINI_TURN_RATE * dt` del angulo que la separa del jugador.
fn home(s: &mut Proj, player: (f32, f32), dt: f32) {
    let speed = sqrtf(s.vx * s.vx + s.vy * s.vy);
    let now = angle_of(s.vx, s.vy);
    let want = angle_of(player.0 - s.x, player.1 - s.y);
    let diff = wrap_degrees(want - now + 180.0) - 180.0;
    (s.vx, s.vy) = rotate(speed, 0.0, now + diff * (MINI_TURN_RATE * dt).min(1.0));
}

pub fn update(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    let fx = &mut g.fx;
    for s in g.shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
        match s.tag {
            // primero sale del cofre hacia arriba y luego vuela en linea recta
            T_GEM | T_GEM_BIG if s.t * GEM_RISE_SPEED < GEM_RISE => {
                s.t += dt;
                s.y += GEM_RISE_SPEED * dt;
            }
            T_MINI => {
                if s.t < s.bounces as f32 * 0.1 {
                    home(s, player, dt);
                }
                s.step(&Motion::Linear, player, -1000.0, dt);
            }
            T_SPREAD => {
                s.step(&Motion::Linear, player, -1000.0, dt);
                let life = if s.vy > 0.0 { SPREAD_LIFE_UP } else { SPREAD_LIFE_DOWN };
                if s.t > life + 0.001 {
                    fx.add(FxKind::StreamTail, (s.x, s.y), life, atan2f(s.vy, s.vx));
                    s.kind = 0;
                }
            }
            T_HEART => {
                s.t += dt;
                let dir = if s.bounces == 1 { 1.0 } else { -1.0 };
                // moveY_cr: angle += ySpeed * dt; y += sin(angle + loop) * dt * 60 * loop / 2 (loop = 30)
                let angle = dir * p.heart_vy * s.t;
                s.x += s.vx * dt;
                s.y += sinf(angle + 30.0) * dt * 60.0 * (30.0 * dir) * 0.5;
            }
            _ => s.step(&Motion::Linear, player, -1000.0, dt),
        }
        if offscreen(s.x, s.y) || s.t > 30.0 {
            s.kind = 0;
        }
    }
    g.shots.trim();
}
