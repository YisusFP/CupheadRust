// Extraido de intro/mod.rs (sin cambios de logica).
use super::*;

// =========================================================================
// TUTORIAL LEVEL (scene_level_tutorial.unity)
// =========================================================================

pub(super) fn tutorial_solids(pyramid_alive: bool) -> [SolidBox; 7] {
    let plinth = if pyramid_alive {
        // tutorial_plynth_before_pyramid_is_destroyed + tutorial_pyramid_topper
        SolidBox { x0: 3599.0, x1: 3815.0, y0: -525.0, y1: 202.0 }
    } else {
        // tutorial_plynth_after_pyramid_is_destroyed
        SolidBox { x0: 3602.0, x1: 3816.0, y0: -403.0, y1: -27.6 }
    };
    // y1 = borde superior de cada collider "ground": LevelPlayerMotor usa el punto de contacto del BoxCast.
    [
        SolidBox { x0: 956.0, x1: 1198.0, y0: -370.0, y1: -97.0 }, // tutorial_cube_1
        SolidBox { x0: 1617.0, x1: 1838.0, y0: -440.0, y1: 119.4 }, // tutorial_cylinder_1
        SolidBox { x0: 2189.0, x1: 2423.0, y0: 166.4, y1: 486.0 }, // Wall_Collider (techo sobre plataforma)
        plinth,                                                    // Plinth / Pyramid
        SolidBox { x0: 4785.0, x1: 5016.0, y0: -430.0, y1: 93.9 }, // tutorial_cylinder_2
        SolidBox { x0: 5006.0, x1: 5248.0, y0: -370.0, y1: -97.0 }, // tutorial_cube_2
        SolidBox { x0: 6647.0, x1: 6889.0, y0: -370.0, y1: -97.0 }, // tutorial_cube_3
    ]
}

pub(super) const TUTORIAL_PLATS: [OneWayPlat; 1] = [
    OneWayPlat { x0: 1819.0, x1: 2219.0, y: 119.4 }, // Platform_Collider (descendible con Abajo + Z)
];

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn tutorial_init(state: *mut TutorialState, seed: u32) {
    if state.is_null() {
        return;
    }
    let init = TutorialState {
        player: init_player(TUT_SPAWN_SINGLE_X, TUT_GROUND_Y, seed),
        bullets: [empty_bullet(); MAX_INTRO_BULLETS],
        ex_bullets: [empty_ex(); MAX_INTRO_EX],
        vfx: [empty_vfx(); MAX_INTRO_VFX],
        cam_x: TUT_CAM_MIN_X,
        target_hp: TUT_TARGET_HP,
        target_flash: 0.0,
        target_anim_time: 0.0,
        ghost_y: TUT_GHOST_START_Y,
        ghost_anim_time: 0.0,
        ghost_revive_timer: 0.0,
        coin_anim_time: 0.0,
        pyramid_alive: true,
        active_sphere: 0,
        ghost_reviving: false,
        coin_collected: false,
        prompt_exit: false,
        action: TUT_ACT_NONE,
        tut_sfx: 0,
        _t0: 0,
    };
    unsafe {
        core::ptr::write(state, init);
    }
}

pub(super) fn apply_parry_success(p: &mut IntroPlayer, vfx: &mut [IntroVfx; MAX_INTRO_VFX], px: f32, py: f32) {
    p.parry_timer = 0.0;
    p.parry_ready = true;
    p.air_dash_used = false;
    p.y_norm = PARRY_POWER;
    p.jump_holding = false;
    p.hitstop_timer = HITSTOP_TIME;
    let was_full = p.super_meter >= SUPER_METER_MAX;
    p.super_meter = (p.super_meter + 10.0).min(SUPER_METER_MAX);
    p.sfx_flags |= SFX_PARRY;
    if !was_full && p.super_meter >= SUPER_METER_MAX {
        p.sfx_flags |= SFX_PARRY_FULL;
    }
    let _ = next_rand(&mut p.rng);
    spawn_vfx(vfx, VFX_PARRY, px, py, 1);
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn tutorial_update(
    state: *mut TutorialState,
    input: *const InputState,
    interact_pressed: bool,
    dt: f32,
) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let s = unsafe { &mut *state };
    let inp = unsafe { &*input };

    s.action = TUT_ACT_NONE;
    s.tut_sfx = 0;

    // Puerta de salida al final del tutorial (Plaforms/Door en x = 7502)
    s.prompt_exit = within(s.player.x, s.player.y, TUT_DOOR_X, TUT_DOOR_Y, TUT_DOOR_RADIUS);
    if s.prompt_exit && s.player.grounded && s.player.dash_timer <= 0.0 && (interact_pressed || inp.jump_pressed) {
        s.action = TUT_ACT_EXIT_HOUSE;
        return;
    }

    let solids = tutorial_solids(s.pyramid_alive);
    step_platform_player(
        &mut s.player,
        &mut s.bullets,
        &mut s.ex_bullets,
        &mut s.vfx,
        inp,
        dt,
        TUT_GROUND_Y,
        TUT_MIN_X,
        TUT_MAX_X,
        &solids,
        &TUTORIAL_PLATS,
        true,
    );

    if s.player.hitstop_timer > 0.0 {
        return;
    }

    // Proyectiles vs Target de la piramide (antes de colisionar con el plinth)
    s.target_anim_time += dt;
    if s.target_flash > 0.0 {
        s.target_flash = (s.target_flash - dt).max(0.0);
    }

    if s.pyramid_alive {
        let mut dmg_total = 0.0;
        for b in &mut s.bullets {
            if !b.active {
                continue;
            }
            let dx = b.x - TUT_TARGET_X;
            let dy = b.y - TUT_TARGET_Y;
            if dx * dx + dy * dy <= 52.0 * 52.0 {
                b.active = false;
                dmg_total += BULLET_DAMAGE;
                s.target_flash = 0.07;
                s.player.super_meter = (s.player.super_meter + METER_PER_DAMAGE * BULLET_DAMAGE).min(SUPER_METER_MAX);
                spawn_vfx(&mut s.vfx, VFX_PEASHOT_DIE, b.x, b.y, 1);
            }
        }
        for ex in &mut s.ex_bullets {
            if !ex.active || ex.dead || ex.hit_cd > 0.0 {
                continue;
            }
            let dx = ex.x - TUT_TARGET_X;
            let dy = ex.y - TUT_TARGET_Y;
            if dx * dx + dy * dy <= (EX_RADIUS + 42.0) * (EX_RADIUS + 42.0) {
                dmg_total += EX_DAMAGE;
                ex.total_damage += EX_DAMAGE;
                ex.hit_cd = EX_DAMAGE_RATE;
                ex.freeze_timer = EX_HIT_FREEZE;
                s.target_flash = 0.09;
                s.player.sfx_flags |= SFX_EX_HIT;
                spawn_vfx(&mut s.vfx, VFX_EX_HIT, TUT_TARGET_X, TUT_TARGET_Y, 1);
                if ex.total_damage >= EX_MAX_DAMAGE {
                    ex.dead = true;
                    ex.anim_time = 0.0;
                }
            }
        }
        if dmg_total > 0.0 {
            s.target_hp -= dmg_total;
            if s.target_hp <= 0.0 {
                s.target_hp = 0.0;
                s.pyramid_alive = false;
                s.tut_sfx |= TUT_SFX_EXPLODE;
                spawn_vfx(&mut s.vfx, VFX_BOSS_EXPLO, TUT_TARGET_X, TUT_TARGET_Y - 93.44, 1);
            }
        }
    }

    // Se borran ya fuera de lo que se ve, tambien en los extremos del nivel.
    let proj_min_x = s.cam_x - TUT_VIEW_HALF_W;
    let proj_max_x = s.cam_x + TUT_VIEW_HALF_W;
    step_projectiles(&mut s.bullets, &mut s.ex_bullets, dt, proj_min_x, proj_max_x);
    // CollisionDeath.PlayerProjectileDefault: las balas mueren en Walls/Ceiling/Ground. La plataforma de un sentido
    // no cuenta y el EX del Peashot atraviesa.
    // Mientras la piramide vive solo cuenta su pedestal: la caja del motor tambien tapa el blanco.
    let solids = tutorial_solids(false);
    for b in &mut s.bullets {
        if !b.active {
            continue;
        }
        if b.y <= TUT_GROUND_Y || hits_solid(b.x, b.y, &solids) {
            b.active = false;
            spawn_vfx(&mut s.vfx, VFX_PEASHOT_DIE, b.x, b.y, 1);
        }
    }

    // Parry Slap en las 3 esferas encadenadas (TutorialLevelParryNext.cs)
    let parry_cx = s.player.x;
    let parry_cy = s.player.y + 58.0;
    if s.player.parry_timer > 0.0 {
        let idx = (s.active_sphere as usize) % 3;
        let (sx, sy) = TUT_SPHERE_POS[idx];
        let dx = parry_cx - sx;
        let dy = parry_cy - sy;
        let r = PARRY_RADIUS + 26.0;
        if dx * dx + dy * dy <= r * r {
            s.active_sphere = ((idx + 1) % 3) as u8;
            apply_parry_success(&mut s.player, &mut s.vfx, sx, sy);
        }
    }

    // Fantasma de Resurreccion (TutorialPlayerDeathEffect.cs)
    s.ghost_anim_time += dt;
    if s.ghost_reviving {
        s.ghost_revive_timer -= dt;
        if s.ghost_revive_timer <= 0.0 {
            s.ghost_reviving = false;
            s.ghost_y = TUT_GHOST_START_Y;
            s.ghost_anim_time = 0.0;
        }
    } else {
        s.ghost_y += 125.0 * dt;
        if s.ghost_y >= TUT_GHOST_TOP_Y {
            s.ghost_y = TUT_GHOST_START_Y;
        }
        if s.player.parry_timer > 0.0 {
            let hx = TUT_GHOST_X;
            let hy = s.ghost_y + 56.7;
            let dx = parry_cx - hx;
            let dy = parry_cy - hy;
            let r = PARRY_RADIUS + 34.0;
            if dx * dx + dy * dy <= r * r {
                s.ghost_reviving = true;
                s.ghost_revive_timer = 1.0;
                s.ghost_anim_time = 0.0;
                s.tut_sfx |= TUT_SFX_REVIVE;
                apply_parry_success(&mut s.player, &mut s.vfx, hx, hy);
            }
        }
    }

    // Moneda coleccionable (Level_Coin en 6774.7, 27.4)
    s.coin_anim_time += dt;
    if !s.coin_collected {
        let dx = s.player.x - TUT_COIN_X;
        let dy = (s.player.y + 56.0) - TUT_COIN_Y;
        if dx * dx + dy * dy <= 52.0 * 52.0 {
            s.coin_collected = true;
            s.tut_sfx |= TUT_SFX_COIN;
            spawn_vfx(&mut s.vfx, VFX_PARRY, TUT_COIN_X, TUT_COIN_Y, 1);
        }
    }

    // Camara horizontal suave (CupheadLevelCamera Mode.TrapBox, LERP_SPEED = 2.0)
    let target_cam = s.player.x.clamp(TUT_CAM_MIN_X, TUT_CAM_MAX_X);
    let cam_t = (dt * 2.0).min(1.0);
    s.cam_x += (target_cam - s.cam_x) * cam_t;
    s.cam_x = s.cam_x.clamp(TUT_CAM_MIN_X, TUT_CAM_MAX_X);
}
