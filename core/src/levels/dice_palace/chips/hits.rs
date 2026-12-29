//! Lo que recibe balas y lo que lastima. Nada se parrea.
use super::*;
use crate::math::{cosf, sinf};

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub(super) enum Target {
    /// La cabeza (`DamageReceiverChild`): la unica que recibe dano.
    Head,
    /// Las otras siete: frenan las balas sin contar como golpe (`Untagged`; en Steam 20261222_000321, desde f17).
    Chip,
}

/// `BoxCollider2D` de cada ficha: desplazamiento y semiejes. Siempre encendidos, tambien con la pila cerrada.
pub(super) const BOXES: [(f32, f32, f32, f32); stack::N] = [
    (-13.0, -86.0, 78.655, 79.2),
    (-2.1, 2.5, 78.655, 16.35),
    (-2.1, 2.5, 78.655, 16.35),
    (-2.1, 2.5, 78.655, 16.35),
    (-2.1, 2.5, 78.655, 16.35),
    (3.2, 2.5, 78.655, 16.35),
    (11.07, 2.5, 78.655, 16.35),
    (11.88, 2.5, 78.655, 16.35),
];

/// Caja girada: centro, semiejes y giro en radianes.
pub(super) type Tilted = (f32, f32, f32, f32, f32);

fn circle_obb((x, y, r): (f32, f32, f32), (cx, cy, hw, hh, a): Tilted) -> bool {
    let (s, c) = (sinf(a), cosf(a));
    let (dx, dy) = (x - cx, y - cy);
    circle_box(dx * c + dy * s, dy * c - dx * s, r, 0.0, 0.0, hw, hh)
}

impl ChipsState {
    /// Collider de la ficha `i`; gira alrededor del `transform`, no de su centro.
    pub(super) fn body(&self, i: usize) -> Tilted {
        let c = &self.stack.chips[i];
        let (mut ox, oy, hw, hh) = BOXES[i];
        if i == 0 && self.life.dead && self.flipped {
            ox = -ox; // `Death` copia en la cabeza el volteo de `mainLayer`
        }
        let a = c.turn * (core::f32::consts::PI / 180.0);
        let (sn, cs) = (sinf(a), cosf(a));
        (c.x + ox * cs - oy * sn, c.y + ox * sn + oy * cs, hw, hh, a)
    }

    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let i = (0..stack::N).find(|&i| circle_obb((x, y, r), self.body(i)))?;
        Some(if i == 0 { Target::Head } else { Target::Chip })
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        (0..stack::N).any(|i| {
            let (x, y, w, h, a) = self.body(i);
            obb_box(x, y, w, h, a, px, py, hw, hh)
        })
    }
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    let hit = if g.life.dead { None } else { g.aim(x, y, r) };
    game(state).target = hit.unwrap_or(Target::Head);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    game_ref(state).target == Target::Head
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    // `DamageSource.Super`: el unico dano de 14,5 mientras el rayo esta fuera
    let beam = dmg == SUPER_BEAM_DAMAGE && crate::weapons::loadout::ws_ref(state).super_state == 2;
    let mut g = *game(state);
    if beam && !g.life.dead {
        g.held = wait_frames(HIT_PAUSE) as u8 + 1;
        crate::vfx::trigger_shake(state, 10.0, 0.6);
    }
    if g.life.hit(state, dmg) == DamageOutcome::Knockout {
        state.sfx_flags |= SFX_BOSS_EXPLO;
        g.fall_apart(&mut state.rng);
    }
    g.target = Target::Head;
    *game(state) = g;
}

/// No hay nada rosa.
pub fn try_parry(_: &mut GameState, _: f32) -> bool {
    false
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
    for i in 0..stack::N {
        let (x, y, hw, hh, a) = g.body(i);
        if i == 0 { out.target_tilted((x, y, hw, hh), a) } else { out.wall_tilted((x, y, hw, hh), a) }
        out.hurt_tilted((x, y, hw, hh), a);
    }
}
