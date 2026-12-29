//! Lo que recibe balas y lo que lastima. El cuerpo del jefe no lastima (no tiene `DamageDealer`), las bolas no frenan balas y no
//! hay nada que parrear.
use super::*;

/// `CircleCollider2D` del jefe: centro y radio.
pub(super) const BODY: (f32, f32, f32) = (AT.0 - 3.5, AT.1 + 26.7, 158.6);
/// Desplazamiento del collider de la bala, que gira con ella.
const SHOT_OFFSET: (f32, f32) = (0.55, 2.7);

/// Centro del collider de una bala.
pub(super) fn shot_center(p: &Proj) -> (f32, f32) {
    let (c, s) = (p.vx / props::SHOOT_SPEED, p.vy / props::SHOOT_SPEED);
    let (ox, oy) = SHOT_OFFSET;
    (p.x + ox * c - oy * s, p.y + ox * s + oy * c)
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let (bx, by, br) = BODY;
    !game_ref(state).life.dead && circle_box(x, y, r + br, bx, by, 0.0, 0.0)
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(_: &GameState) -> bool {
    true
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    if g.life.hit(state, dmg) == DamageOutcome::Knockout {
        // `OnDeath`: se apagan sus corrutinas y su collider, y las bolas salen volando
        g.mango.die();
        g.cue(Cue::Death);
        for b in g.balls.active_mut().iter_mut().filter(|b| b.on) {
            b.fling(rand_int(&mut state.rng, 0, 360));
        }
    }
    *game(state) = g;
}

/// `shootString` nunca trae `P`.
pub fn try_parry(_: &mut GameState, _: f32) -> bool {
    false
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    let ball = |b: &Ball| b.solid() && box_box(b.x, b.y, balls::HALF, balls::HALF, px, py, hw, hh);
    let shot = |p: &Proj| {
        let (x, y) = shot_center(p);
        p.kind != 0 && circle_box(x, y, p.r, px, py, hw, hh)
    };
    !g.life.dead && (g.balls.active().iter().any(ball) || g.shots.active().iter().any(shot))
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.ground(FLOOR);
    if g.life.dead {
        return;
    }
    out.target_circle(BODY.0, BODY.1, BODY.2);
    for b in g.balls.active().iter().filter(|b| b.solid()) {
        out.hurt((b.x, b.y, balls::HALF, balls::HALF));
    }
    for p in g.shots.active().iter().filter(|p| p.kind != 0) {
        let (x, y) = shot_center(p);
        out.hurt_circle(x, y, p.r);
    }
}
