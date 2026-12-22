//! Proyectiles del avion (peashot, EX, bomba, explosion y bomba EX) y super contra los blancos de Wally.
//! Es el de `blimp` con otra lista de blancos (ver BITACORA: candidato a subir a LevelKit).
// sin usar fuera de tests hasta conectar `player/`, `weapons/`, `combat.rs` y `update.rs` (BITACORA_IA.md)
#![allow(dead_code)]
use super::hits::{ID_END, Probe};
use super::*;
use crate::plane::SCREEN_BOUNDS;
use crate::plane::peashot::*;
use crate::plane::projectiles::*;
use crate::plane::sfx::*;

/// Dano del parry con el amuleto Whetstone en avion.
const WHETSTONE_DAMAGE: f32 = 16.0;

/// Dano al blanco `id`. `meter`: el proyectil da barra (`OnDealDamage`); `charm`: aplica el amuleto.
fn damage(state: &mut GameState, id: u8, dmg: f32, meter: bool, charm: bool) {
    let applied = if charm { dmg * crate::weapons::loadout::charm_damage_mult(state) } else { dmg };
    game(state).target = id;
    apply_damage(state, applied);
    if meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
}

pub fn try_whetstone(state: &mut GameState) -> bool {
    let (x, y, ..) = game_ref(state).plane.hurtbox();
    let Some(id) = game_ref(state).first_hit(Probe::Circle(x, y, crate::plane::PARRY_RADIUS)) else { return false };
    damage(state, id, WHETSTONE_DAMAGE, false, false);
    true
}

/// `DestroyedAfterLeavingScreen`: se borra al salir (con margen de 150) despues de haberse visto.
fn gone(state: &GameState, x: f32, y: f32, meta: &mut PeaMeta) -> bool {
    let inside = (x - state.shake_x).abs() <= SCREEN_BOUNDS.right + 150.0
        && (y - state.shake_y).abs() <= SCREEN_BOUNDS.ceiling + 150.0;
    if inside {
        meta.variant |= PEA_SEEN;
    }
    !inside && meta.variant & PEA_SEEN != 0
}

fn update_peas(state: &mut GameState, dt: f32, can: bool) {
    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        state.bullets[i].y += state.bullets[i].vy * dt;
        let (bx, by) = (state.bullets[i].x, state.bullets[i].y);
        let mut meta = game_ref(state).arsenal.pea[i];
        let (probe, dmg) = if meta.shrunk {
            let (ox, oy, r) = SHRUNK_CIRCLE;
            (Probe::Circle(bx + ox, by + oy, r), DAMAGE * SHRUNK_DAMAGE_MULT)
        } else {
            let (ox, oy, hw, hh) = BASIC_BOX;
            (Probe::Box(bx + ox, by + oy, hw, hh), DAMAGE)
        };
        if let Some(id) = game_ref(state).first_hit(probe).filter(|_| can) {
            state.bullets[i].active = false;
            damage(state, id, dmg, true, true);
            game(state).psfx |= PSFX_SHOOT_HIT;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            continue;
        }
        if (bx - meta.start_x).abs() >= meta.destroy_distance as f32 {
            state.bullets[i].active = false;
            if meta.shrunk {
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            }
            continue;
        }
        state.bullets[i].active = !gone(state, bx, by, &mut meta);
        game(state).arsenal.pea[i] = meta;
    }
}

fn on_camera(x: f32, y: f32) -> bool {
    x.abs() <= SCREEN_BOUNDS.right && y.abs() <= SCREEN_BOUNDS.ceiling
}

/// `PlaneWeaponBombExProjectile.FindTarget`: el blanco en pantalla mas cercano.
fn find_target(g: &WallyState, aim: (f32, f32)) -> Option<u8> {
    let mut best: Option<(f32, u8)> = None;
    for id in 0..ID_END {
        if let Some((x, y)) = g.target_center(id).filter(|c| on_camera(c.0, c.1)) {
            let d = (aim.0 - x) * (aim.0 - x) + (aim.1 - y) * (aim.1 - y);
            if best.is_none_or(|(bd, _)| d < bd) {
                best = Some((d, id));
            }
        }
    }
    best.map(|(_, id)| id)
}

/// Lo que `weapons::update_player_bullets` debe llamar en este nivel: mueve, golpea y borra.
pub fn update(state: &mut GameState, dt: f32) {
    let can = state.hp > 0 && !state.level_won;
    update_peas(state, dt, can);
    let mut ars = game_ref(state).arsenal;
    // Explosiones antes que bombas: la creada en este cuadro entra en contacto el siguiente.
    for k in 0..MAX_BOOMS {
        let b = ars.booms[k];
        if !b.active {
            continue;
        }
        if can && b.collider_on() {
            let blast = Probe::Circle(b.x, b.y, BOOM_RADIUS * BOMB_SIZE_EXPLOSION);
            for id in 0..ID_END {
                if ars.booms[k].hit & (1u64 << id) == 0 && game_ref(state).target_touches(id, blast) {
                    ars.booms[k].hit |= 1u64 << id;
                    damage(state, id, BOMB_DAMAGE, false, true);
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
        let probe = Probe::Box(e.x + ox, e.y + oy, hw, hh);
        for id in 0..ID_END {
            if game_ref(state).target_touches(id, probe)
                && ars.ex[k].timers.try_hit(id, crate::plane::projectiles::EX_DAMAGE_RATE)
            {
                damage(state, id, crate::plane::peashot::EX_DAMAGE, false, true);
                ars.ex[k].on_deal_damage();
                game(state).psfx |= PSFX_EX_CHOMP;
            }
        }
    }
    for k in 0..MAX_BOMBS {
        if !ars.bombs[k].active {
            continue;
        }
        ars.bombs[k].step(dt);
        let b = ars.bombs[k];
        let probe = Probe::Box(b.x, b.y, BOMB_BOX.0, BOMB_BOX.1);
        if let Some(id) = game_ref(state).first_hit(probe).filter(|_| can) {
            damage(state, id, BOMB_DAMAGE, true, true);
            ars.bombs[k].active = false;
            ars.add_boom(b.x, b.y);
        } else if b.y < SCREEN_BOUNDS.ground - 160.0 || b.x.abs() > SCREEN_BOUNDS.right + 160.0 {
            ars.bombs[k].active = false;
        }
    }
    for k in 0..MAX_BEX {
        if !ars.bex[k].active {
            continue;
        }
        let g = game_ref(state);
        if ars.bex[k].needs_target {
            ars.bex[k].needs_target = false;
            ars.bex[k].target = find_target(g, ars.bex[k].aim_point());
        }
        let tpos = ars.bex[k].target.and_then(|id| g.target_center(id));
        ars.bex[k].step(tpos, dt);
        if !can || !ars.bex[k].active {
            continue;
        }
        let (x, y, hw, hh, a) = ars.bex[k].obb();
        if let Some(id) = game_ref(state).first_hit(Probe::Obb(x, y, hw, hh, a)) {
            damage(state, id, BEX_DAMAGE, false, true);
            ars.bex[k].active = false;
        }
    }
    game(state).arsenal = ars;
}

/// `PlaneSuperBomb`: la explosion dana a cada blanco que toca, cada uno con su temporizador.
pub fn super_hits(state: &mut GameState) {
    if state.hp <= 0 || state.level_won {
        return;
    }
    let Some((x, y, r)) = game_ref(state).plane.sup.collider() else { return };
    use crate::plane::super_bomb::{DAMAGE as SUPER_DAMAGE, DAMAGE_RATE as SUPER_RATE};
    for id in 0..ID_END {
        if game_ref(state).target_touches(id, Probe::Circle(x, y, r))
            && game(state).plane.sup.timers.try_hit(id, SUPER_RATE)
        {
            damage(state, id, SUPER_DAMAGE, false, false);
            if id == 0 {
                game(state).plane.sup.boss_hits += 1;
            }
        }
    }
}
