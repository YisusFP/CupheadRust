//! Lo que recibe balas, lo que se parrea y lo que lastima.
use super::gifts::{SHOE_PINK, shoe_center};
use super::*;
use crate::plane::PARRY_RADIUS;

/// Ids de blanco: el caballo y, despues, el jinete de cada caballito (`Caddy`: frena balas y tiene su propia vida). El
/// caballito no tiene `DamageReceiver`: las balas lo atraviesan.
pub const ID_BOSS: u8 = 0;
const ID_JOCKEY: u8 = 1;
pub const ID_END: u8 = ID_JOCKEY + MAX_RIDERS as u8;

impl HorseState {
    pub(super) fn target_box(&self, id: u8) -> Option<Boxed> {
        match id {
            ID_BOSS => (!self.life.dead).then(|| self.boss.body()),
            _ => self.riders.active().get((id - ID_JOCKEY) as usize)?.jockey(),
        }
    }

    pub(super) fn target_touches(&self, id: u8, p: Probe) -> bool {
        self.target_box(id).is_some_and(|(x, y, hw, hh)| p.hits_box(x, y, hw, hh))
    }

    pub(super) fn damage_target(&mut self, state: &mut GameState, id: u8, dmg: f32) {
        if id != ID_BOSS {
            if let Some(r) = self.riders.active_mut().get_mut((id - ID_JOCKEY) as usize) {
                r.hurt(dmg);
            }
        } else if !self.life.dead {
            self.life.hit(state, dmg);
            if self.life.dead {
                self.boss.die();
                self.cue(Cue::Death);
            }
        }
    }

    /// Algo toca la caja del avion. Nada de esto desaparece al tocarlo.
    pub(super) fn touches_player(&self, (px, py, hw, hh): Boxed) -> bool {
        let hit = |(x, y, w, h): Boxed| box_box(x, y, w, h, px, py, hw, hh);
        self.target_box(ID_BOSS).is_some_and(hit)
            || self.riders.active().iter().any(|r| r.body().is_some_and(hit) || r.jockey().is_some_and(hit))
            || self.gifts.active().iter().filter_map(Gift::area).any(hit)
            || self.shoes.active().iter().filter(|p| p.kind != 0).any(|p| {
                let (x, y) = shoe_center(p);
                circle_box(x, y, p.r, px, py, hw, hh)
            })
    }

    pub(super) fn take_parry(&mut self) -> Option<(f32, f32)> {
        let (px, py, ..) = self.rig.plane.hurtbox();
        let near = |p: &&mut Proj| {
            let (x, y) = shoe_center(p);
            p.kind == SHOE_PINK && circle_box(px, py, PARRY_RADIUS + p.r, x, y, 0.0, 0.0)
        };
        let shoe = self.shoes.active_mut().iter_mut().find(near)?;
        shoe.kind = 0;
        Some((shoe.x, shoe.y))
    }
}

// Enganches de la tabla `LevelHooks` (en la pelea, el dano del avion entra por `plane::fight`).
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    let hit = (0..ID_END).find(|&id| g.target_touches(id, Probe::Circle(x, y, r)));
    g.target = hit.unwrap_or(ID_BOSS);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    vulnerable(state)
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    let id = core::mem::replace(&mut g.target, ID_BOSS);
    g.damage_target(state, id, dmg);
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, _: f32) -> bool {
    game(state).take_parry().is_some()
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    game_ref(state).touches_player((px, py, hw, hh))
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.plane(&g.rig);
    for area in (0..ID_END).filter_map(|id| g.target_box(id)) {
        out.target(area);
        out.hurt(area);
    }
    let gifts = g.gifts.active().iter().filter_map(Gift::area);
    g.riders.active().iter().filter_map(|r| r.body()).chain(gifts).for_each(|area| out.hurt(area));
    for p in g.shoes.active().iter().filter(|p| p.kind != 0) {
        let (x, y) = shoe_center(p);
        out.hurt_circle(x, y, p.r);
        if p.kind == SHOE_PINK {
            out.parry_circle(x, y, p.r);
        }
    }
}
