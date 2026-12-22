//! Proyectiles del avion (peashot, EX, bomba, explosion, bomba EX y super) contra los receptores de Djimmi.
//! Misma logica que `blimp::pweapons`, con la lista de objetivos de `targets`.
use super::hits::Rect;
use super::targets::{self, ID_BOSS, ID_END};
use crate::levels::common::{box_box, circle_box, obb_box};
use crate::plane::peashot::EX_DAMAGE;
use crate::plane::peashot::*;
use crate::plane::projectiles::EX_DAMAGE_RATE;
use crate::plane::projectiles::*;
use crate::types::*;

fn first_in_box(state: &GameState, b: Rect) -> Option<u8> {
    let g = super::game_ref(state);
    (0..ID_END).find(|&id| targets::target(g, id).is_some_and(|t| box_box(t.0, t.1, t.2, t.3, b.0, b.1, b.2, b.3)))
}

fn touches_circle(t: Rect, x: f32, y: f32, r: f32) -> bool {
    circle_box(x, y, r, t.0, t.1, t.2, t.3)
}

/// `meter`: solo fireBasic suma barra (+0.0625 * daño).
fn hit(state: &mut GameState, id: u8, dmg: f32, meter: bool, use_charm: bool) {
    let applied = if use_charm { dmg * crate::weapons::loadout::charm_damage_mult(state) } else { dmg };
    targets::damage(state, id, applied);
    if meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
}

/// Whetstone: 16 de daño al primer receptor dentro del circulo del parry.
pub fn try_whetstone(state: &mut GameState) -> bool {
    let g = super::game_ref(state);
    let (x, y) = (g.plane.motor.x, g.plane.motor.y);
    let id = (0..ID_END)
        .find(|&id| targets::target(g, id).is_some_and(|t| touches_circle(t, x, y, crate::plane::PARRY_RADIUS)));
    if let Some(id) = id {
        hit(state, id, 16.0, false, false);
    }
    id.is_some()
}

fn find_target(state: &GameState, aim: (f32, f32)) -> Option<u8> {
    let g = super::game_ref(state);
    let mut best: Option<(f32, u8)> = None;
    for id in 0..ID_END {
        let Some((x, y, hw, hh)) = targets::target(g, id) else { continue };
        if x.abs() > 640.0 + hw || y.abs() > 360.0 + hh {
            continue;
        }
        let d = (aim.0 - x) * (aim.0 - x) + (aim.1 - y) * (aim.1 - y);
        if best.is_none_or(|(bd, _)| d < bd) {
            best = Some((d, id));
        }
    }
    best.map(|(_, id)| id)
}

/// Un cuadro de todos los proyectiles del avion.
pub fn update(state: &mut GameState, dt: f32) {
    let can = state.hp > 0 && !state.level_won;
    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        let (bx, by) = (state.bullets[i].x, state.bullets[i].y);
        let meta = super::game_ref(state).arsenal.pea[i];
        if can {
            let (b, dmg) = if meta.shrunk {
                let (ox, oy, r) = SHRUNK_CIRCLE;
                ((bx + ox, by + oy, r, r), DAMAGE * SHRUNK_DAMAGE_MULT)
            } else {
                let (ox, oy, hw, hh) = BASIC_BOX;
                ((bx + ox, by + oy, hw, hh), DAMAGE)
            };
            let id = first_in_box(state, b);
            if id.is_some() || targets::solid(super::game_ref(state), b) {
                state.bullets[i].active = false;
                if let Some(id) = id {
                    hit(state, id, dmg, true, true);
                    super::game(state).psfx |= crate::plane::sfx::PSFX_SHOOT_HIT;
                }
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                continue;
            }
        }
        if (bx - meta.start_x).abs() >= meta.destroy_distance as f32 || bx.abs() > 790.0 {
            state.bullets[i].active = false;
        }
    }
    let mut ars = super::game_ref(state).arsenal;
    for k in 0..MAX_BOOMS {
        let b = ars.booms[k];
        if !b.active {
            continue;
        }
        if can && b.collider_on() {
            for id in 0..ID_END {
                let t = targets::target(super::game_ref(state), id);
                let touching = t.is_some_and(|t| touches_circle(t, b.x, b.y, BOOM_RADIUS * BOMB_SIZE_EXPLOSION));
                if touching && ars.booms[k].hit & (1u64 << id) == 0 {
                    ars.booms[k].hit |= 1u64 << id;
                    hit(state, id, BOMB_DAMAGE, false, true);
                }
            }
        }
        ars.booms[k].step(dt);
    }
    for k in 0..MAX_EX {
        if !ars.ex[k].active {
            continue;
        }
        ars.ex[k].step(dt);
        if !can {
            continue;
        }
        let e = ars.ex[k];
        let (ox, oy, hw, hh) = e.collider();
        let (x, y) = (e.x + ox, e.y + oy);
        for id in 0..ID_END {
            let t = targets::target(super::game_ref(state), id);
            let touching = t.is_some_and(|t| box_box(t.0, t.1, t.2, t.3, x, y, hw, hh));
            if touching && ars.ex[k].timers.try_hit(id, EX_DAMAGE_RATE) {
                hit(state, id, EX_DAMAGE, false, true);
                ars.ex[k].on_deal_damage();
                super::game(state).psfx |= crate::plane::sfx::PSFX_EX_CHOMP;
            }
        }
    }
    for k in 0..MAX_BOMBS {
        if !ars.bombs[k].active {
            continue;
        }
        ars.bombs[k].step(dt);
        let b = ars.bombs[k];
        if can && let Some(id) = first_in_box(state, (b.x, b.y, BOMB_BOX.0, BOMB_BOX.1)) {
            hit(state, id, BOMB_DAMAGE, true, true);
            ars.bombs[k].active = false;
            ars.add_boom(b.x, b.y);
        }
    }
    for k in 0..MAX_BEX {
        if !ars.bex[k].active {
            continue;
        }
        if ars.bex[k].needs_target {
            ars.bex[k].needs_target = false;
            ars.bex[k].target = find_target(state, ars.bex[k].aim_point());
        }
        let tpos = ars.bex[k].target.and_then(|id| targets::target(super::game_ref(state), id)).map(|t| (t.0, t.1));
        ars.bex[k].step(tpos, dt);
        if !can || !ars.bex[k].active {
            continue;
        }
        let (x, y, hw, hh, a) = ars.bex[k].obb();
        let g = super::game_ref(state);
        let id = (0..ID_END)
            .find(|&id| targets::target(g, id).is_some_and(|t| obb_box(x, y, hw, hh, a, t.0, t.1, t.2, t.3)));
        if let Some(id) = id {
            hit(state, id, BEX_DAMAGE, false, true);
            ars.bex[k].active = false;
        }
    }
    super::game(state).arsenal = ars;
}

/// PlaneSuperBomb: el circulo de la explosion daña a cada receptor (38 cada 0.25 s), sin sumar barra.
pub fn super_hits(state: &mut GameState) {
    if state.hp <= 0 || state.level_won {
        return;
    }
    let Some((x, y, r)) = super::game_ref(state).plane.sup.collider() else { return };
    use crate::plane::super_bomb::{DAMAGE as SUPER_DAMAGE, DAMAGE_RATE as SUPER_RATE};
    for id in 0..ID_END {
        let t = targets::target(super::game_ref(state), id);
        let touching = t.is_some_and(|t| touches_circle(t, x, y, r));
        if touching && super::game(state).plane.sup.timers.try_hit(id, SUPER_RATE) {
            hit(state, id, SUPER_DAMAGE, false, false);
            if id == ID_BOSS {
                super::game(state).plane.sup.boss_hits += 1;
            }
        }
    }
}
