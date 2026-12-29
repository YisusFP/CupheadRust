//! Lo que recibe balas, lo que se parrea y lo que lastima.
use super::*;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub(super) enum Target {
    Pair,
    Bird(u8),
}

/// El golpe viene del rayo del super (`DamageSource.Super`).
fn from_super(state: &GameState, dmg: f32) -> bool {
    crate::weapons::loadout::ws_ref(state).super_state == 2 && dmg >= SUPER_BEAM_DAMAGE
}

impl DominoState {
    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let inside = |(bx, by, hw, hh): (f32, f32, f32, f32)| circle_box(x, y, r, bx, by, hw, hh);
        let bird = self.birds.active().iter().position(|b| b.alive() && inside(b.area()));
        if let Some(i) = bird {
            return Some(Target::Bird(i as u8));
        }
        inside(self.pair.area()).then_some(Target::Pair)
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |(x, y, w, h): (f32, f32, f32, f32)| box_box(x, y, w, h, px, py, hw, hh);
        hit(self.pair.area())
            || self.birds.active().iter().any(|b| b.alive() && hit(b.area()))
            || self.balls.active().iter().any(|b| b.hits(px, py, hw, hh))
            || self.floor.hurts(px, py, hw, hh)
    }
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    let hit = if g.life.dead { None } else { g.aim(x, y, r) };
    game(state).target = hit.unwrap_or(Target::Pair);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

/// Todo lo que frena balas tiene su `DamageReceiver`.
pub fn target_damageable(_: &GameState) -> bool {
    true
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    let beam = from_super(state, dmg);
    if beam {
        crate::vfx::trigger_shake(state, 10.0, 0.6);
    }
    match g.target {
        Target::Pair => {
            if g.life.hit(state, dmg) == DamageOutcome::Knockout {
                g.pair.die();
            } else if beam {
                g.pair.freeze();
            }
        }
        Target::Bird(i) => {
            let b = &mut g.birds[i as usize];
            if b.alive() {
                b.hp -= dmg;
                if b.hp <= 0.0 {
                    b.die(true);
                    g.cue(Cue::BirdDeath);
                } else if beam {
                    b.freeze();
                }
            }
        }
    }
    g.target = Target::Pair;
    *game(state) = g;
}

/// Las bolas rosas: al tocarlas se rompen.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (px, mut rng) = (state.x, state.vfx_rng);
    let g = game(state);
    let near = |b: &Ball| b.look == ball::PINK && circle_box(px, player_cy, PARRY_RADIUS + ball::R, b.x, b.y, 0.0, 0.0);
    let Some(i) = g.balls.active().iter().position(near) else { return false };
    let (x, y) = (g.balls[i].x, g.balls[i].y);
    g.balls[i].look = 0;
    g.pop_ball(x, y, &mut rng);
    state.vfx_rng = rng;
    do_parry(state, x, y);
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    !g.life.dead && g.touches_player(px, py, hw, hh)
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.ground(FLOOR);
    if g.life.dead {
        return;
    }
    g.floor.shapes(out);
    let birds = g.birds.active().iter().filter(|b| b.alive()).map(Bird::area);
    for area in birds.chain([g.pair.area()]) {
        out.target(area);
        out.hurt(area);
    }
    for b in g.balls.active().iter().filter(|b| b.look != 0) {
        out.hurt_circle(b.x, b.y, ball::R);
        if b.look == ball::PINK {
            out.parry_circle(b.x, b.y, ball::R);
        }
    }
}
