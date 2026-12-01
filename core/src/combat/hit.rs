// Golpe al jugador y pre-paso de parry (LevelPlayerDamageReceiver / LevelPlayerParryController)
// Extraido de combat.rs (sin cambios de logica).
use super::*;

pub(super) fn circle_intersects_aabb(cx: f32, cy: f32, r: f32, rx: f32, ry: f32, rhw: f32, rhh: f32) -> bool {
    let dx = ((cx - rx).abs() - rhw).max(0.0);
    let dy = ((cy - ry).abs() - rhh).max(0.0);
    dx * dx + dy * dy <= r * r
}

pub(super) fn mini_carrot_hits_player(eb: &EnemyBullet, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let speed = sqrtf(eb.vx * eb.vx + eb.vy * eb.vy);
    let (fx, fy) = if speed > 1.0 { (eb.vx / speed, eb.vy / speed) } else { (0.0, -1.0) };
    let cx = eb.x + 15.0 * fx;
    let cy = eb.y + 15.0 * fy;
    let dx = px - cx;
    let dy = py - cy;

    let obb_hw_on_x = 50.0 * fx.abs() + 25.0 * fy.abs();
    let obb_hh_on_y = 50.0 * fy.abs() + 25.0 * fx.abs();
    if dx.abs() >= (phw + obb_hw_on_x) || dy.abs() >= (phh + obb_hh_on_y) {
        return false;
    }

    let proj_f = (dx * fx + dy * fy).abs();
    let proj_r = (dx * -fy + dy * fx).abs();
    let p_on_f = phw * fx.abs() + phh * fy.abs();
    let p_on_r = phw * fy.abs() + phh * fx.abs();
    proj_f < (50.0 + p_on_f) && proj_r < (25.0 + p_on_r)
}

pub(crate) fn apply_player_hit(state: &mut GameState, hit_dir: i8) {
    state.sfx_flags |= SFX_HIT | SFX_DAMAGE_CRACK;
    state.hp -= 1;
    state.hit_dir = hit_dir;
    state.dash_timer = 0.0;
    state.ducking = false;
    state.locked = false;
    state.is_shooting = false;
    state.parry_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.grounded = false;
    // OnDamageTaken no toca jumpManager: un salto en Hold sigue en Hold y, al acabar el damageStun,
    // HandleJumping aplica jumpPower una vez mas antes de pasar a Used (Steam 155128: golpe en 1113,
    // sube 18.72 en 1132 sin pulsar salto).
    state.y_norm = HIT_JUMP_POWER;
    crate::vfx::trigger_shake(state, 20.0, 0.60);

    if state.hp > 0 {
        state.invuln_timer = INVINCIBLE_TIME;
        state.hit_stun_timer = HIT_STUN_TIME;
    } else {
        state.invuln_timer = 0.0;
        state.hit_stun_timer = 0.0;
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.anim_id = 41; // ANIM_PLAYER_GHOST
        state.anim_time = 0.0;
        state.death_timer = 0.0;
        if state.level_id == LEVEL_DEVIL {
            let dmg_dealt = (crate::levels::devil::DEVIL_NORMAL_HP - state.enemy.hp).max(0.0);
            state.death_progress = (dmg_dealt / crate::levels::devil::DEVIL_NORMAL_HP).clamp(0.0, 1.0);
            state.death_secret = false;
        } else if let Some(h) = crate::levels::hooks(state.level_id) {
            state.death_progress = (h.death_progress)(state);
            state.death_secret = false;
        } else if state.level_id == LEVEL_SLIME {
            let max_hp = state.enemy.max_hp.max(1.0); // depende de la dificultad (1000/1200/1400)
            let dmg_dealt = (max_hp - state.enemy.hp).max(0.0);
            state.death_progress = (dmg_dealt / max_hp).clamp(0.0, 1.0);
            state.death_secret = false;
        } else {
            // VeggiesLevel.cs: la linea de tiempo suma Papa(360) + Cebolla(400) + Zanahoria(475) = 1235
            // OnionHappyLeave(): al activar el secreto suma los 400 HP de la Cebolla inmediatamente
            let dmg_dealt = match state.enemy.phase {
                0 => 360.0 - state.enemy.hp,
                1 if state.enemy.anim_id == 7 => 360.0 + 400.0,
                1 => 360.0 + (400.0 - state.enemy.hp),
                _ => 360.0 + 400.0 + (475.0 - state.enemy.hp),
            };
            state.death_progress = (dmg_dealt / 1235.0).clamp(0.0, 1.0);
            state.death_secret = state.veggies.radish.active
                || state.veggies.radish.dead
                || (state.enemy.phase == 1 && state.enemy.anim_id == 7);
        }
    }
}

pub(super) fn check_parry_prepass(state: &mut GameState, player_cy: f32) -> bool {
    if state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }
    for i in 0..MAX_ENEMY_BULLETS {
        let eb = state.enemy_bullets[i];
        if !eb.active || !eb.parryable || eb.kind == 4 {
            continue;
        }
        let (parry_cx, parry_cy, parry_eb_r) = match eb.kind {
            0 => (eb.x, eb.y, 50.0),
            1 => (eb.x, eb.y - 13.0, 20.0),
            _ => (eb.x, eb.y, 24.0),
        };
        let pdx = parry_cx - state.x;
        let pdy = parry_cy - player_cy;
        let parry_reach = PARRY_RADIUS + parry_eb_r;
        if (pdx * pdx + pdy * pdy) <= (parry_reach * parry_reach) {
            state.sfx_flags |= SFX_PARRY;
            if eb.kind == 0 {
                // VeggiesLevelSpit.Die(): la lombriz rosa explota al morir
                state.sfx_flags |= SFX_WORM_EXPLODE;
            }
            state.enemy_bullets[i].active = false;
            state.parry_timer = 0.0;
            state.parry_ready = true;
            state.parries_count = state.parries_count.saturating_add(1);
            state.grounded = false;
            state.jump_holding = false;
            state.y_norm = PARRY_POWER;
            state.hitstop_timer = HITSTOP_TIME;
            state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
            if state.super_meter >= SUPER_METER_MAX {
                state.sfx_flags |= SFX_PARRY_FULL;
            } else {
                state.sfx_flags |= SFX_PARRY_POWER;
            }
            crate::vfx::spawn_vfx(state, VFX_PARRY, 0, parry_cx, parry_cy, 0.0, 0.0, 0.0, 0.0, 1);
            return true;
        }
    }
    false
}
