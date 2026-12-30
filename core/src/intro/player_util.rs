// Extraido de intro/mod.rs (sin cambios de logica).
use super::*;
use crate::player::animator::{Motor, run_dust};

pub(super) fn empty_bullet() -> IntroBullet {
    IntroBullet { x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, active: false, _p0: 0, _p1: 0, _p2: 0 }
}

pub(super) fn empty_ex() -> IntroExBullet {
    IntroExBullet {
        x: 0.0,
        y: 0.0,
        vx: 0.0,
        vy: 0.0,
        anim_time: 0.0,
        total_damage: 0.0,
        hit_cd: 0.0,
        freeze_timer: 0.0,
        active: false,
        dead: false,
        _p0: 0,
        _p1: 0,
    }
}

pub(super) fn empty_vfx() -> IntroVfx {
    IntroVfx { x: 0.0, y: 0.0, anim_time: 0.0, kind: 0, active: false, facing: 1, follow: 0 }
}

pub(super) fn init_player(x: f32, y: f32, seed: u32) -> IntroPlayer {
    IntroPlayer {
        x,
        y,
        y_norm: 0.0,
        jump_timer: 0.0,
        dash_timer: 0.0,
        dash_cooldown: 0.0,
        fire_timer: 0.0,
        anim_time: 0.0,
        turn_timer: 0.0,
        duck_trans_timer: 0.0,
        parry_timer: 0.0,
        ex_timer: 0.0,
        super_meter: 0.0,
        hitstop_timer: 0.0,
        drop_timer: 0.0,
        world_time: 0.0,
        facing: 1,
        dash_dir: 1,
        aim_x: 1,
        aim_y: 0,
        ex_aim_x: 1,
        ex_aim_y: 0,
        anim_id: 0,
        shot_wave_idx: 0,
        grounded: true,
        jump_holding: false,
        air_dash_used: false,
        locked: false,
        ducking: false,
        is_shooting: false,
        parry_ready: true,
        ex_fired: false,
        ex_air_able: true,
        jump_buffer: 0,
        landing: 0,
        animator: crate::player::PlayerAnimator::NEW,
        sfx_flags: 0,
        rng: if seed != 0 { seed } else { 0x1357_9BDF },
    }
}

/// Devuelve el hueco que ocupa.
pub(super) fn spawn_vfx(vfx: &mut [IntroVfx; MAX_INTRO_VFX], kind: u8, x: f32, y: f32, facing: i8) -> usize {
    let i = vfx.iter().position(|v| !v.active).unwrap_or(0);
    vfx[i] = IntroVfx { x, y, anim_time: 0.0, kind, active: true, facing, follow: 0 };
    i
}

pub(super) fn vfx_duration(kind: u8) -> f32 {
    match kind {
        VFX_PARRY => 0.333,
        VFX_GROUND_DUST => 0.458,
        VFX_DASH_DUST => 8.0 / 12.8,
        VFX_RUN_DUST => 0.500,
        VFX_PEASHOT_MUZZLE => 0.167,
        VFX_PEASHOT_DIE => 0.250,
        VFX_EX_CHARGE => 0.375,
        VFX_EX_HIT => 0.333,
        VFX_BOSS_EXPLO => 0.583,
        _ => 0.35,
    }
}

pub(super) fn update_vfx(vfx: &mut [IntroVfx; MAX_INTRO_VFX], dt: f32, hitstop: bool) {
    for v in vfx.iter_mut() {
        if !v.active {
            continue;
        }
        if hitstop && v.kind != VFX_PARRY {
            continue;
        }
        v.anim_time += dt;
        if v.anim_time >= vfx_duration(v.kind) {
            v.active = false;
        }
    }
}

pub(super) fn set_anim(p: &mut IntroPlayer, new_anim: u8, dt: f32) {
    if p.anim_id != new_anim {
        p.anim_id = new_anim;
        p.anim_time = 0.0;
    } else {
        p.anim_time += dt;
    }
}

/// El mismo Animator que en las peleas (player/animator.rs). Devuelve si toca OnRunDust.
pub(super) fn animate(p: &mut IntroPlayer, inp: &InputState, dy: f32, fired: bool, dt: f32) -> bool {
    let motor = Motor {
        look: (inp.move_x, inp.move_y),
        facing: p.facing,
        dy,
        grounded: p.grounded,
        locked: p.locked,
        ducking: p.ducking,
        dashing: p.dash_timer > 0.0,
        acting: p.ex_timer > 0.0,
        shooting: p.is_shooting,
        fired,
    };
    let prev = (p.anim_id, p.anim_time);
    let now = p.animator.frame(prev, &motor, dt);
    (p.anim_id, p.anim_time) = now;
    p.grounded && run_dust(prev, now, dt)
}

pub(super) fn muzzle_pos(p: &IntroPlayer) -> (f32, f32) {
    let fx = p.facing as f32;
    if p.ducking {
        (p.x + fx * 66.0, p.y + 34.0)
    } else if p.aim_y > 0 && p.aim_x == 0 {
        (p.x + fx * 18.0, p.y + 132.0)
    } else if p.aim_y > 0 {
        (p.x + fx * 60.0, p.y + 112.0)
    } else if p.aim_y < 0 && p.aim_x == 0 {
        (p.x + fx * 18.0, p.y + 16.0)
    } else if p.aim_y < 0 {
        (p.x + fx * 60.0, p.y + 36.0)
    } else {
        (p.x + fx * 68.0, p.y + 66.0)
    }
}

/// WeaponSparkEffect.SetPlayer: en el suelo, el destello de frente o en diagonal arriba es hijo del jugador. Se suelta
/// para siempre al despegar o al voltearse (igual que weapons/fx.rs::follow_sparks).
pub(super) fn follow_sparks(p: &IntroPlayer, vfx: &mut [IntroVfx; MAX_INTRO_VFX], from: (f32, f32)) {
    for v in vfx.iter_mut().filter(|v| v.active && v.kind == VFX_PEASHOT_MUZZLE && v.follow != 0) {
        if p.grounded {
            v.x += p.x - from.0;
            v.y += p.y - from.1;
        }
        if !p.grounded || p.facing != v.facing {
            v.follow = 0;
        }
    }
}

/// Devuelve si salio un tiro. `running`: Pose.Forward_R / Up_D_R de LevelPlayerWeaponManager.
pub(super) fn fire_peashot(
    p: &mut IntroPlayer,
    bullets: &mut [IntroBullet; MAX_INTRO_BULLETS],
    vfx: &mut [IntroVfx; MAX_INTRO_VFX],
    running: bool,
) -> bool {
    if p.fire_timer > 0.0 {
        return false;
    }
    let mut dx = p.aim_x as f32;
    let dy = p.aim_y as f32;
    if dx == 0.0 && dy == 0.0 {
        dx = p.facing as f32;
    }
    let norm = if dx != 0.0 && dy != 0.0 { 0.70710677 } else { 1.0 };
    // Misma boca y misma onda que en las peleas (weapons/shoot.rs).
    let (mx, my) = crate::weapons::muzzle_for(p.facing, p.aim_x, p.aim_y, p.ducking, p.grounded, running);
    let (mx, my) = (p.x + mx, p.y + my);
    const WAVE_Y: [f32; 4] = [0.0, 20.0, 40.0, 20.0];
    let wy = WAVE_Y[(p.shot_wave_idx as usize) & 3];
    p.shot_wave_idx = p.shot_wave_idx.wrapping_add(1);
    for b in bullets.iter_mut() {
        if !b.active {
            *b = IntroBullet {
                x: mx,
                y: my + wy,
                vx: dx * norm * BULLET_SPEED,
                vy: dy * norm * BULLET_SPEED,
                active: true,
                _p0: 0,
                _p1: 0,
                _p2: 0,
            };
            p.fire_timer = FIRE_RATE;
            let follow = p.grounded && (p.aim_y == 0 || (p.aim_y > 0 && p.aim_x != 0));
            let i = spawn_vfx(vfx, VFX_PEASHOT_MUZZLE, mx, my, p.facing);
            vfx[i].follow = follow as u8;
            return true;
        }
    }
    false
}

pub(super) fn fire_ex(p: &mut IntroPlayer, ex_bullets: &mut [IntroExBullet; MAX_INTRO_EX]) {
    let mut dx = p.ex_aim_x as f32;
    let dy = p.ex_aim_y as f32;
    if dx == 0.0 && dy == 0.0 {
        dx = p.facing as f32;
    }
    let norm = if dx != 0.0 && dy != 0.0 { 0.70710677 } else { 1.0 };
    let (mx, my) = muzzle_pos(p);
    for ex in ex_bullets.iter_mut() {
        if !ex.active {
            *ex = IntroExBullet {
                x: mx,
                y: my,
                vx: dx * norm * EX_SPEED,
                vy: dy * norm * EX_SPEED,
                anim_time: 0.0,
                total_damage: 0.0,
                hit_cd: 0.0,
                freeze_timer: 0.0,
                active: true,
                dead: false,
                _p0: 0,
                _p1: 0,
            };
            return;
        }
    }
}

pub(super) fn land_on(p: &mut IntroPlayer, vfx: &mut [IntroVfx; MAX_INTRO_VFX], surface_y: f32) {
    if !p.grounded {
        p.sfx_flags |= SFX_LAND;
        spawn_vfx(vfx, VFX_GROUND_DUST, p.x, surface_y, 1);
    }
    p.landing = 1;
    p.y_norm = 0.0;
    p.grounded = true;
    p.jump_holding = false;
    p.air_dash_used = false;
    p.dash_cooldown = 0.0;
    p.ex_air_able = true;
    p.parry_ready = true;
    p.parry_timer = 0.0;
}

pub(super) fn player_height(p: &IntroPlayer) -> f32 {
    if p.ducking || p.dash_timer > 0.0 {
        44.0
    } else if !p.grounded {
        82.0
    } else {
        112.0
    }
}
