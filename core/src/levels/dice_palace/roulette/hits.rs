//! Lo que recibe balas, lo que se parrea y lo que lastima.
use super::*;

/// Cuadros que dura en Steam la pausa de un parry. Las corrutinas no se paran: la velocidad de la ruleta cambia 12 veces entre
/// f787 y f799, con once cuadros en pausa.
const PARRY_PAUSE: usize = 11;

/// `BoxCollider2D` de la ruleta en `x`.
pub(super) fn body(x: f32) -> (f32, f32, f32, f32) {
    (x + 61.45, -31.7, 89.185, 230.0)
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    let (bx, by, hw, hh) = body(g.wheel.x);
    !g.life.dead && circle_box(x, y, r, bx, by, hw, hh)
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(_: &GameState) -> bool {
    true
}

/// `OnDamageTaken`: muere con cero o menos, en el mismo golpe.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    if g.life.hit(state, dmg) == DamageOutcome::Knockout {
        state.sfx_flags |= SFX_BOSS_EXPLO;
        g.wheel.die();
        g.cue(Cue::Death);
    } else if crate::weapons::loadout::ws_ref(state).super_state == 2 {
        g.wheel.freeze();
    }
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let mut g = *game(state);
    let Some(i) = g.chip_near(state.x, player_cy) else { return false };
    switch_parry(state, platforms::PLACES[i].0, platforms::Y);
    for _ in 0..PARRY_PAUSE {
        g.think(&mut state.rng, &mut state.vfx_rng, 0.0);
    }
    g.chips[i].flip(g.props().open);
    *game(state) = g;
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    let (bx, by, bw, bh) = body(g.wheel.was_x);
    !g.life.dead
        && (box_box(bx, by, bw, bh, px, py, hw, hh)
            || g.marbles
                .active()
                .iter()
                .filter_map(marbles::Marble::center)
                .any(|(x, y)| circle_box(x, y, marbles::RADIUS, px, py, hw, hh)))
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.ground(FLOOR);
    for (chip, (x, _)) in g.chips.iter().zip(platforms::PLACES) {
        if chip.armed {
            out.parry_circle(x, platforms::Y, platforms::RADIUS);
        }
        if let Some((hw, hh)) = chip.half() {
            out.platform(x, platforms::Y + hh, hw, 2.0 * hh);
        }
    }
    if g.life.dead {
        return;
    }
    out.target(body(g.wheel.x));
    out.hurt(body(g.wheel.was_x));
    for (x, y) in g.marbles.active().iter().filter_map(marbles::Marble::center) {
        out.hurt_circle(x, y, marbles::RADIUS);
    }
}
