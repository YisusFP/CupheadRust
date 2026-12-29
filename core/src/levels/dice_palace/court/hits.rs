//! Lo que recibe balas, lo que se parrea y lo que lastima.
use super::*;
use crate::math::{cosf, sinf};

/// `BoxCollider2D` del Rey Dado; solo esta encendido en la pelea final.
pub const BODY: (f32, f32, f32, f32) = (-7.7, 239.4, 113.7, 122.59);

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub(super) enum Target {
    Boss,
    /// El brazo frena las balas, pero no cuenta como golpe (`Untagged`, sin `DamageReceiver`).
    Arm,
}

/// Circulo contra una caja girada.
fn circle_obb((x, y, r): (f32, f32, f32), (cx, cy, hw, hh, a): (f32, f32, f32, f32, f32)) -> bool {
    let (s, c) = (sinf(a), cosf(a));
    let (dx, dy) = (x - cx, y - cy);
    circle_box(dx * c + dy * s, dy * c - dx * s, r, 0.0, 0.0, hw, hh)
}

impl CourtState {
    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        if !self.battle || self.life.dead {
            return None;
        }
        let (bx, by, hw, hh) = BODY;
        if circle_box(x, y, r, bx, by, hw, hh) {
            return Some(Target::Boss);
        }
        self.king.arm().filter(|arm| circle_obb((x, y, r), *arm)).map(|_| Target::Arm)
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let arm = self.king.arm().filter(|_| !self.life.dead);
        arm.is_some_and(|(x, y, w, h, a)| obb_box(x, y, w, h, a, px, py, hw, hh))
            || self.cards.active().iter().filter(|c| c.kind != 0).any(|c| {
                let (x, y, w, h) = c.area();
                box_box(x, y, w, h, px, py, hw, hh)
            })
    }
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let hit = game_ref(state).aim(x, y, r);
    game(state).target = hit.unwrap_or(Target::Boss);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    !state.level_won && g.battle && !g.life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    game_ref(state).target == Target::Boss
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    if !g.battle {
        return;
    }
    g.target = Target::Boss;
    if g.life.hit(state, dmg) == DamageOutcome::Knockout {
        state.sfx_flags |= SFX_BOSS_EXPLO;
        g.king.die();
        g.volley = cards::Volley::OFF;
        g.cue(Cue::Death);
    }
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let px = state.x;
    let g = game(state);
    let (x, y) = (g.die.x, g.die.y);
    if g.die.on && circle_box(px, player_cy, PARRY_RADIUS, x, y, die::HALF.0, die::HALF.1) {
        g.die.parry();
        switch_parry(state, x, y);
        return true;
    }
    let Some((x, y)) = g.parry_card(px, player_cy) else { return false };
    do_quarter_parry(state, x, y);
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    game_ref(state).touches_player(px, py, hw, hh)
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.ground(FLOOR);
    if g.die.on {
        out.parry((g.die.x, g.die.y, die::HALF.0, die::HALF.1));
    }
    if g.battle && !g.life.dead {
        out.target(BODY);
        if let Some((x, y, hw, hh, a)) = g.king.arm() {
            out.wall_tilted((x, y, hw, hh), a);
            out.hurt_tilted((x, y, hw, hh), a);
        }
    }
    for c in g.cards.active().iter().filter(|c| c.kind != 0) {
        out.hurt(c.area());
        if c.pink() {
            out.parry(c.area());
        }
    }
}
