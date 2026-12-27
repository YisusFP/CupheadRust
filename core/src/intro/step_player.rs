// Extraido de intro/mod.rs (sin cambios de logica).
use super::*;

#[allow(clippy::too_many_arguments)]
pub(super) fn step_platform_player(
    p: &mut IntroPlayer,
    bullets: &mut [IntroBullet; MAX_INTRO_BULLETS],
    ex_bullets: &mut [IntroExBullet; MAX_INTRO_EX],
    vfx: &mut [IntroVfx; MAX_INTRO_VFX],
    inp: &InputState,
    dt: f32,
    ground_y: f32,
    min_x: f32,
    max_x: f32,
    solids: &[SolidBox],
    plats: &[OneWayPlat],
    allow_shoot: bool,
) {
    const HALF_W: f32 = 24.0;
    // Mismas ventanas que el motor de los niveles (player/mod.rs).
    const COYOTE_TIME: f32 = 0.0834;
    const JUMP_BUFFER_FRAMES: u8 = 9; // INPUT_BUFFER_TIME = 0.134 s: valido 8 cuadros despues de pulsar;

    p.sfx_flags = 0;
    p.world_time += dt;
    if p.world_time >= 3600.0 {
        p.world_time -= 3600.0;
    }

    if p.hitstop_timer > 0.0 {
        p.hitstop_timer = (p.hitstop_timer - dt).max(0.0);
        update_vfx(vfx, dt, true);
        return;
    }

    if p.fire_timer > 0.0 {
        p.fire_timer = (p.fire_timer - dt).max(0.0);
    }
    if p.turn_timer > 0.0 {
        p.turn_timer = (p.turn_timer - dt).max(0.0);
    }
    if p.duck_trans_timer > 0.0 {
        p.duck_trans_timer = (p.duck_trans_timer - dt).max(0.0);
    }
    if p.drop_timer > 0.0 {
        p.drop_timer = (p.drop_timer - dt).max(0.0);
    }
    if p.dash_cooldown > 0.0 {
        p.dash_cooldown = (p.dash_cooldown - dt).max(0.0);
    }
    if p.parry_timer > 0.0 {
        p.parry_timer = (p.parry_timer - dt).max(0.0);
    }
    p.jump_buffer = p.jump_buffer.saturating_sub(1);
    if p.grounded {
        p.ex_air_able = true;
    }

    if p.landing != 0 {
        p.landing = 0;
        if p.grounded {
            settle_on_surface(p, HALF_W, ground_y, solids, plats);
        }
    }

    let prev_x = p.x;
    let prev_y = p.y;

    // 1. EX Shot
    if p.ex_timer > 0.0 {
        p.is_shooting = false;
        p.ducking = false;
        p.locked = false;
        p.jump_holding = false;
        p.y_norm = 0.0;
        p.ex_timer -= dt;
        let elapsed = (EX_DURATION + dt - p.ex_timer).max(0.0);
        if !p.ex_fired && elapsed >= 0.25 {
            p.ex_fired = true;
            fire_ex(p, ex_bullets);
        }
        if p.ex_fired && !(p.ex_aim_x == 0 && p.ex_aim_y != 0) {
            p.x -= (p.facing as f32) * EX_KNOCKBACK * dt;
        }
        let dir_anim = ex_anim_id(p);
        set_anim(p, dir_anim, dt);
        if p.ex_timer <= 0.0 {
            p.ex_timer = 0.0;
        }
        resolve_horizontal(p, prev_x, HALF_W, min_x, max_x, solids);
        follow_sparks(p, vfx, (prev_x, prev_y));
        update_vfx(vfx, dt, false);
        return;
    }

    if allow_shoot && p.dash_timer <= 0.0 && p.super_meter >= EX_COST && (p.grounded || p.ex_air_able) && inp.ex_pressed
    {
        p.super_meter = (p.super_meter - EX_COST).max(0.0);
        p.ex_timer = EX_DURATION + dt;
        p.ex_fired = false;
        p.ex_air_able = false;
        p.is_shooting = false;
        p.ducking = false;
        p.locked = false;
        p.jump_holding = false;
        p.parry_timer = 0.0;
        p.y_norm = 0.0;
        let is_locked = inp.lock_held && p.grounded;
        let is_ducking = inp.move_y < 0 && !is_locked && p.grounded;
        if !is_ducking && inp.move_y != 0 {
            p.ex_aim_x = inp.move_x;
            p.ex_aim_y = inp.move_y;
        } else {
            p.ex_aim_x = p.facing;
            p.ex_aim_y = 0;
        }
        p.sfx_flags |= SFX_EX_FIRE;
        spawn_vfx(vfx, VFX_EX_CHARGE, p.x, p.y + 70.0, p.facing);
        let dir_anim = ex_anim_id(p);
        set_anim(p, dir_anim, dt);
        update_vfx(vfx, dt, false);
        return;
    }

    // 2. Facing & Dash
    if p.dash_timer <= 0.0 && inp.move_x != 0 {
        if p.grounded && !p.locked && !p.ducking && inp.move_x != p.facing {
            p.turn_timer = 0.0833;
        }
        p.facing = inp.move_x;
    }

    let can_dash = if p.grounded { p.dash_cooldown <= 0.0 } else { !p.air_dash_used };
    if p.dash_timer <= 0.0 && can_dash && inp.dash_pressed {
        p.sfx_flags |= SFX_DASH;
        p.dash_timer = DASH_TIME + dt;
        p.dash_dir = p.facing;
        p.jump_holding = false;
        p.y_norm = 0.0;
        p.ducking = false;
        p.locked = false;
        p.is_shooting = false;
        p.parry_timer = 0.0;
        spawn_vfx(vfx, VFX_DASH_DUST, p.x, p.y, p.dash_dir);
        if !p.grounded {
            p.air_dash_used = true;
        }
    }

    if p.dash_timer > 0.0 {
        p.is_shooting = false;
        // LevelPlayerMotor.cs:1745-1753: al llegar a dashTime, DashComplete() anula la velocidad antes de
        // Move(), asi que el ultimo cuadro no avanza (igual que player/dash.rs; Steam house 194732: 17 cuadros).
        let next_timer = p.dash_timer - dt;
        if p.dash_timer <= DASH_TIME && next_timer > 1e-5 {
            p.x += (p.dash_dir as f32) * DASH_SPEED * dt;
        }
        p.dash_timer = if next_timer <= 1e-5 { 0.0 } else { next_timer };
        if p.dash_timer <= 0.0 && p.grounded {
            p.dash_cooldown = DASH_COOLDOWN + dt;
        }
        resolve_horizontal(p, prev_x, HALF_W, min_x, max_x, solids);
        // Si sale de un borde durante dash en suelo, cae al terminar
        if p.grounded && !has_support_below(p.x, p.y, HALF_W, ground_y, solids, plats, p.drop_timer > 0.0) {
            p.grounded = false;
        }
        set_anim(p, 4, dt);
        follow_sparks(p, vfx, (prev_x, prev_y));
        update_vfx(vfx, dt, false);
        return;
    }

    // 3. Lock / Duck / Horizontal run
    // HandleJumping corre antes que HandleLocked y HandleWalking: en el cuadro del salto ya camina.
    let jump_trigger = inp.jump_pressed || p.jump_buffer > 0;
    let jumps_now = p.grounded && jump_trigger;
    p.locked = inp.lock_held && p.grounded && !jumps_now;
    let prev_ducking = p.ducking;
    p.ducking = inp.move_y < 0 && !p.locked && p.grounded && !jumps_now;
    if !prev_ducking && p.ducking {
        p.duck_trans_timer = 4.0 / 24.0;
    } else if !p.ducking {
        p.duck_trans_timer = 0.0;
    }

    if !p.ducking && !p.locked {
        p.x += (inp.move_x as f32) * MOVE_SPEED * dt;
    }
    resolve_horizontal(p, prev_x, HALF_W, min_x, max_x, solids);

    // 4. Descend through one-way platform (Down + Z) OR Jump / Parry
    let on_one_way = p.grounded && is_on_one_way(p.x, p.y, HALF_W, plats);
    let coyote = !p.grounded && !p.jump_holding && p.jump_timer < 0.0;
    if on_one_way && inp.move_y < 0 && jump_trigger {
        p.jump_buffer = 0;
        p.jump_timer = 0.0;
        p.parry_ready = true;
        p.drop_timer = 0.22;
        p.grounded = false;
        p.ducking = false;
        p.jump_holding = false;
        p.y_norm = 0.0;
    } else if (p.grounded || coyote) && jump_trigger {
        p.jump_buffer = 0;
        p.sfx_flags |= SFX_JUMP;
        p.grounded = false;
        p.jump_holding = true;
        p.jump_timer = dt;
        p.y_norm = JUMP_POWER;
    } else if !p.grounded && !coyote && p.parry_ready && jump_trigger {
        p.jump_buffer = 0;
        p.parry_ready = false;
        p.parry_timer = PARRY_DURATION;
    } else if !p.grounded && !p.parry_ready && inp.jump_pressed {
        p.jump_buffer = JUMP_BUFFER_FRAMES;
    }
    if coyote && !p.jump_holding {
        p.jump_timer = (p.jump_timer + dt).min(0.0);
    }

    if p.jump_holding {
        p.y_norm = JUMP_POWER;
        if (p.jump_timer >= JUMP_HOLD_MIN && !inp.jump_held) || p.jump_timer >= JUMP_HOLD_MAX {
            p.jump_holding = false;
        } else {
            p.jump_timer += dt;
        }
    }

    // Si camina fuera de una plataforma/caja, empieza a caer
    if p.grounded && !has_support_below(p.x, p.y, HALF_W, ground_y, solids, plats, p.drop_timer > 0.0) {
        p.grounded = false;
        p.y_norm = 0.0;
        p.jump_timer = -COYOTE_TIME;
    }

    if !p.grounded {
        p.y_norm = (p.y_norm + GRAVITY_RATE * dt).min(1.0);
        let vel_y = -p.y_norm * MAX_SPEED_Y;
        p.y += vel_y * dt;

        // Techo de cajas solidas
        let ph = player_height(p);
        if vel_y > 0.0 {
            for sb in solids {
                if p.x + HALF_W > sb.x0 && p.x - HALF_W < sb.x1 && prev_y + ph <= sb.y0 + 4.0 && p.y + ph > sb.y0 {
                    p.y = sb.y0 - ph;
                    p.jump_holding = false;
                    if p.y_norm < 0.0 {
                        p.y_norm = 0.0;
                    }
                }
            }
        }

        // Aterrizaje sobre suelo, cajas solidas o plataformas one-way
        if p.y_norm > 0.0 {
            let mut best_y: Option<f32> = None;
            if p.y < ground_y + LAND_TOLERANCE {
                best_y = Some(ground_y);
            }
            for sb in solids {
                if p.x + HALF_W > sb.x0 && p.x - HALF_W < sb.x1 && prev_y >= sb.y1 - 6.0 && p.y < sb.y1 + LAND_TOLERANCE {
                    best_y = Some(match best_y {
                        Some(by) => by.max(sb.y1),
                        None => sb.y1,
                    });
                }
            }
            if p.drop_timer <= 0.0 {
                for pl in plats {
                    if p.x + HALF_W > pl.x0 && p.x - HALF_W < pl.x1 && prev_y >= pl.y - 6.0 && p.y < pl.y + LAND_TOLERANCE {
                        best_y = Some(match best_y {
                            Some(by) => by.max(pl.y),
                            None => pl.y,
                        });
                    }
                }
            }
            if let Some(sy) = best_y {
                land_on(p, vfx, sy);
            }
        }
    }

    // 5. Aim & Shoot
    if p.ducking {
        p.aim_x = p.facing;
        p.aim_y = 0;
    } else if inp.move_y != 0 {
        p.aim_x = inp.move_x;
        p.aim_y = inp.move_y;
    } else {
        p.aim_x = p.facing;
        p.aim_y = 0;
    }

    follow_sparks(p, vfx, (prev_x, prev_y));
    p.is_shooting = allow_shoot && inp.shoot_held;
    let running = inp.move_x != 0 && p.grounded && !p.locked && !p.ducking;
    let fired = p.is_shooting && fire_peashot(p, bullets, vfx, running);

    // 6. Animacion de Cuphead: el mismo gesto de disparo que en las peleas (player/anim.rs)
    let mut gesture = p.gesture;
    let (shooting, run_shoot) = gesture.tick(p.is_shooting);
    let clip = if p.parry_timer <= 0.0 && p.grounded && (p.ducking || p.locked || inp.move_x == 0) {
        gesture.still((p.anim_id, p.anim_time), (p.ducking, p.locked, p.aim_x, p.aim_y), shooting, fired, dt)
    } else {
        gesture.leave();
        None
    };
    p.gesture = gesture;
    if let Some((id, t)) = clip {
        (p.anim_id, p.anim_time) = (id, t);
        update_vfx(vfx, dt, false);
        return;
    }
    let new_anim: u8 = if p.parry_timer > 0.0 {
        8
    } else if !p.grounded {
        2
    } else if p.ducking {
        if p.duck_trans_timer > 0.0 { 31 } else { 3 }
    } else if !p.locked && inp.move_x != 0 {
        if p.turn_timer > 0.0 {
            if run_shoot { 33 } else { 32 }
        } else if run_shoot {
            if p.aim_y > 0 { 12 } else { 11 }
        } else {
            1
        }
    } else {
        0
    };

    let prev_anim = p.anim_id;
    let prev_t = p.anim_time;
    set_anim(p, new_anim, dt);

    if p.grounded && (new_anim == 1 || new_anim == 11 || new_anim == 12) && prev_anim == new_anim {
        const CYCLE: f32 = 16.0 / 24.0;
        let a = prev_t % CYCLE;
        let b = a + dt;
        if (a < 0.25 && b >= 0.25) || (a < 0.50 && b >= 0.50) {
            spawn_vfx(vfx, VFX_RUN_DUST, p.x - (p.facing as f32) * 14.0, p.y + 8.0, 1);
        }
    }

    update_vfx(vfx, dt, false);
}
