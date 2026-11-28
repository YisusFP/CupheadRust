//! 'Ruse of an Ooze' (Goopy Le Grande) — Inkwell Isle One.
//!
//! Referencias del codigo original:
//! - `SlimeLevel.cs` (fases y transiciones)
//! - `SlimeLevelSlime.cs` (saltos, punetazos, transformacion y muerte)
//! - `SlimeLevelTombstone.cs` (lapida que aplasta al slime grande)
//! - `LevelProperties.cs` -> `LevelProperties.Slime.GetMode(Level.Mode.Normal)`
//! - `scene_level_slime.unity` (posiciones, colliders y radios)
#![allow(dead_code)] // los ids A_* documentan el contrato con plataform_pc/slime_atlas.h
pub mod body;
pub mod tombstone;

use crate::rng::next_rand;
use crate::types::*;

// --- Valores exactos de LevelProperties.Slime.GetMode(Level.Mode.Normal) ---
pub const SLIME_HP: f32 = 1200.0;
pub const SLIME_BIG_TRIGGER: f32 = 0.76; // timeline.Event("BigSlime", 0.76)
pub const SLIME_TOMB_TRIGGER: f32 = 0.31; // timeline.Event("Tombstone", 0.31)

// SlimeLevelSlime.State
pub const SUB_INTRO: u8 = 0;
pub const SUB_SQUISH: u8 = 1;
pub const SUB_AIR: u8 = 2;
pub const SUB_PUNCH: u8 = 3;
pub const SUB_MORPH: u8 = 4;
pub const SUB_DYING: u8 = 5;
pub const SUB_TAKEOFF: u8 = 6;

// SlimeLevelTombstone.State
pub const TOMB_FALL: u8 = 10;
pub const TOMB_MOVE: u8 = 11;
pub const TOMB_CENTER: u8 = 12;
pub const TOMB_SMASH: u8 = 13;

pub const MODE_SMALL: u8 = 0;
pub const MODE_BIG: u8 = 1;
pub const MODE_TOMB: u8 = 2;

// Ids de SLIME_ANIMS. Deben coincidir con el enum generado en plataform_pc/slime_atlas.h
// (tools/pack_slime_atlas.py recorre SMALL_CLIPS, BIG_CLIPS, TOMB_CLIPS, QMARK_CLIPS, SHADOW_CLIPS).
pub const A_SMALL_SQUISH_START: u8 = 0;
pub const A_SMALL_SQUISH_LOOP: u8 = 1;
pub const A_SMALL_SQUISH_END: u8 = 2;
pub const A_SMALL_JUMP_UP: u8 = 3;
pub const A_SMALL_JUMP_UP_TURN: u8 = 4;
pub const A_SMALL_AIR_DOWN: u8 = 5;
pub const A_SMALL_AIR_DOWN_TURN: u8 = 6;
pub const A_SMALL_APEX: u8 = 7;
pub const A_SMALL_PUNCH_START: u8 = 8;
pub const A_SMALL_PUNCH_START_TURN: u8 = 9;
pub const A_SMALL_PUNCH_PRE: u8 = 10;
pub const A_SMALL_PUNCH_HOLD: u8 = 11;
pub const A_SMALL_PUNCH_CLIP: u8 = 12;
pub const A_SMALL_PUNCH_END: u8 = 13;
pub const A_SMALL_INTRO: u8 = 14;
pub const A_SMALL_IDLE: u8 = 15;
pub const A_SMALL_TRANSFORM: u8 = 16;
pub const A_BIG_SQUISH_START: u8 = 17;
pub const A_BIG_SQUISH_LOOP: u8 = 18;
pub const A_BIG_SQUISH_END: u8 = 19;
pub const A_BIG_JUMP_UP: u8 = 20;
pub const A_BIG_JUMP_UP_TURN: u8 = 21;
pub const A_BIG_AIR_DOWN: u8 = 22;
pub const A_BIG_AIR_DOWN_TURN: u8 = 23;
pub const A_BIG_APEX: u8 = 24;
pub const A_BIG_PUNCH_START: u8 = 25;
pub const A_BIG_PUNCH_START_TURN: u8 = 26;
pub const A_BIG_PUNCH_PRE: u8 = 27;
pub const A_BIG_PUNCH_HOLD: u8 = 28;
pub const A_BIG_PUNCH_END: u8 = 29;
pub const A_BIG_PUNCH_BLINK: u8 = 30;
pub const A_BIG_PUNCH_BLINK_TURN: u8 = 31;
pub const A_BIG_PUNCH: u8 = 32;
pub const A_BIG_DEATH_GROUND: u8 = 33;
pub const A_BIG_DEATH_FALLING: u8 = 34;
pub const A_BIG_DEATH_LOOP: u8 = 35;
pub const A_BIG_EXPLODE: u8 = 36;
pub const A_TOMB_LAND: u8 = 37;
pub const A_TOMB_MOVE_LEFT_START: u8 = 38;
pub const A_TOMB_MOVE_LEFT: u8 = 39;
pub const A_TOMB_MOVE_RIGHT_START: u8 = 40;
pub const A_TOMB_MOVE_RIGHT: u8 = 41;
pub const A_TOMB_TURN_LR: u8 = 42;
pub const A_TOMB_TURN_RL: u8 = 43;
pub const A_TOMB_SMASH_START: u8 = 44;
pub const A_TOMB_SMASH_PRE: u8 = 45;
pub const A_TOMB_SMASH: u8 = 46;
pub const A_TOMB_DEATH: u8 = 47;
pub const A_TOMB_DUST_START: u8 = 48;
pub const A_TOMB_DUST_LOOP: u8 = 49;
pub const A_TOMB_DUST_END: u8 = 50;
pub const A_TOMB_DUST_START_END: u8 = 51;
pub const A_TOMB_DIRT: u8 = 52;
pub const A_TOMB_SLAM_FRONT: u8 = 53;
pub const A_TOMB_SLAM_BACK: u8 = 54;
pub const A_QMARK_A_START: u8 = 55;
pub const A_QMARK_A_LOOP: u8 = 56;
pub const A_QMARK_A_END: u8 = 57;
pub const A_QMARK_B_START: u8 = 58;
pub const A_QMARK_B_LOOP: u8 = 59;
pub const A_QMARK_B_END: u8 = 60;
pub const A_QMARK_C_START: u8 = 61;
pub const A_QMARK_C_LOOP: u8 = 62;
pub const A_QMARK_C_END: u8 = 63;
pub const A_SHADOW: u8 = 64;

// Patrones de salto (patternString de cada estado)
pub const PATTERN_MAIN: &str = "HJ,LJ,HJ,LJ,D.5, LJ,RJ,HJ,LJ,HJ,LJ,LJ,HJ,RJ,LJ,LJ";
pub const PATTERN_BIG: &str = "HJ,HJ,LJ,HJ,RJ,LJ,D.5, LJ,HL,LJ,RJ,HJ,LJ,LJ,HJ,LJ,LJ";

pub fn rand01(rng: &mut u32) -> f32 {
    (next_rand(rng) & 0xFFFF) as f32 / 65535.0
}

pub fn rand_range(rng: &mut u32, min: f32, max: f32) -> f32 {
    min + (max - min) * rand01(rng)
}

// MinMax.RandomInt -> Random.Range((int)min, (int)max) con max EXCLUSIVO
pub fn rand_int(rng: &mut u32, min: i32, max_exclusive: i32) -> i32 {
    if max_exclusive <= min {
        return min;
    }
    min + (next_rand(rng) % (max_exclusive - min) as u32) as i32
}

pub fn rand_bool(rng: &mut u32) -> bool {
    next_rand(rng) & 1 == 1
}

pub fn parse_pattern(s: &str, pattern: &mut [u8; 24], delay: &mut [f32; 24]) -> u8 {
    let mut n = 0usize;
    for token in s.split(',') {
        let token = token.trim();
        if token.is_empty() || n >= pattern.len() {
            continue;
        }
        let bytes = token.as_bytes();
        pattern[n] = bytes[0];
        delay[n] = if bytes[0] == b'D' {
            token[1..].trim().parse::<f32>().unwrap_or(0.5)
        } else {
            0.0
        };
        n += 1;
    }
    n as u8
}



pub fn init(state: &mut GameState) {
    let mut s: SlimeState = unsafe { core::mem::zeroed() };
    s.mode = MODE_SMALL;
    s.sub = SUB_INTRO;
    s.anim = A_SMALL_INTRO;
    s.facing = -1; // mira a Cuphead, que empieza a la izquierda
    s.ground_delay = 0.2;
    s.first_time = true;
    s.jumps_before_punch = 3;
    s.tomb_offset_idx = rand_int(&mut state.rng, 0, 6) as u8;
    s.pattern_len = parse_pattern(PATTERN_MAIN, &mut s.pattern, &mut s.pattern_delay);
    s.tomb_attack_delay = rand_range(&mut state.rng, 2.0, 4.0);
    state.slime = s;
    state.enemy = Enemy {
        alive: true,
        x: 369.0, // scene_level_slime.unity: raiz del slime pequeno
        y: SLIME_GROUND_Y,
        half_w: 80.0,
        half_h: 80.0,
        hp: SLIME_HP,
        max_hp: SLIME_HP,
        hit_flash: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        shot_fired: false,
        burst_index: 0,
        phase: 0,
        beam_vx: 0.0,
        beam_vy: 0.0,
    };
}

// Durante las tarjetas READY?/WALLOP! el Animator original ya corre Intro -> Intro_Loop.
pub fn update_battle_intro(state: &mut GameState, dt: f32) {
    let mut s = state.slime;
    if s.mode == MODE_SMALL && s.sub == SUB_INTRO {
        if s.intro_timer == 0.0 {
            // evento IntroAudio (slime_small_intro_anim + slime_tiphat) al empezar el clip
            s.sfx_flags |= SLIME_SFX_INTRO;
        }
        s.intro_timer += dt;
        s.anim_time += dt;
        if s.anim == A_SMALL_INTRO && s.anim_time >= 3.2083335 {
            s.anim = A_SMALL_IDLE;
            s.anim_time = 0.0;
        }
    }
    state.slime = s;
}

pub fn update(state: &mut GameState, dt: f32) {
    let mut s = state.slime;

    if s.fx_explode_t > 0.0 {
        s.fx_explode_t += dt;
        if s.fx_explode_t >= 1.0833334 {
            s.fx_explode_t = 0.0;
        }
    }
    if s.fx_slam_t > 0.0 {
        s.fx_slam_t += dt;
        if s.fx_slam_t >= 1.0833334 {
            s.fx_slam_t = 0.0;
        }
    }
    if s.fx_dust_t > 0.0 {
        s.fx_dust_t += dt;
    }
    if s.land_puff_t > 0.0 {
        s.land_puff_t += dt;
        if s.land_puff_t >= 1.0833334 {
            s.land_puff_t = 0.0;
        }
    }
    if state.enemy.hit_flash > 0.0 {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
    }

    if state.level_won {
        step_knockout(state, &mut s, dt);
        state.slime = s;
        return;
    }

    match s.mode {
        MODE_TOMB => tombstone::update(state, &mut s, dt),
        _ => body::update(state, &mut s, dt),
    }
    state.slime = s;
}

// LevelBossDeathExploder + LevelEnd.win_cr: una explosion cada 0.3s con sacudida y flash.
fn step_knockout(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.ko_timer += dt;
    s.anim_time += dt;
    s.death_timer += dt;
    if s.die_on_land {
        // El KO empezo en el aire: AirDeath sigue cayendo antes de morir en tierra.
        s.vy = s.vy.min(0.0);
        s.vy -= s.gravity.max(6500.0) * dt;
        state.enemy.y += s.vy * dt;
        if state.enemy.y <= state.ground_y {
            state.enemy.y = state.ground_y;
            s.in_air = false;
            s.die_on_land = false;
            s.anim = A_BIG_DEATH_GROUND;
            s.anim_time = 0.0;
            s.death_timer = 0.0;
        }
    } else if s.mode != MODE_TOMB && s.anim == A_BIG_DEATH_GROUND && s.death_timer >= 0.5416666 {
        // Death_Ground -> Death_Loop
        s.anim = A_BIG_DEATH_LOOP;
        s.anim_time = 0.0;
        s.sfx_flags |= SLIME_SFX_BIG_DEATH;
    }
    if s.ko_burst < 9 && s.ko_timer >= 0.30 {
        s.ko_timer -= 0.30;
        s.ko_burst += 1;
        let ox = rand_range(&mut state.vfx_rng, -120.0, 120.0);
        let oy = rand_range(&mut state.vfx_rng, -40.0, 160.0);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, state.enemy.x + ox, state.enemy.y + oy,
                              0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.40);
        state.enemy.hit_flash = 0.125;
        if s.ko_burst == 1 {
            state.sfx_flags |= SFX_BOSS_EXPLO;
        }
    }
}




pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || !state.enemy.alive {
        return;
    }
    state.enemy.hp -= dmg;
    if state.enemy.hp <= 0.0 {
        state.enemy.hp = 0.0;
        on_knockout(state);
        return;
    }
    let frac = state.enemy.hp / SLIME_HP;
    if state.slime.mode == MODE_SMALL && frac <= SLIME_BIG_TRIGGER {
        // SlimeLevel.OnStateChanged(BigSlime) -> smallSlime.Transform()
        state.slime.wants_transform = true;
    } else if state.slime.mode == MODE_BIG && frac <= SLIME_TOMB_TRIGGER && state.slime.sub != SUB_DYING {
        // SlimeLevel.OnStateChanged(Tombstone) -> bigSlime.DeathTransform()
        state.slime.wants_transform = true;
        if state.slime.in_air {
            state.slime.die_on_land = true;
        } else {
            body::begin_big_death(&mut state.slime);
        }
    }
}

pub fn on_knockout(state: &mut GameState) {
    state.level_won = true;
    state.is_shooting = false;
    let mut s = state.slime;
    s.ko_timer = 0.0;
    s.ko_burst = 0;
    s.death_timer = 0.0;
    s.punch_damage = false;
    s.tomb_damage = false;
    s.qmarks_on = false;
    if s.mode == MODE_TOMB {
        s.anim = A_TOMB_DEATH;
        s.anim_time = 0.0;
        s.sfx_flags |= SLIME_SFX_TOMB_DEATH;
    } else if s.mode == MODE_BIG {
        // WinInstantly() -> Die(false) -> GroundDeath/AirDeath (solo el grande tiene esos estados)
        s.sub = SUB_DYING;
        if s.in_air {
            s.die_on_land = true;
            s.anim = A_BIG_DEATH_FALLING;
        } else {
            s.anim = A_BIG_DEATH_GROUND;
        }
        s.anim_time = 0.0;
    }
    // En modo pequeno el controlador no tiene estados de muerte (AbstractLevelProperties.WinInstantly
    // deja el cuerpo con su animacion actual mientras LevelBossDeathExploder lo revienta).
    state.slime = s;
}

// CircleCollider2D de scene_level_slime.unity (offset/radio por fase)
pub fn hurtbox_circle(state: &GameState) -> (f32, f32, f32) {
    let s = &state.slime;
    match s.mode {
        MODE_TOMB => (state.enemy.x, s.tomb_y + 170.0, 100.0),
        MODE_BIG => (state.enemy.x, state.enemy.y + 130.0, 160.0),
        _ => (state.enemy.x, state.enemy.y + 75.0, 80.0),
    }
}

pub fn vulnerable(state: &GameState) -> bool {
    if !state.enemy.alive || state.level_won {
        return false;
    }
    let s = &state.slime;
    if s.mode != MODE_TOMB && s.sub == SUB_DYING {
        return false; // cuerpo muriendo/morph: el timeline ya no otorga otra fase
    }
    if s.mode == MODE_TOMB && s.sub == TOMB_SMASH {
        // anim_level_slime_tombstone_smash.anim: DisableDamageReceiver @0.125, Enable @0.5
        let smash_t = s.timer - 0.475;
        if smash_t >= 0.125 && smash_t <= 0.5 {
            return false;
        }
    }
    true
}

pub fn circle_hits(state: &GameState, cx: f32, cy: f32, r: f32) -> bool {
    let (ex, ey, er) = hurtbox_circle(state);
    let dx = cx - ex;
    let dy = cy - ey;
    let rr = er + r;
    dx * dx + dy * dy < rr * rr
}

fn circle_hits_player_box(cx: f32, cy: f32, r: f32, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let dx = ((cx - px).abs() - phw).max(0.0);
    let dy = ((cy - py).abs() - phh).max(0.0);
    dx * dx + dy * dy <= r * r
}

// Signos de interrogacion (Spiker): CircleCollider2D r=28 y DamageDealer con _canParry=1.
pub const QMARK_POS: [(f32, f32); 3] = [(-209.0, 226.4), (0.0, 403.0), (209.0, 226.4)];
pub const QMARK_RADIUS: f32 = 28.0;

pub fn qmark_active(state: &GameState, i: usize) -> bool {
    let s = &state.slime;
    i < 3
        && s.mode != MODE_TOMB
        && s.sub == SUB_MORPH
        && s.qmarks_on
        && (s.qmark_gone & (1u8 << i)) == 0
}

pub fn qmark_center(state: &GameState, i: usize) -> (f32, f32) {
    (state.enemy.x + QMARK_POS[i].0, state.ground_y + QMARK_POS[i].1)
}

pub fn qmark_hits_player(state: &GameState, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    for i in 0..3 {
        if !qmark_active(state, i) {
            continue;
        }
        let (cx, cy) = qmark_center(state, i);
        if circle_hits_player_box(cx, cy, QMARK_RADIUS, px, py, phw, phh) {
            return true;
        }
    }
    false
}

// Parry sobre un signo: misma recompensa que parriar un proyectil (PlayerParryEffect).
pub fn try_parry_qmark(state: &mut GameState, player_cy: f32) -> bool {
    if state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }
    for i in 0..3 {
        if !qmark_active(state, i) {
            continue;
        }
        let (cx, cy) = qmark_center(state, i);
        let dx = cx - state.x;
        let dy = cy - player_cy;
        let reach = PARRY_RADIUS + QMARK_RADIUS;
        if dx * dx + dy * dy > reach * reach {
            continue;
        }
        state.sfx_flags |= SFX_PARRY;
        state.slime.qmark_gone |= 1u8 << i;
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
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, cx, cy, 0.0, 0.0, 0.0, 0.0, 1);
        return true;
    }
    false
}

// El punetazo NO tiene hitbox extendida en la escena original: `ArmCollider` es un
// BoxCollider2D de 1x1 en (0,0) con DamageReceiverChild (hurtbox), no un DamageDealer.
// Solo el cuerpo (CircleCollider2D) y los signos de interrogacion danan al jugador.
pub fn contact_hits_player(state: &GameState, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let s = &state.slime;
    if !state.enemy.alive || state.level_won {
        return false;
    }
    if s.mode == MODE_TOMB {
        // La lapida solo dana durante el golpe (OnCollisionPlayer exige dealDamage).
        if s.sub != TOMB_SMASH || !s.tomb_damage {
            return false;
        }
        return (px - state.enemy.x).abs() < 280.0 + phw && py < SLIME_GROUND_Y + 200.0 + phh;
    }
    if qmark_hits_player(state, px, py, phw, phh) {
        return true;
    }
    let (ex, ey, er) = hurtbox_circle(state);
    circle_hits_player_box(ex, ey, er, px, py, phw, phh)
}

