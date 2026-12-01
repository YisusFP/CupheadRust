// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub(super) fn mini_carrot_hurtbox_hit(bx: f32, by: f32, rad: f32, eb: &EnemyBullet) -> bool {
    let speed = sqrtf(eb.vx * eb.vx + eb.vy * eb.vy);
    let (fx, fy) = if speed > 1.0 { (eb.vx / speed, eb.vy / speed) } else { (0.0, -1.0) };
    let dx = bx - eb.x;
    let dy = by - eb.y;
    let proj_f = (dx * fx + dy * fy).abs();
    let proj_r = (dx * -fy + dy * fx).abs();
    // Circle vs rotated OBB (CarrotHitbox 150x70 -> half-extents 75x35)
    let cf = (proj_f - 75.0).max(0.0);
    let cr = (proj_r - 35.0).max(0.0);
    cf * cf + cr * cr <= rad * rad
}

pub(super) fn enemy_hit_circle(cx: f32, cy: f32, rad: f32, state: &mut GameState) -> bool {
    if let Some(h) = crate::levels::hooks(state.level_id) {
        return (h.circle_hits)(state, cx, cy, rad);
    }
    if state.level_id == LEVEL_DEVIL {
        return crate::levels::devil::devil_boss_hit_circle(cx, cy, rad, state);
    }
    if state.level_id == LEVEL_SLIME {
        return crate::levels::slime::circle_hits(state, cx, cy, rad);
    }
    let enemy = &state.enemy;
    let (ex, ey, ehw, ehh) = boss_hurtbox(enemy);
    if enemy.phase != 0 {
        let dx = cx - ex;
        let dy = cy - ey;
        let r = ehw + rad;
        dx * dx + dy * dy < r * r
    } else {
        (cx - ex).abs() < (ehw + rad) && (cy - ey).abs() < (ehh + rad)
    }
}

pub(super) fn boss_hitbox_active(state: &GameState) -> bool {
    if state.level_id == LEVEL_DEVIL {
        return crate::levels::devil::devil_boss_vuln(state);
    }
    if let Some(h) = crate::levels::hooks(state.level_id) {
        return (h.vulnerable)(state);
    }
    if state.level_id == LEVEL_SLIME {
        return crate::levels::slime::vulnerable(state);
    }
    if !state.enemy.alive || state.enemy.anim_id == 5 {
        return false;
    }
    if state.enemy.phase == 0
        && ((state.intro_state == INTRO_STATE_BATTLE && state.intro_timer < INTRO_POTATO_SPAWN)
            || (state.enemy.anim_id == 4 && state.enemy.anim_time < 0.875))
    {
        return false;
    }
    // anim_level_veggies_onion_in (<0.9167s) y bashful_exit (anim_id==7): CircleCollider2D desactivado
    if state.enemy.phase == 1
        && (state.enemy.anim_id == 7 || (state.enemy.anim_id == 4 && state.enemy.anim_time < 0.9166667))
    {
        return false;
    }
    // VeggiesLevelCarrot.cs desactiva Collider2D en Start() hasta OnInAnimComplete() @ 0.9583s
    if state.enemy.phase == 2 && state.enemy.anim_id == 4 && state.enemy.anim_time < 0.9583333 {
        return false;
    }
    true
}

pub(super) fn damage_boss(state: &mut GameState, dmg: f32, gain_meter: bool) -> bool {
    if !boss_hitbox_active(state) {
        return false;
    }
    // Aunque no pierda HP todavia (SPAWN antes de LevelInitWithGroup o Intro de Papa/Cebolla),
    // el Collider2D + HitFlash siguen activos y las balas parpadean en blanco.
    state.enemy.hit_flash = 0.125;
    if gain_meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
    if state.level_id == LEVEL_DEVIL {
        if state.intro_state != INTRO_STATE_FIGHT {
            return true;
        }
        crate::levels::devil::apply_devil_boss_damage(state, dmg);
        return true;
    }
    if let Some(h) = crate::levels::hooks(state.level_id) {
        (h.apply_damage)(state, dmg);
        return true;
    }
    if state.level_id == LEVEL_SLIME {
        // El DamageReceiver de Goopy esta activo desde el inicio de la pelea (incluso
        // durante su animacion de saludo), como en SlimeLevelSlime.cs.
        if state.intro_state == INTRO_STATE_BATTLE {
            return true;
        }
        crate::levels::slime::apply_damage(state, dmg);
        return true;
    }
    let carrot_ready = state.enemy.phase == 2 && state.enemy.anim_id == 4 && state.enemy.anim_time >= 0.9583333;
    // VeggiesLevelOnion: LevelInitWithGroup (al crearla, antes del clip In) ya suscribe
    // OnDamageTaken, y el CircleCollider2D se activa a los 0.9167s de anim_level_veggies_onion_in.
    // Desde ahi un tiro durante el resto del In cuenta igual que en In_Idle: el 1.er golpe pone
    // state=Crying + SadStart y los siguientes restan hp (Steam 203456/215518/215619: boss_hp baja
    // de 4 en 4 durante veggie_onion_intro_*). boss_hitbox_active ya filtra el tramo < 0.9167s.
    let onion_in_ready = state.enemy.phase == 1 && state.enemy.anim_id == 4;
    let enemy_vuln = state.intro_state == INTRO_STATE_FIGHT
        && (state.enemy.anim_id != 4 || carrot_ready || onion_in_ready)
        && state.enemy.anim_id != 7;
    if !enemy_vuln {
        return true;
    }
    if state.enemy.phase == 1
        && (state.enemy.anim_id == 0 || state.enemy.anim_id == 3 || state.enemy.anim_id == 4)
        && state.veggies.onion_passive
    {
        // VeggiesLevelOnion.OnDamageTaken: el 1.er tiro solo dispara SadStart (no resta HP). En In
        // y en In_Idle el trigger queda pendiente: In -> In_Idle -> Sad_Start (HasExitTime=1).
        state.veggies.onion_passive = false;
        if state.enemy.anim_id == 3 || state.enemy.anim_id == 4 {
            state.veggies.onion_sad_pending = true;
        } else {
            state.enemy.anim_id = 6;
            state.enemy.anim_time = 0.0;
        }
        return true;
    }
    state.enemy.hp -= dmg;
    if state.enemy.hp <= 0.0 {
        state.enemy.hp = 0.0;
        state.enemy.anim_id = 5;
        state.enemy.anim_time = 0.0;
        // LevelEnd.win_cr espera koAnim (anim_level_win_outro.anim = 1.125s) antes de StartExplosion
        state.enemy_fire_timer = if state.enemy.phase == 2 { 1.125 } else { 0.04 };
        state.enemy.burst_index = 0;
        if state.enemy.phase == 1 {
            state.sfx_flags |= SFX_ONION_DIE;
        } else if state.enemy.phase == 2 {
            state.level_won = true;
            state.is_shooting = false;
            state.sfx_flags |= SFX_KNOCKOUT | SFX_CARROT_DIE;
            state.veggies.carrot_spark_timer = 0.0;
            // Las zanahorias de fondo y los anillos no dependen de OnDeathEvent: siguen (ver
            // carrot::update_after_ko y carrot_minis::level_end_projectiles).
            if state.veggies.radish.active && !state.veggies.radish.dead {
                state.veggies.radish.hp = 0.0;
                state.veggies.radish.dead = true;
                state.veggies.radish.anim_id = 2;
                state.veggies.radish.anim_time = 0.0;
            }
            crate::levels::veggies::carrot_minis::on_knockout(state);
        }
    }
    true
}

pub(super) fn damage_radish(state: &mut GameState, dmg: f32, gain_meter: bool) {
    state.veggies.radish.hp -= dmg;
    state.veggies.radish.hit_flash = 0.125;
    if gain_meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
    // VeggiesLevelOnionHomingHeart.OnDamageTaken: muere con health < 0 (estricto); con 0 exacto
    // sigue vivo (Hard: 260 HP = 65 tiros de 4 -> hace falta uno mas).
    if state.veggies.radish.hp < 0.0 {
        state.veggies.radish.hp = 0.0;
        state.veggies.radish.dead = true;
        state.veggies.radish.anim_id = 2;
        state.veggies.radish.anim_time = 0.0;
        state.sfx_flags |= SFX_RADISH_END;
    }
}
