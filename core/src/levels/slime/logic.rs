// Extraido de mod.rs (sin cambios de logica).
use super::*;

/// Adelanto del clip Intro respecto al inicio de las tarjetas (3.4667 - 2.8167 s, ver init()).
pub const INTRO_ANIM_LEAD: f32 =
    0.4 + 0.6 + 0.25 + 0.25 + 1.0 + 0.916_666_7 + 3.0 / 60.0 - (INTRO_CARD_START + INTRO_READY_LEN);

// OnEffectComplete de cada prefab: ahi desaparece, aunque su clip siga.
const EXPLODE_LEN: f32 = 0.6666667; // Slime_Explode
const SLAM_DUST_LEN: f32 = 0.7083333; // Slime_Tombstone_Slam_Dust_Front; el de atras acaba antes (0.5417)
const LAND_DUST_LEN: f32 = 1.5833334; // Slime_TombstoneDust

pub fn init(state: &mut GameState) {
    let mut s: SlimeState = unsafe { core::mem::zeroed() };
    s.mode = MODE_SMALL;
    s.sub = SUB_INTRO;
    s.anim = A_SMALL_INTRO;
    // El Animator del slime arranca con la escena, antes que las tarjetas: como en FlyingBlimpLevel
    // (LADY_LEAD, medido en Steam) van 3.4667 s hasta Level.Started y el port solo cuenta 2.8167 s
    // (INTRO_CARD_START + INTRO_READY_LEN). Steam: en el cuadro 0 ya esta en Intro_Loop.
    s.anim_time = INTRO_ANIM_LEAD;
    s.facing = -1; // mira a Cuphead, que empieza a la izquierda
    s.ground_delay = 0.2;
    s.first_time = true;
    s.jumps_before_punch = 3; // Main.bigSlimeInitialJumpPunchCount de Regular; apply_difficulty lo ajusta
    // SlimeLevelTombstone.StartIntro y move_cr eligen el offset y la espera
    // al entrar en la fase. Sortearlos aqui tambien altera el primer jump_cr.
    s.pattern_len = parse_pattern(PATTERN_MAIN, &mut s.pattern, &mut s.pattern_delay);
    state.slime = s;
    state.enemy = Enemy {
        alive: true,
        x: 369.0, // scene_level_slime.unity: raiz del slime pequeno
        y: SLIME_BOSS_Y,
        half_w: 80.0,
        half_h: 80.0,
        hp: SLIME_HP,
        max_hp: SLIME_HP,
        hit_flash: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        shot_fired: false,
        flash_again: false,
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
            s.anim_time -= 3.2083335; // Intro -> Intro_Loop por exitTime: conserva el sobrante
        }
    }
    state.slime = s;
}

pub fn update(state: &mut GameState, dt: f32) {
    let mut s = state.slime;

    if s.fx_explode_t > 0.0 {
        s.fx_explode_t += dt;
        if s.fx_explode_t >= EXPLODE_LEN {
            s.fx_explode_t = 0.0;
        }
    }
    if s.fx_slam_t > 0.0 {
        s.fx_slam_t += dt;
        if s.fx_slam_t >= SLAM_DUST_LEN {
            s.fx_slam_t = 0.0;
        }
    }
    if s.fx_dust_t > 0.0 && s.held == 0 {
        s.fx_dust_t += dt; // hijos del Animator de la lapida
    }
    if s.land_puff_t > 0.0 {
        s.land_puff_t += dt;
        if s.land_puff_t >= LAND_DUST_LEN {
            s.land_puff_t = 0.0;
        }
    }
    crate::levels::hit_flash::fade(&mut state.enemy, dt);

    // La caida de la lapida es un TweenPositionY: no mira la pausa.
    if crate::levels::hit_pause::step(&mut s.held) && s.sub != TOMB_FALL {
        step_held(state, &mut s, dt);
        state.slime = s;
        return;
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

/// OnEffectComplete de cada polvo de aterrizaje: Slime_Small_Dust A y B, Slime_Big_Dust A y B.
pub const DUST_LEN: [f32; 4] = [0.25, 0.375, 0.666_666_7, 0.416_666_66];

/// dustPrefab.Create(transform.position): Effect sortea el clip (A o B) y el espejo (randomMirrorX).
pub(super) fn spawn_dust(state: &mut GameState, big: bool) {
    let variant = big as u8 * 2 + rand_bool(&mut state.vfx_rng) as u8;
    let side = if rand_bool(&mut state.vfx_rng) { 1 } else { -1 };
    crate::vfx::spawn_vfx(state, VFX_SLIME_DUST, variant, state.enemy.x, SLIME_BOSS_Y, 0.0, 0.0, 0.0, 0.0, side);
}

/// CupheadLevelCamera.UpdateModeRelative: Level.bounds +-658 y camara con limites +-680 (se mueve +-40).
pub fn camera_target(state: &GameState) -> f32 {
    (state.x / SLIME_BOUND_X).clamp(-1.0, 1.0) * 40.0
}

/// Animator apagado y `hitPauseCoefficient` en 0: solo avanzan las esperas de las corrutinas.
fn step_held(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    if state.level_won {
        step_bursts(state, s, dt);
        return;
    }
    match s.sub {
        SUB_SQUISH if s.anim == A_SMALL_SQUISH_LOOP || s.anim == A_BIG_SQUISH_LOOP => s.squish_held += 1,
        SUB_PUNCH if body::punch_waits(s) => s.timer += dt,
        SUB_MORPH if s.qmarks_on => s.qmark_timer += dt,
        SUB_DYING if s.anim == A_BIG_DEATH_LOOP => s.death_timer += dt,
        TOMB_MOVE => s.tomb_attack_timer += dt,
        TOMB_SMASH if s.anim == A_TOMB_SMASH_PRE => s.timer += dt,
        _ => {}
    }
}

// LevelBossDeathExploder + LevelEnd.win_cr: una explosion cada 0.3s con sacudida y flash.
pub(super) fn step_knockout(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.anim_time += dt;
    s.death_timer += dt;
    if s.die_on_land {
        // El KO empezo en el aire: AirDeath sigue cayendo antes de morir en tierra.
        s.vy = s.vy.min(0.0);
        s.vy -= s.gravity.max(6500.0) * dt;
        state.enemy.y += s.vy * dt;
        if state.enemy.y <= SLIME_BOSS_Y {
            state.enemy.y = SLIME_BOSS_Y;
            s.in_air = false;
            s.die_on_land = false;
            // airDeath_cr: dustPrefab + Shake(12.5, 0.5) + Continue -> Death_Loop (exitTime=0)
            spawn_dust(state, true);
            crate::vfx::trigger_shake(state, 12.5, 0.5);
            s.anim = A_BIG_DEATH_LOOP;
            s.anim_time = 0.0;
            s.death_timer = 0.0;
            s.sfx_flags |= SLIME_SFX_BIG_DEATH;
        }
    } else if s.mode != MODE_TOMB && s.anim == A_BIG_DEATH_GROUND && s.death_timer >= 0.5416666 {
        // Death_Ground -> Death_Loop
        s.anim = A_BIG_DEATH_LOOP;
        s.anim_time = 0.0;
        s.sfx_flags |= SLIME_SFX_BIG_DEATH;
    }
    step_bursts(state, s, dt);
}

fn step_bursts(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.ko_timer += dt;
    if s.ko_burst < 9 && s.ko_timer >= 0.30 {
        s.ko_timer -= 0.30;
        s.ko_burst += 1;
        let ox = rand_range(&mut state.vfx_rng, -120.0, 120.0);
        let oy = rand_range(&mut state.vfx_rng, -40.0, 160.0);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, state.enemy.x + ox, state.enemy.y + oy, 0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.40);
        crate::levels::hit_flash::hit(&mut state.enemy);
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
    let mut held = state.slime.held;
    crate::levels::hit_pause::hit(state, &mut held, dmg);
    state.slime.held = held;
    if state.enemy.hp <= 0.0 {
        state.enemy.hp = 0.0;
        on_knockout(state);
        return;
    }
    let p = mode_props(state);
    // AbstractLevelProperties.DealDamage: el estado cambia con `CurrentHealth / TotalHealth < healthTrigger`
    // (estricto): con 372/1200 = 0.31 exacto el grande sigue saltando (Steam 155128 f3386-f3433).
    let frac = state.enemy.hp / p.hp;
    if state.slime.mode == MODE_SMALL && frac < p.big_trigger {
        // SlimeLevel.OnStateChanged(BigSlime) -> smallSlime.Transform()
        state.slime.wants_transform = true;
    } else if state.slime.mode == MODE_BIG
        && p.tomb_trigger > 0.0
        && frac < p.tomb_trigger
        && state.slime.sub != SUB_DYING
    {
        // SlimeLevel.OnStateChanged(Tombstone) -> bigSlime.DeathTransform(). Simple no tiene este estado:
        // el grande sigue hasta 0 HP y muere con OnBossDeath -> Die(false) (on_knockout).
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
    // OnBossDeath: StopAllCoroutines + trigger Death; el clip Smash no sigue (si no, el render y los
    // colliders se quedan congelados en el golpe porque update() ya no avanza tomb_smash_timer).
    s.tomb_smash_timer = 0.0;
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
