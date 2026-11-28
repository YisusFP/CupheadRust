// Extraido de mod.rs (sin cambios de logica).
use super::*;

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
pub(super) fn step_knockout(state: &mut GameState, s: &mut SlimeState, dt: f32) {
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
