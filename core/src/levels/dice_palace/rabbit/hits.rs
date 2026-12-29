//! Lo que recibe balas, lo que se parrea y lo que lastima.
use super::cards::CARD_R;
use super::ring::ORB_R;
use super::*;

type Boxed = (f32, f32, f32, f32);

/// `Rabbit`: el cuerpo, con `DamageReceiver`.
pub(super) const BODY: Boxed = (448.3, 75.7, 93.68, 174.5);
/// `Rabbit/Bottom`: la chistera. Frena las balas y lastima, pero no recibe dano.
const HAT: Boxed = (437.39, -208.48, 100.46, 127.695);

impl RabbitState {
    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let boxed = |(x, y, w, h): Boxed| box_box(x, y, w, h, px, py, hw, hh);
        let round = |x: f32, y: f32, r: f32| circle_box(x, y, r, px, py, hw, hh);
        boxed(BODY)
            || boxed(HAT)
            || self.ring.solid && self.ring.orbs().any(|(x, y, _)| round(x, y, ORB_R))
            || self.cards.iter().filter_map(Card::center).any(|(x, y)| round(x, y, CARD_R))
    }

    /// Carta rosa a tiro de un parry con centro en (`px`, `py`).
    pub(super) fn pink_near(&self, px: f32, py: f32) -> Option<usize> {
        self.cards.iter().position(|c| {
            let near = |(x, y): (f32, f32)| circle_box(px, py, PARRY_RADIUS + CARD_R, x, y, 0.0, 0.0);
            c.pink && c.center().is_some_and(near)
        })
    }
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let touches = |(bx, by, hw, hh): Boxed| circle_box(x, y, r, bx, by, hw, hh);
    let g = game(state);
    let (body, hat) = (!g.life.dead && touches(BODY), !g.life.dead && touches(HAT));
    g.blocked = hat && !body;
    body || hat
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    !game_ref(state).blocked
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    if !core::mem::take(&mut g.blocked) && g.life.hit(state, dmg) == DamageOutcome::Knockout {
        g.boss.die();
        g.ring.fling(&mut state.vfx_rng);
        g.cue(Cue::Death);
    }
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let Some(i) = game_ref(state).pink_near(state.x, player_cy) else { return false };
    let card = &mut game(state).cards[i];
    let (x, y) = (card.x, card.y);
    card.stage = cards::Stage::Off;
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
    g.lift.shape(out);
    if g.life.dead {
        return;
    }
    out.target(BODY);
    out.hurt(BODY);
    out.wall(HAT);
    out.hurt(HAT);
    if g.ring.solid {
        g.ring.orbs().for_each(|(x, y, _)| out.hurt_circle(x, y, ORB_R));
    }
    for c in &g.cards {
        let Some((x, y)) = c.center() else { continue };
        out.hurt_circle(x, y, CARD_R);
        if c.pink {
            out.parry_circle(x, y, CARD_R);
        }
    }
}
