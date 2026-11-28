use crate::math::sqrtf;
use crate::rng::next_rand;
use crate::types::*;

pub fn explode_mini_carrot(eb: &mut EnemyBullet) {
    eb.kind = 4; // animación de explosión de mini-zanahoria
    eb.vx = 0.0;
    eb.vy = 0.0;
    eb.hp = 0.0;
    eb.death_delay = 0.0;
    eb.anim_time = 0.0;
}

fn mini_carrot_hurtbox_hit(bx: f32, by: f32, rad: f32, eb: &EnemyBullet) -> bool {
    let speed = sqrtf(eb.vx * eb.vx + eb.vy * eb.vy);
    let (fx, fy) = if speed > 1.0 {
        (eb.vx / speed, eb.vy / speed)
    } else {
        (0.0, -1.0)
    };
    let dx = bx - eb.x;
    let dy = by - eb.y;
    let proj_f = (dx * fx + dy * fy).abs();
    let proj_r = (dx * -fy + dy * fx).abs();
    // Circle vs rotated OBB (CarrotHitbox 150x70 -> half-extents 75x35)
    let cf = (proj_f - 75.0).max(0.0);
    let cr = (proj_r - 35.0).max(0.0);
    cf * cf + cr * cr <= rad * rad
}

fn enemy_hit_circle(cx: f32, cy: f32, rad: f32, state: &GameState) -> bool {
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

fn boss_hitbox_active(state: &GameState) -> bool {
    if state.level_id == LEVEL_DEVIL {
        return crate::levels::devil::devil_boss_vuln(state);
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
        && (state.enemy.anim_id == 7
            || (state.enemy.anim_id == 4 && state.enemy.anim_time < 0.9166667))
    {
        return false;
    }
    // VeggiesLevelCarrot.cs desactiva Collider2D en Start() hasta OnInAnimComplete() @ 0.9583s
    if state.enemy.phase == 2 && state.enemy.anim_id == 4 && state.enemy.anim_time < 0.9583333 {
        return false;
    }
    true
}

fn damage_boss(state: &mut GameState, dmg: f32, gain_meter: bool) -> bool {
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
    let enemy_vuln = state.intro_state == INTRO_STATE_FIGHT
        && (state.enemy.anim_id != 4 || carrot_ready)
        && state.enemy.anim_id != 7;
    if !enemy_vuln {
        return true;
    }
    if state.enemy.phase == 1
        && (state.enemy.anim_id == 0 || state.enemy.anim_id == 3)
        && state.veggies.onion_passive
    {
        // VeggiesLevelOnion.cs: el 1.er tiro solo dispara SadStart (no resta HP). Si esta en
        // In_Idle, la transicion espera a que el clip termine (HasExitTime=1 en el Animator).
        state.veggies.onion_passive = false;
        if state.enemy.anim_id == 3 {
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
            for bg in &mut state.veggies.bg_carrots {
                bg.active = false;
            }
            if state.veggies.radish.active && !state.veggies.radish.dead {
                state.veggies.radish.hp = 0.0;
                state.veggies.radish.dead = true;
                state.veggies.radish.anim_id = 2;
                state.veggies.radish.anim_time = 0.0;
            }
            for eb in &mut state.enemy_bullets {
                if !eb.active {
                    continue;
                }
                if eb.kind == 2 {
                    eb.hp = 0.0;
                    eb.death_delay = 0.02 + (next_rand(&mut state.rng) % 481) as f32 * 0.001;
                } else if eb.kind == 3 {
                    eb.active = false;
                }
            }
        }
    }
    true
}

fn damage_radish(state: &mut GameState, dmg: f32, gain_meter: bool) {
    state.veggies.radish.hp -= dmg;
    state.veggies.radish.hit_flash = 0.125;
    if gain_meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
    if state.veggies.radish.hp <= 0.0 {
        state.veggies.radish.hp = 0.0;
        state.veggies.radish.dead = true;
        state.veggies.radish.anim_id = 2;
        state.veggies.radish.anim_time = 0.0;
        state.sfx_flags |= SFX_RADISH_END;
    }
}

pub fn update_player_bullets(state: &mut GameState, dt: f32) {
    let can_damage_enemies = state.hp > 0 && !state.level_won;

    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        state.bullets[i].y += state.bullets[i].vy * dt;
        let bx = state.bullets[i].x;
        let by = state.bullets[i].y;

        if can_damage_enemies && enemy_hit_circle(bx, by, PEASHOT_RADIUS, state) && damage_boss(state, BULLET_DAMAGE, true) {
            state.bullets[i].active = false;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            continue;
        }

        if can_damage_enemies && state.level_id == LEVEL_DEVIL && crate::levels::devil::check_devil_minion_peashot(state, bx, by) {
            state.bullets[i].active = false;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            continue;
        }

        // Hurtbox del Rábano secreto compartida en radish_hurtbox (activa desde t=0 en Intro)
        if can_damage_enemies && state.veggies.radish.active && !state.veggies.radish.dead {
            let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
            if (bx - rcx).abs() < (rhw + PEASHOT_RADIUS) && (by - rcy).abs() < (rhh + PEASHOT_RADIUS) {
                state.bullets[i].active = false;
                damage_radish(state, BULLET_DAMAGE, true);
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                continue;
            }
        }

        if can_damage_enemies {
            for idx in 0..MAX_ENEMY_BULLETS {
                let eb = state.enemy_bullets[idx];
                if eb.active && eb.kind == 2 && eb.hp > 0.0 && eb.death_delay <= 0.0 && mini_carrot_hurtbox_hit(bx, by, PEASHOT_RADIUS, &eb) {
                    state.bullets[i].active = false;
                    state.super_meter = (state.super_meter + 0.0625 * BULLET_DAMAGE).min(SUPER_METER_MAX);
                    state.enemy_bullets[idx].hp -= BULLET_DAMAGE;
                    if state.enemy_bullets[idx].hp <= 0.0 {
                        state.enemy_bullets[idx].death_delay = 0.10;
                        state.sfx_flags |= SFX_CARROT_BOMB;
                    }
                    crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                    break;
                }
            }
        }

        let (x_lim, y_min, y_max) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
            (980.0, -620.0, 820.0)
        } else {
            (740.0, -420.0, 700.0)
        };
        if !(-x_lim..=x_lim).contains(&bx) || !(y_min..=y_max).contains(&by) {
            state.bullets[i].active = false;
        }
    }

    if state.fire_timer > 0.0 {
        state.fire_timer -= dt;
    }
}

pub fn fire_peashot_ex(state: &mut GameState) {
    state.super_used = state.super_used.saturating_add(1);
    let mut dx = state.ex_aim_x as f32;
    let mut dy = state.ex_aim_y as f32;
    if dx == 0.0 && dy == 0.0 {
        dx = state.facing as f32;
    }
    if dx != 0.0 && dy != 0.0 {
        dx *= core::f32::consts::FRAC_1_SQRT_2;
        dy *= core::f32::consts::FRAC_1_SQRT_2;
    }
    // LevelPlayerWeaponManager.CreateExDust: detras de ExRoot (-15 adelante) y rotado al disparo
    crate::vfx::spawn_vfx(
        state,
        VFX_EX_DUST,
        0,
        state.x - dx * 15.0,
        state.y + 70.0 - dy * 15.0,
        dx,
        dy,
        0.0,
        0.0,
        state.facing,
    );
    for ex in &mut state.ex_bullets {
        if !ex.active {
            *ex = ExBullet {
                x: state.x,
                y: state.y + 70.0, // Player.prefab ExRoot localPosition=(0,70)
                vx: dx * EX_SPEED,
                vy: dy * EX_SPEED,
                anim_time: 0.0,
                total_damage: 0.0,
                boss_cd: 0.0,
                radish_cd: 0.0,
                freeze_timer: 0.0,
                active: true,
                dead: false,
                _pad0: 0,
                _pad1: 0,
            };
            break;
        }
    }
}

fn record_ex_impact(state: &mut GameState, i: usize, hx: f32, hy: f32) -> bool {
    state.ex_bullets[i].freeze_timer = EX_HIT_FREEZE;
    state.ex_bullets[i].total_damage += EX_DAMAGE;
    state.sfx_flags |= SFX_EX_HIT;
    crate::vfx::spawn_vfx(state, VFX_EX_HIT, 0, hx, hy, 0.0, 0.0, 0.0, 0.0, 1);
    if state.ex_bullets[i].total_damage > EX_MAX_DAMAGE {
        state.ex_bullets[i].dead = true;
        state.ex_bullets[i].anim_time = 0.0;
        return true;
    }
    false
}

pub fn update_ex_bullets(state: &mut GameState, dt: f32) {
    let can_damage = state.hp > 0 && !state.level_won;
    for i in 0..MAX_EX_BULLETS {
        let b = &mut state.ex_bullets[i];
        if !b.active {
            continue;
        }
        b.anim_time += dt;
        if b.dead {
            if b.anim_time >= 9.0 / 24.0 {
                b.active = false;
            }
            continue;
        }
        b.boss_cd = (b.boss_cd - dt).max(0.0);
        b.radish_cd = (b.radish_cd - dt).max(0.0);
        if b.freeze_timer > 0.0 {
            b.freeze_timer = (b.freeze_timer - dt).max(0.0);
        } else {
            b.x += b.vx * dt;
            b.y += b.vy * dt;
        }

        let ex = *b;
        let (nx, ny) = (ex.vx / EX_SPEED, ex.vy / EX_SPEED);
        let y_sign = if nx < -0.1 { -1.0 } else { 1.0 };
        let cx = ex.x + 120.0 * nx - 5.0 * y_sign * (-ny);
        let cy = ex.y + 120.0 * ny - 5.0 * y_sign * nx;
        let hx = ex.x + 188.0 * nx;
        let hy = ex.y + 188.0 * ny;

        if can_damage && ex.boss_cd <= 0.0 && enemy_hit_circle(cx, cy, EX_RADIUS, state) && damage_boss(state, EX_DAMAGE, false) {
            state.ex_bullets[i].boss_cd = EX_DAMAGE_RATE;
            if record_ex_impact(state, i, hx, hy) {
                continue;
            }
        }

        // This level uses the secondary-target cooldown for its minions.
        if can_damage && !state.ex_bullets[i].dead && state.level_id == LEVEL_DEVIL
            && ex.radish_cd <= 0.0 && crate::levels::devil::check_devil_minion_ex(state, cx, cy)
        {
            state.ex_bullets[i].radish_cd = EX_DAMAGE_RATE;
            if record_ex_impact(state, i, hx, hy) {
                continue;
            }
        }

        if can_damage && !state.ex_bullets[i].dead && state.ex_bullets[i].radish_cd <= 0.0 && state.veggies.radish.active && !state.veggies.radish.dead {
            let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
            if (cx - rcx).abs() < (rhw + EX_RADIUS) && (cy - rcy).abs() < (rhh + EX_RADIUS) {
                state.ex_bullets[i].radish_cd = EX_DAMAGE_RATE;
                damage_radish(state, EX_DAMAGE, false);
                if record_ex_impact(state, i, hx, hy) {
                    continue;
                }
            }
        }

        if can_damage && !state.ex_bullets[i].dead {
            for idx in 0..MAX_ENEMY_BULLETS {
                let eb = state.enemy_bullets[idx];
                if eb.active
                    && eb.kind == 2
                    && eb.hp > 0.0
                    && eb.death_delay <= 0.0
                    && mini_carrot_hurtbox_hit(cx, cy, EX_RADIUS, &eb)
                {
                    state.enemy_bullets[idx].hp -= EX_DAMAGE;
                    if state.enemy_bullets[idx].hp <= 0.0 {
                        state.enemy_bullets[idx].death_delay = 0.10;
                        state.sfx_flags |= SFX_CARROT_BOMB;
                    }
                    if record_ex_impact(state, i, hx, hy) {
                        break;
                    }
                }
            }
        }

        let (ex_lim, ey_min, ey_max) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
            (1050.0, -650.0, 900.0)
        } else {
            (820.0, -460.0, 760.0)
        };
        if ex.x < -ex_lim || ex.x > ex_lim || ex.y < ey_min || ex.y > ey_max {
            state.ex_bullets[i].active = false;
        }
    }
}

fn peashot_muzzle(state: &GameState, running: bool) -> (f32, f32) {
    let fx = state.facing as f32;
    let ax = state.aim_x as f32;
    if state.ducking {
        return (fx * 102.0, 24.0);
    }
    if running {
        return if state.aim_y > 0 { (ax * 73.0, 107.0) } else { (fx * 70.0, 46.0) };
    }
    let up_x = if state.grounded { fx * 27.0 } else { 0.0 };
    let dn_x = if state.grounded { fx * 28.0 } else { 0.0 };
    match (state.aim_y.signum(), state.aim_x == 0) {
        (1, true) => (up_x, 158.0),
        (1, false) => (ax * 71.0, 107.0),
        (-1, true) => (dn_x, -11.0),
        (-1, false) => (ax * 71.0, 20.0),
        _ => (fx * 78.0, 64.0),
    }
}

pub fn try_shoot(state: &mut GameState, input: &InputState) {
    if state.hp <= 0 || state.level_won || !input.shoot_held || state.fire_timer > 0.0 {
        return;
    }
    state.sfx_flags |= SFX_SHOOT;
    state.fire_timer = FIRE_RATE;

    let mut dx = state.aim_x as f32;
    let mut dy = state.aim_y as f32;
    if dx != 0.0 && dy != 0.0 {
        dx *= core::f32::consts::FRAC_1_SQRT_2;
        dy *= core::f32::consts::FRAC_1_SQRT_2;
    }

    let running = !state.locked && !state.ducking && state.grounded && input.move_x != 0;
    let (mx, my) = peashot_muzzle(state, running);

    // WeaponPeashot.cs: yPositions = [0, 20, 40, 20] siempre en +Y
    const WAVE_Y: [f32; 4] = [0.0, 20.0, 40.0, 20.0];
    let step = (state.shot_wave_idx % 4) as usize;
    state.shot_wave_idx = state.shot_wave_idx.wrapping_add(1);
    let wy = WAVE_Y[step];

    for b in &mut state.bullets {
        if !b.active {
            b.active = true;
            b.x = state.x + mx;
            b.y = state.y + my + wy;
            b.vx = dx * BULLET_SPEED;
            b.vy = dy * BULLET_SPEED;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_MUZZLE, 0, state.x + mx, state.y + my, 0.0, 0.0, 0.0, 0.0, 1);
            break;
        }
    }
}
