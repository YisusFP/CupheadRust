//! Arnes Golden Master: comparacion de una fila de la traza contra el estado de Rust.
use super::super::*;
use super::{TraceMeta, TraceRow};

/// `Shrunk` del avion (false fuera de los niveles de avion).
pub(super) fn plane_shrunk(meta: &TraceMeta, state: &GameState) -> bool {
    meta.level_id == LEVEL_BLIMP && crate::levels::blimp::game_ref(state).plane.shrunk()
}

/// Diferencias de la fila contra Rust (x, y, grounded, facing, hp, shrunk, boss_hp, p_box, b_box).
/// `prev_shrunk`: `Shrunk` al terminar la fila anterior (el BoxCollider2D puede ir un tick detras).
pub(super) fn compare(meta: &TraceMeta, state: &GameState, row: &TraceRow, prev_shrunk: bool) -> Vec<String> {
    let mut errs = Vec::new();
    let dx = (state.x - row.x).abs();
    if dx > meta.eps {
        errs.push(format!("x: esperado={} actual={} (diff={dx:.5})", row.x, state.x));
    }
    let dy = (state.y - row.y).abs();
    if dy > meta.eps {
        errs.push(format!("y: esperado={} actual={} (diff={dy:.5})", row.y, state.y));
    }
    if let Some(exp_g) = row.grounded
        && state.grounded != exp_g
    {
        errs.push(format!("grounded: esperado={exp_g} actual={}", state.grounded));
    }
    if meta.check_facing
        && let Some(exp_f) = row.facing
        && exp_f != 0
        && state.facing != exp_f
    {
        errs.push(format!("facing: esperado={exp_f} actual={}", state.facing));
    }
    if let Some(exp_hp) = row.hp
        && state.hp != exp_hp
    {
        errs.push(format!("hp: esperado={exp_hp} actual={}", state.hp));
    }
    if meta.level_id == LEVEL_BLIMP
        && let Some(exp_shrunk) = row.shrunk
    {
        let actual_shrunk = crate::levels::blimp::game_ref(state).plane.shrunk_at_motor();
        if actual_shrunk != exp_shrunk {
            errs.push(format!("shrunk: esperado={exp_shrunk} actual={actual_shrunk}"));
        }
    }
    if meta.check_boss
        && let Some(exp_boss_hp) = row.boss_hp
    {
        let db = (state.enemy.hp - exp_boss_hp).abs();
        if db > meta.eps {
            errs.push(format!("boss_hp: esperado={exp_boss_hp} actual={} (diff={db:.5})", state.enemy.hp));
        }
    }
    let cur_shrunk =
        if meta.level_id == LEVEL_BLIMP { crate::levels::blimp::game_ref(state).plane.shrunk() } else { false };
    if meta.check_hitboxes
        && let Some(exp) = row.p_box
    {
        let (act_en, acx, acy, ahw, ahh) = if meta.level_id == LEVEL_BLIMP {
            let g = crate::levels::blimp::game_ref(state);
            let (cx, cy, hw, hh) = crate::levels::blimp::hits::plane_box(g);
            (!g.plane.status.invulnerable(), cx, cy, hw, hh)
        } else {
            let (cy, hw, hh) = player_combat_box(state);
            (state.invuln_timer <= 0.0, state.x, cy, hw, hh)
        };
        if meta.check_boss && act_en != exp.enabled {
            errs.push(format!("p_box.enabled: esperado={} actual={act_en}", exp.enabled));
        }
        let box_ok = |cx: f32, cy: f32, hw: f32, hh: f32| {
            (cx - exp.cx).abs() <= meta.eps
                && (cy - exp.cy).abs() <= meta.eps
                && (hw - exp.hw).abs() <= meta.eps
                && (hh - exp.hh).abs() <= meta.eps
        };
        // PlanePlayerColliderManager corre en Update(), por lo que antes de que Update alcance a FixedUpdate
        // el BoxCollider2D puede ir 1 tick detras de player.Shrunk en el frame exacto de transicion.
        let prev_ok = meta.level_id == LEVEL_BLIMP && cur_shrunk != prev_shrunk && {
            let pl = &crate::levels::blimp::game_ref(state).plane;
            let (ox, oy, hw, hh) = if prev_shrunk {
                crate::levels::blimp::PLANE_SHRUNK_HITBOX
            } else {
                crate::levels::blimp::PLANE_HITBOX
            };
            box_ok(pl.motor.x + ox, pl.motor.y + oy, hw, hh)
        };
        if !box_ok(acx, acy, ahw, ahh) && !prev_ok {
            errs.push(format!(
                "p_box: esperado=({},{},{},{}) actual=({acx},{acy},{ahw},{ahh})",
                exp.cx, exp.cy, exp.hw, exp.hh
            ));
        }
    }
    if meta.check_hitboxes
        && meta.check_boss
        && meta.level_id == LEVEL_BLIMP
        && let Some(exp_b) = row.b_box
    {
        let act_b = crate::levels::blimp::hits::boss_circle(crate::levels::blimp::game_ref(state))
            .map(|(cx, cy, r)| (cx, cy, r, r));
        match (exp_b, act_b) {
            (None, None) => {}
            (Some((ecx, ecy, ehw, ehh)), Some((acx, acy, ahw, ahh))) => {
                if (acx - ecx).abs() > meta.eps
                    || (acy - ecy).abs() > meta.eps
                    || (ahw - ehw).abs() > meta.eps
                    || (ahh - ehh).abs() > meta.eps
                {
                    errs.push(format!("b_box: esperado=({ecx},{ecy},{ehw},{ehh}) actual=({acx},{acy},{ahw},{ahh})"));
                }
            }
            _ => errs.push(format!("b_box: esperado={exp_b:?} actual={act_b:?}")),
        }
    }
    errs
}

/// Mensaje de divergencia con el input de la fila y el estado del avion.
pub(super) fn divergence(
    name: &str,
    elapsed: f32,
    meta: &TraceMeta,
    state: &GameState,
    row: &TraceRow,
    errs: &[String],
) -> String {
    let extra = if meta.level_id == LEVEL_BLIMP {
        let g = crate::levels::blimp::game_ref(state);
        format!(
            " | meter={:.2} busy={} boss_hp={:.1} moon={} super={:?}",
            state.super_meter,
            g.plane.weapon_busy(),
            g.hp,
            g.moon_started,
            g.plane.sup.phase
        )
    } else if meta.level_id == LEVEL_FROGS {
        let g = crate::levels::frogs::game_ref(state);
        let plats: Vec<String> = g
            .sim
            .morphed
            .bullets
            .iter()
            .filter(|b| b.alive)
            .map(|b| format!("({:.2},{:.2})", b.x, b.y + 35.0))
            .collect();
        format!(
            " | gy={:.2} ride={} m_act={} ph={} md={} plats=[{}]",
            state.ground_y,
            g.ride,
            g.sim.morphed.active,
            g.sim.morphed.phase,
            g.sim.morphed.mode,
            plats.join(",")
        )
    } else {
        String::new()
    };
    let i = &row.input;
    format!(
        "Divergencia Golden Master en '{name}' frame {} (t={elapsed:.4}s{extra})\n  input: move=({},{}) jump=({},{}) dash=({},{}) lock={} shoot={} ex={}\n  {}",
        row.frame,
        i.move_x,
        i.move_y,
        i.jump_pressed,
        i.jump_held,
        i.dash_pressed,
        i.dash_held,
        i.lock_held,
        i.shoot_held,
        i.ex_pressed,
        errs.join("\n  ")
    )
}
