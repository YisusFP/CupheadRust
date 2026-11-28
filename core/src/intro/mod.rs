use crate::rng::next_rand;
use crate::types::*;

pub const MAX_INTRO_BULLETS: usize = 24;
pub const MAX_INTRO_EX: usize = 4;
pub const MAX_INTRO_VFX: usize = 24;

pub const HOUSE_GROUND_Y: f32 = -240.0;
pub const HOUSE_MIN_X: f32 = -615.0;
pub const HOUSE_MAX_X: f32 = 595.0;

pub const HOUSE_PROMPT_NONE: u8 = 0;
pub const HOUSE_PROMPT_EXIT: u8 = 1;
pub const HOUSE_PROMPT_TUTORIAL: u8 = 2;
pub const HOUSE_PROMPT_TALK: u8 = 3;

pub const HOUSE_ACT_NONE: u8 = 0;
pub const HOUSE_ACT_EXIT_WORLDMAP: u8 = 1;
pub const HOUSE_ACT_ENTER_TUTORIAL: u8 = 2;

pub const HOUSE_SFX_TALK: u8 = 1 << 0;
pub const HOUSE_SFX_POTION: u8 = 1 << 1;

pub const TUT_GROUND_Y: f32 = -275.0;
pub const TUT_MIN_X: f32 = -640.0;
pub const TUT_MAX_X: f32 = 7610.0;
pub const TUT_CAM_MIN_X: f32 = 0.0;
pub const TUT_CAM_MAX_X: f32 = 6960.0;

pub const TUT_TARGET_X: f32 = 3713.0;
pub const TUT_TARGET_Y: f32 = 145.0;
pub const TUT_TARGET_HP: f32 = 20.0;

pub const TUT_SPHERE_POS: [(f32, f32); 3] = [(4115.0, 70.0), (4361.0, 70.0), (4607.0, 70.0)];
pub const TUT_GHOST_X: f32 = 5154.0;
pub const TUT_GHOST_START_Y: f32 = -275.0;
pub const TUT_GHOST_TOP_Y: f32 = 270.0;
pub const TUT_COIN_X: f32 = 6774.7;
pub const TUT_COIN_Y: f32 = 27.4;
pub const TUT_DOOR_X: f32 = 7502.0;

pub const TUT_ACT_NONE: u8 = 0;
pub const TUT_ACT_EXIT_HOUSE: u8 = 1;

pub const TUT_SFX_EXPLODE: u8 = 1 << 0;
pub const TUT_SFX_COIN: u8 = 1 << 1;
pub const TUT_SFX_REVIVE: u8 = 1 << 2;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroBullet {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub active: bool,
    pub _p0: u8,
    pub _p1: u8,
    pub _p2: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroExBullet {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub anim_time: f32,
    pub total_damage: f32,
    pub hit_cd: f32,
    pub freeze_timer: f32,
    pub active: bool,
    pub dead: bool,
    pub _p0: u8,
    pub _p1: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroVfx {
    pub x: f32,
    pub y: f32,
    pub anim_time: f32,
    pub kind: u8,
    pub active: bool,
    pub facing: i8,
    pub _p0: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroPlayer {
    pub x: f32,
    pub y: f32,
    pub y_norm: f32,
    pub jump_timer: f32,
    pub dash_timer: f32,
    pub dash_cooldown: f32,
    pub fire_timer: f32,
    pub anim_time: f32,
    pub turn_timer: f32,
    pub duck_trans_timer: f32,
    pub parry_timer: f32,
    pub ex_timer: f32,
    pub super_meter: f32,
    pub hitstop_timer: f32,
    pub drop_timer: f32,
    pub world_time: f32,
    pub facing: i8,
    pub dash_dir: i8,
    pub aim_x: i8,
    pub aim_y: i8,
    pub ex_aim_x: i8,
    pub ex_aim_y: i8,
    pub anim_id: u8,
    pub shot_wave_idx: u8,
    pub grounded: bool,
    pub jump_holding: bool,
    pub air_dash_used: bool,
    pub locked: bool,
    pub ducking: bool,
    pub is_shooting: bool,
    pub parry_ready: bool,
    pub ex_fired: bool,
    pub ex_air_able: bool,
    pub _p0: u8,
    pub _p1: u8,
    pub _p2: u8,
    pub sfx_flags: u32,
    pub rng: u32,
}

#[repr(C)]
pub struct HouseState {
    pub player: IntroPlayer,
    pub bullets: [IntroBullet; MAX_INTRO_BULLETS],
    pub ex_bullets: [IntroExBullet; MAX_INTRO_EX],
    pub vfx: [IntroVfx; MAX_INTRO_VFX],
    pub ek_anim_time: f32,
    pub notes_anim_time: f32,
    pub dialogue_active: bool,
    pub dialogue_page: u8,
    pub prompt: u8,
    pub action: u8,
    pub can_shoot: bool,
    pub house_sfx: u8,
    pub _h0: u8,
    pub _h1: u8,
}

#[repr(C)]
pub struct TutorialState {
    pub player: IntroPlayer,
    pub bullets: [IntroBullet; MAX_INTRO_BULLETS],
    pub ex_bullets: [IntroExBullet; MAX_INTRO_EX],
    pub vfx: [IntroVfx; MAX_INTRO_VFX],
    pub cam_x: f32,
    pub target_hp: f32,
    pub target_flash: f32,
    pub target_anim_time: f32,
    pub ghost_y: f32,
    pub ghost_anim_time: f32,
    pub ghost_revive_timer: f32,
    pub coin_anim_time: f32,
    pub pyramid_alive: bool,
    pub active_sphere: u8,
    pub ghost_reviving: bool,
    pub coin_collected: bool,
    pub prompt_exit: bool,
    pub action: u8,
    pub tut_sfx: u8,
    pub _t0: u8,
}

const _: () = {
    assert!(core::mem::size_of::<IntroBullet>() == 20);
    assert!(core::mem::size_of::<IntroExBullet>() == 36);
    assert!(core::mem::size_of::<IntroVfx>() == 16);
    assert!(core::mem::size_of::<IntroPlayer>() == 92);
    assert!(core::mem::size_of::<HouseState>() == 1116);
    assert!(core::mem::size_of::<TutorialState>() == 1140);
};

#[derive(Clone, Copy)]
struct SolidBox {
    x0: f32,
    x1: f32,
    y0: f32,
    y1: f32,
}

#[derive(Clone, Copy)]
struct OneWayPlat {
    x0: f32,
    x1: f32,
    y: f32,
}

fn empty_bullet() -> IntroBullet {
    IntroBullet { x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, active: false, _p0: 0, _p1: 0, _p2: 0 }
}

fn empty_ex() -> IntroExBullet {
    IntroExBullet {
        x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, anim_time: 0.0, total_damage: 0.0,
        hit_cd: 0.0, freeze_timer: 0.0, active: false, dead: false, _p0: 0, _p1: 0,
    }
}

fn empty_vfx() -> IntroVfx {
    IntroVfx { x: 0.0, y: 0.0, anim_time: 0.0, kind: 0, active: false, facing: 1, _p0: 0 }
}

fn init_player(x: f32, y: f32, seed: u32) -> IntroPlayer {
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
        _p0: 0,
        _p1: 0,
        _p2: 0,
        sfx_flags: 0,
        rng: if seed != 0 { seed } else { 0x1357_9BDF },
    }
}

fn spawn_vfx(vfx: &mut [IntroVfx; MAX_INTRO_VFX], kind: u8, x: f32, y: f32, facing: i8) {
    for v in vfx.iter_mut() {
        if !v.active {
            *v = IntroVfx { x, y, anim_time: 0.0, kind, active: true, facing, _p0: 0 };
            return;
        }
    }
    vfx[0] = IntroVfx { x, y, anim_time: 0.0, kind, active: true, facing, _p0: 0 };
}

fn vfx_duration(kind: u8) -> f32 {
    match kind {
        VFX_PARRY => 0.333,
        VFX_GROUND_DUST => 0.458,
        VFX_DASH_DUST => 0.417,
        VFX_RUN_DUST => 0.500,
        VFX_PEASHOT_MUZZLE => 0.167,
        VFX_PEASHOT_DIE => 0.250,
        VFX_EX_CHARGE => 0.375,
        VFX_EX_HIT => 0.333,
        VFX_BOSS_EXPLO => 0.583,
        _ => 0.35,
    }
}

fn update_vfx(vfx: &mut [IntroVfx; MAX_INTRO_VFX], dt: f32, hitstop: bool) {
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

fn set_anim(p: &mut IntroPlayer, new_anim: u8, dt: f32) {
    if p.anim_id != new_anim {
        p.anim_id = new_anim;
        p.anim_time = 0.0;
    } else {
        p.anim_time += dt;
    }
}

fn ex_anim_id(p: &IntroPlayer) -> u8 {
    let dir_off: u8 = if p.ex_aim_y > 0 && p.ex_aim_x == 0 {
        1
    } else if p.ex_aim_y > 0 {
        2
    } else if p.ex_aim_y < 0 && p.ex_aim_x == 0 {
        3
    } else if p.ex_aim_y < 0 {
        4
    } else {
        0
    };
    let base_ex: u8 = if p.grounded { 18 } else { 23 };
    base_ex + dir_off
}

fn muzzle_pos(p: &IntroPlayer) -> (f32, f32) {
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

fn fire_peashot(p: &mut IntroPlayer, bullets: &mut [IntroBullet; MAX_INTRO_BULLETS], vfx: &mut [IntroVfx; MAX_INTRO_VFX]) {
    if p.fire_timer > 0.0 {
        return;
    }
    let mut dx = p.aim_x as f32;
    let dy = p.aim_y as f32;
    if dx == 0.0 && dy == 0.0 {
        dx = p.facing as f32;
    }
    let norm = if dx != 0.0 && dy != 0.0 { 0.70710677 } else { 1.0 };
    let (mut mx, mut my) = muzzle_pos(p);
    const WAVE: [f32; 4] = [0.0, 14.0, 0.0, -14.0];
    let w = WAVE[(p.shot_wave_idx as usize) & 3];
    p.shot_wave_idx = p.shot_wave_idx.wrapping_add(1);
    if dy == 0.0 {
        my += w;
    } else if dx == 0.0 {
        mx += w;
    }
    for b in bullets.iter_mut() {
        if !b.active {
            *b = IntroBullet {
                x: mx,
                y: my,
                vx: dx * norm * BULLET_SPEED,
                vy: dy * norm * BULLET_SPEED,
                active: true,
                _p0: 0,
                _p1: 0,
                _p2: 0,
            };
            p.fire_timer = FIRE_RATE;
            spawn_vfx(vfx, VFX_PEASHOT_MUZZLE, mx, my, p.facing);
            return;
        }
    }
}

fn fire_ex(p: &mut IntroPlayer, ex_bullets: &mut [IntroExBullet; MAX_INTRO_EX]) {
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

fn land_on(p: &mut IntroPlayer, vfx: &mut [IntroVfx; MAX_INTRO_VFX], surface_y: f32) {
    if !p.grounded {
        p.sfx_flags |= SFX_LAND;
        spawn_vfx(vfx, VFX_GROUND_DUST, p.x, surface_y, 1);
    }
    p.y = surface_y;
    p.y_norm = 0.0;
    p.grounded = true;
    p.jump_holding = false;
    p.air_dash_used = false;
    p.dash_cooldown = 0.0;
    p.ex_air_able = true;
    p.parry_ready = true;
    p.parry_timer = 0.0;
}

fn player_height(p: &IntroPlayer) -> f32 {
    if p.ducking || p.dash_timer > 0.0 {
        44.0
    } else if !p.grounded {
        82.0
    } else {
        112.0
    }
}

#[allow(clippy::too_many_arguments)]
fn step_platform_player(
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
    if p.grounded {
        p.ex_air_able = true;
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
        update_vfx(vfx, dt, false);
        return;
    }

    if allow_shoot
        && p.dash_timer <= 0.0
        && p.super_meter >= EX_COST
        && (p.grounded || p.ex_air_able)
        && inp.ex_pressed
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
        if p.dash_timer <= DASH_TIME {
            p.x += (p.dash_dir as f32) * DASH_SPEED * dt;
        }
        p.dash_timer -= dt;
        if p.dash_timer <= 0.0 && p.grounded {
            p.dash_cooldown = DASH_COOLDOWN + dt;
        }
        resolve_horizontal(p, prev_x, HALF_W, min_x, max_x, solids);
        // Si sale de un borde durante dash en suelo, cae al terminar
        if p.grounded && !has_support_below(p.x, p.y, HALF_W, ground_y, solids, plats, p.drop_timer > 0.0) {
            p.grounded = false;
        }
        set_anim(p, 4, dt);
        update_vfx(vfx, dt, false);
        return;
    }

    // 3. Lock / Duck / Horizontal run
    p.locked = inp.lock_held && p.grounded;
    let prev_ducking = p.ducking;
    p.ducking = inp.move_y < 0 && !p.locked && p.grounded;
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
    if on_one_way && inp.move_y < 0 && inp.jump_pressed {
        p.drop_timer = 0.22;
        p.grounded = false;
        p.ducking = false;
        p.jump_holding = false;
        p.y -= 4.0;
        p.y_norm = 0.12;
    } else if p.grounded && inp.jump_pressed {
        p.sfx_flags |= SFX_JUMP;
        p.grounded = false;
        p.jump_holding = true;
        p.jump_timer = dt;
        p.y_norm = JUMP_POWER;
    } else if !p.grounded && p.parry_ready && inp.jump_pressed {
        p.parry_ready = false;
        p.parry_timer = PARRY_DURATION;
        p.jump_holding = false;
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
        if p.y_norm >= 0.0 {
            let mut best_y: Option<f32> = None;
            if p.y <= ground_y {
                best_y = Some(ground_y);
            }
            for sb in solids {
                if p.x + HALF_W > sb.x0 && p.x - HALF_W < sb.x1 && prev_y >= sb.y1 - 6.0 && p.y <= sb.y1 {
                    best_y = Some(match best_y {
                        Some(by) => by.max(sb.y1),
                        None => sb.y1,
                    });
                }
            }
            if p.drop_timer <= 0.0 {
                for pl in plats {
                    if p.x + HALF_W > pl.x0 && p.x - HALF_W < pl.x1 && prev_y >= pl.y - 6.0 && p.y <= pl.y {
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

    p.is_shooting = allow_shoot && inp.shoot_held;
    if p.is_shooting {
        fire_peashot(p, bullets, vfx);
    }

    // 6. Animacion exacta de Cuphead
    let new_anim: u8 = if p.parry_timer > 0.0 {
        8
    } else if !p.grounded {
        2
    } else if p.ducking {
        if p.is_shooting { 13 } else if p.duck_trans_timer > 0.0 { 31 } else { 3 }
    } else if !p.locked && inp.move_x != 0 {
        if p.turn_timer > 0.0 {
            if p.is_shooting { 33 } else { 32 }
        } else if p.is_shooting {
            if p.aim_y > 0 { 12 } else { 11 }
        } else {
            1
        }
    } else if p.is_shooting {
        match (p.aim_y.signum(), p.aim_x == 0) {
            (1, true) => 6,
            (1, false) => 7,
            (-1, true) => 14,
            (-1, false) => 15,
            _ => 5,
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

fn resolve_horizontal(p: &mut IntroPlayer, prev_x: f32, half_w: f32, min_x: f32, max_x: f32, solids: &[SolidBox]) {
    let ph = player_height(p);
    let py0 = p.y + 4.0;
    let py1 = p.y + ph;
    for sb in solids {
        if py1 > sb.y0 && py0 < sb.y1 && p.x + half_w > sb.x0 && p.x - half_w < sb.x1 {
            if prev_x <= sb.x0 {
                p.x = sb.x0 - half_w;
            } else if prev_x >= sb.x1 {
                p.x = sb.x1 + half_w;
            } else if (p.x - sb.x0).abs() < (p.x - sb.x1).abs() {
                p.x = sb.x0 - half_w;
            } else {
                p.x = sb.x1 + half_w;
            }
        }
    }
    p.x = p.x.clamp(min_x, max_x);
}

fn has_support_below(
    x: f32,
    y: f32,
    half_w: f32,
    ground_y: f32,
    solids: &[SolidBox],
    plats: &[OneWayPlat],
    dropping: bool,
) -> bool {
    if (y - ground_y).abs() <= 2.5 {
        return true;
    }
    for sb in solids {
        if x + half_w > sb.x0 && x - half_w < sb.x1 && (y - sb.y1).abs() <= 2.5 {
            return true;
        }
    }
    if !dropping {
        for pl in plats {
            if x + half_w > pl.x0 && x - half_w < pl.x1 && (y - pl.y).abs() <= 2.5 {
                return true;
            }
        }
    }
    false
}

fn is_on_one_way(x: f32, y: f32, half_w: f32, plats: &[OneWayPlat]) -> bool {
    for pl in plats {
        if x + half_w > pl.x0 && x - half_w < pl.x1 && (y - pl.y).abs() <= 2.5 {
            return true;
        }
    }
    false
}

fn step_projectiles(
    bullets: &mut [IntroBullet; MAX_INTRO_BULLETS],
    ex_bullets: &mut [IntroExBullet; MAX_INTRO_EX],
    dt: f32,
    min_x: f32,
    max_x: f32,
) {
    for b in bullets.iter_mut() {
        if !b.active {
            continue;
        }
        b.x += b.vx * dt;
        b.y += b.vy * dt;
        if b.x < min_x - 80.0 || b.x > max_x + 80.0 || b.y < -420.0 || b.y > 540.0 {
            b.active = false;
        }
    }

    for ex in ex_bullets.iter_mut() {
        if !ex.active {
            continue;
        }
        ex.anim_time += dt;
        if ex.dead {
            if ex.anim_time >= 0.375 {
                ex.active = false;
            }
            continue;
        }
        if ex.hit_cd > 0.0 {
            ex.hit_cd = (ex.hit_cd - dt).max(0.0);
        }
        if ex.freeze_timer > 0.0 {
            ex.freeze_timer = (ex.freeze_timer - dt).max(0.0);
            continue;
        }
        ex.x += ex.vx * dt;
        ex.y += ex.vy * dt;
        if ex.x < min_x - 120.0 || ex.x > max_x + 120.0 || ex.y < -460.0 || ex.y > 580.0 {
            ex.active = false;
        }
    }
}

// =========================================================================
// ELDER KETTLE'S HOUSE (scene_level_house_elder_kettle.unity)
// =========================================================================

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn house_init(state: *mut HouseState, seed: u32, spawn_mode: u8) {
    if state.is_null() {
        return;
    }
    let (sx, first_visit) = match spawn_mode {
        1 => (-60.0, false),  // regreso desde Tutorial (frente a la mesa)
        2 => (-520.0, false), // entrando desde Inkwell Isle 1 (junto a la puerta)
        _ => (-400.0, true),  // inicio de partida nueva (playerOne = -400, -239)
    };
    let mut init = HouseState {
        player: init_player(sx, HOUSE_GROUND_Y, seed),
        bullets: [empty_bullet(); MAX_INTRO_BULLETS],
        ex_bullets: [empty_ex(); MAX_INTRO_EX],
        vfx: [empty_vfx(); MAX_INTRO_VFX],
        ek_anim_time: 0.0,
        notes_anim_time: 0.0,
        dialogue_active: first_visit,
        dialogue_page: 0,
        prompt: HOUSE_PROMPT_NONE,
        action: HOUSE_ACT_NONE,
        can_shoot: !first_visit,
        house_sfx: if first_visit { HOUSE_SFX_TALK } else { 0 },
        _h0: 0,
        _h1: 0,
    };
    init.player.facing = 1;
    unsafe {
        core::ptr::write(state, init);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn house_update(state: *mut HouseState, input: *const InputState, interact_pressed: bool, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let s = unsafe { &mut *state };
    let inp = unsafe { &*input };

    s.action = HOUSE_ACT_NONE;
    s.house_sfx = 0;
    s.ek_anim_time += dt;
    s.notes_anim_time += dt;

    let confirm = interact_pressed || inp.jump_pressed;

    // Mientras Elder Kettle habla, Cuphead escucha y [Z]/Enter avanza las 3 paginas
    if s.dialogue_active {
        s.player.sfx_flags = 0;
        s.player.is_shooting = false;
        s.player.world_time += dt;
        set_anim(&mut s.player, 0, dt);
        update_vfx(&mut s.vfx, dt, false);
        if confirm {
            if s.dialogue_page < 2 {
                s.dialogue_page += 1;
                s.house_sfx |= HOUSE_SFX_TALK;
                if s.dialogue_page == 1 && !s.can_shoot {
                    s.can_shoot = true;
                    s.house_sfx |= HOUSE_SFX_POTION;
                    spawn_vfx(&mut s.vfx, VFX_EX_CHARGE, s.player.x, s.player.y + 65.0, s.player.facing);
                }
            } else {
                s.dialogue_active = false;
                s.dialogue_page = 0;
            }
        }
        return;
    }

    // Zonas interactivas exactas de scene_level_house_elder_kettle.unity
    let px = s.player.x;
    s.prompt = if (px - (-603.4)).abs() <= 100.0 {
        HOUSE_PROMPT_EXIT
    } else if (px - (-60.0)).abs() <= 90.0 {
        HOUSE_PROMPT_TUTORIAL
    } else if (px - 432.4).abs() <= 115.0 {
        HOUSE_PROMPT_TALK
    } else {
        HOUSE_PROMPT_NONE
    };

    if s.prompt != HOUSE_PROMPT_NONE && s.player.grounded && confirm {
        s.player.sfx_flags = 0;
        s.player.is_shooting = false;
        match s.prompt {
            HOUSE_PROMPT_EXIT => {
                s.action = HOUSE_ACT_EXIT_WORLDMAP;
                return;
            }
            HOUSE_PROMPT_TUTORIAL => {
                s.action = HOUSE_ACT_ENTER_TUTORIAL;
                return;
            }
            HOUSE_PROMPT_TALK => {
                s.dialogue_active = true;
                s.dialogue_page = 0;
                s.house_sfx |= HOUSE_SFX_TALK;
                s.player.facing = 1;
                return;
            }
            _ => {}
        }
    }

    step_platform_player(
        &mut s.player,
        &mut s.bullets,
        &mut s.ex_bullets,
        &mut s.vfx,
        inp,
        dt,
        HOUSE_GROUND_Y,
        HOUSE_MIN_X,
        HOUSE_MAX_X,
        &[],
        &[],
        s.can_shoot,
    );
    step_projectiles(&mut s.bullets, &mut s.ex_bullets, dt, HOUSE_MIN_X, HOUSE_MAX_X);
}

// =========================================================================
// TUTORIAL LEVEL (scene_level_tutorial.unity)
// =========================================================================

fn tutorial_solids(pyramid_alive: bool) -> [SolidBox; 7] {
    let plinth = if pyramid_alive {
        // tutorial_plynth_before_pyramid_is_destroyed + tutorial_pyramid_topper
        SolidBox { x0: 3599.0, x1: 3815.0, y0: -525.0, y1: 202.0 }
    } else {
        // tutorial_plynth_after_pyramid_is_destroyed
        SolidBox { x0: 3602.0, x1: 3816.0, y0: -403.0, y1: -37.6 }
    };
    [
        SolidBox { x0: 956.0, x1: 1198.0, y0: -370.0, y1: -107.0 },   // tutorial_cube_1
        SolidBox { x0: 1617.0, x1: 1838.0, y0: -440.0, y1: 107.4 },   // tutorial_cylinder_1
        SolidBox { x0: 2189.0, x1: 2423.0, y0: 166.4, y1: 486.0 },    // Wall_Collider (techo sobre plataforma)
        plinth,                                                        // Plinth / Pyramid
        SolidBox { x0: 4785.0, x1: 5016.0, y0: -430.0, y1: 81.4 },    // tutorial_cylinder_2
        SolidBox { x0: 5006.0, x1: 5248.0, y0: -370.0, y1: -107.0 },  // tutorial_cube_2
        SolidBox { x0: 6647.0, x1: 6889.0, y0: -370.0, y1: -107.0 },  // tutorial_cube_3
    ]
}

const TUTORIAL_PLATS: [OneWayPlat; 1] = [
    OneWayPlat { x0: 1819.0, x1: 2219.0, y: 107.4 }, // Platform_Collider (descendible con Abajo + Z)
];

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn tutorial_init(state: *mut TutorialState, seed: u32) {
    if state.is_null() {
        return;
    }
    let init = TutorialState {
        player: init_player(-350.0, TUT_GROUND_Y, seed),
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

fn apply_parry_success(p: &mut IntroPlayer, vfx: &mut [IntroVfx; MAX_INTRO_VFX], px: f32, py: f32) {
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
pub extern "C" fn tutorial_update(state: *mut TutorialState, input: *const InputState, interact_pressed: bool, dt: f32) {
    if state.is_null() || input.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let dt = dt.min(0.1);
    let s = unsafe { &mut *state };
    let inp = unsafe { &*input };

    s.action = TUT_ACT_NONE;
    s.tut_sfx = 0;

    // Puerta de salida al final del tutorial (Plaforms/Door en x = 7502)
    s.prompt_exit = (s.player.x - TUT_DOOR_X).abs() <= 165.0 && (s.player.y - TUT_GROUND_Y).abs() <= 80.0;
    if s.prompt_exit && s.player.grounded && (interact_pressed || inp.jump_pressed) {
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
                s.player.super_meter = (s.player.super_meter + 0.5).min(SUPER_METER_MAX);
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

    step_projectiles(&mut s.bullets, &mut s.ex_bullets, dt, TUT_MIN_X, TUT_MAX_X);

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

    // Camara horizontal suave (CupheadLevelCamera Mode.TrapBox/Lerp)
    let target_cam = s.player.x.clamp(TUT_CAM_MIN_X, TUT_CAM_MAX_X);
    let cam_t = (dt * 6.0).min(1.0);
    s.cam_x += (target_cam - s.cam_x) * cam_t;
    s.cam_x = s.cam_x.clamp(TUT_CAM_MIN_X, TUT_CAM_MAX_X);
}
