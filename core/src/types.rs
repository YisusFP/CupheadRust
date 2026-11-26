//const de movimiento y arena (scene_level_veggies.unity + Level.cs)
pub const MOVE_SPEED: f32 = 490.0;//velocidad de movimiento
pub const GROUND_Y: f32 = -250.0;//altura del piso en Unity
pub const ARENA_BOUND_X: f32 = 680.0;
pub const PLAYER_MIN_X: f32 = -655.0;
pub const PLAYER_MAX_X: f32 = 655.0;
pub const MAX_BG_CARROTS: usize = 6;
pub const MAX_VFX: usize = 32;

pub const VFX_PARRY: u8 = 0;
pub const VFX_POTATO_SPIT: u8 = 1;
pub const VFX_RADISH_POOF: u8 = 2;
pub const VFX_RADISH_BIT: u8 = 3;
pub const VFX_EX_HIT: u8 = 4;
pub const VFX_GROUND_DUST: u8 = 5;
pub const VFX_DASH_DUST: u8 = 6;
pub const VFX_RUN_DUST: u8 = 7;
pub const VFX_PEASHOT_MUZZLE: u8 = 8;
pub const VFX_PEASHOT_DIE: u8 = 9;
pub const VFX_BOSS_EXPLO: u8 = 10;
pub const VFX_POTATO_SHOT_DIE: u8 = 11;
pub const VFX_POTATO_PINK_DIE: u8 = 12;
pub const VFX_ONION_TEAR_DIE: u8 = 13;
pub const VFX_ONION_PINK_DIE: u8 = 14;

//const de salto
pub const MAX_SPEED_Y: f32 = 1620.0; //velocidad de caida maxima
pub const GRAVITY_RATE: f32 = 1620.0 / (7.3 * 60.0); //fuerza de gravedad 
pub const JUMP_POWER: f32 = -0.755; //fuerza de salto (negativo = subir)
pub const JUMP_HOLD_MIN: f32 = 0.01;
pub const JUMP_HOLD_MAX: f32 = 0.16;

//const del dash
pub const DASH_SPEED: f32 = 1100.0;
pub const DASH_TIME: f32 = 0.3;
pub const DASH_COOLDOWN: f32 = 0.1;

//disparar
pub const MAX_BULLETS: usize = 32;
pub const BULLET_SPEED: f32 = 2250.0;
pub const FIRE_RATE: f32 = 0.11;
pub const BULLET_DAMAGE: f32 = 4.0;
pub const PEASHOT_RADIUS: f32 = 5.0; // Level_Weapon_Peashot_Basic.prefab

// Super Meter & Peashot EX (PlayerStatsManager.cs + WeaponProperties.cs + WeaponPeashotExProjectile.cs)
pub const MAX_EX_BULLETS: usize = 4;
pub const SUPER_METER_MAX: f32 = 50.0;
pub const EX_COST: f32 = 10.0;
pub const EX_SPEED: f32 = 1500.0;
pub const EX_DAMAGE: f32 = 8.334;
pub const EX_MAX_DAMAGE: f32 = 25.0;
pub const EX_HIT_FREEZE: f32 = 0.05;
pub const EX_DAMAGE_RATE: f32 = 0.05 + 80.0 / 1500.0;
pub const EX_RADIUS: f32 = 70.0; // Level_Weapon_Peashot_Ex.prefab
pub const EX_KNOCKBACK: f32 = 230.0; // LevelPlayerMotor.cs
pub const EX_DURATION: f32 = 0.5416667; // anim_player_ex_*.anim _WeaponEndEx

//daño
pub const MAX_ENEMY_BULLETS: usize = 32;
pub const HIT_STUN_TIME: f32 = 0.3;
pub const HIT_JUMP_POWER: f32 = -0.6;
pub const HIT_KNOCKBACK: f32 = 300.0;
pub const INVINCIBLE_TIME: f32 = 2.0; // PlayerDamageReceiver.cs TIME_HIT = 2f

//parry & input buffer
pub const PARRY_POWER: f32 = -1.0;
pub const PARRY_DURATION: f32 = 0.2;
pub const PARRY_RADIUS: f32 = 70.0; // Player_Parry_Effect.prefab
pub const HITSTOP_TIME: f32 = 0.185; // AbstractParryEffect.cs PAUSE_TIME = 0.185f
pub const INPUT_BUFFER_TIME: f32 = 0.134; // LevelPlayerMotor.cs HasBufferedInput = 0.134f

// Hurtbox exacta de Cuphead segun Player.prefab + LevelPlayerColliderManager.cs
pub fn player_hurtbox(y: f32, grounded: bool, ducking: bool, dashing: bool) -> (f32, f32, f32) {
    if dashing || ducking {
        (y + 25.0, 25.0, 17.5)
    } else if !grounded {
        (y + 57.0, 25.0, 25.0)
    } else {
        (y + 62.0, 25.0, 52.5)
    }
}

// Hurtbox exacta del Rábano (Veggies_Onion_Radish.prefab + anim_level_veggies_radish_intro.anim)
pub fn radish_hurtbox(r: &Radish) -> (f32, f32, f32, f32) {
    let dir = if r.facing < 0 { 1.0 } else { -1.0 }; // scale.x=+1 cuando entra por izquierda
    if r.anim_id == 0 {
        const KF: [(f32, f32, f32, f32, f32); 7] = [
            (0.0,   262.7, -83.1,  68.4,  47.1),
            (0.208, 149.8,  89.6,  84.0,  99.9),
            (0.417,  50.7, -51.4, 139.6,  63.5),
            (0.583,  29.9,  48.2,  95.2, 125.9),
            (1.583,  24.7,  36.6,  96.0, 134.4),
            (1.792,  -0.4, -55.4, 126.3,  61.5),
            (1.917,  -1.3, -26.4,  68.4, 117.2),
        ];
        let t = r.anim_time.clamp(0.0, 1.917);
        for w in KF.windows(2) {
            if t <= w[1].0 {
                let u = ((t - w[0].0) / (w[1].0 - w[0].0)).clamp(0.0, 1.0);
                let ox = (w[0].1 + (w[1].1 - w[0].1) * u) * dir;
                let oy = w[0].2 + (w[1].2 - w[0].2) * u;
                return (r.x + ox, r.y + oy, (w[0].3 + (w[1].3 - w[0].3) * u) * 0.5, (w[0].4 + (w[1].4 - w[0].4) * u) * 0.5);
            }
        }
    }
    (r.x - 1.3 * dir, r.y - 26.4, 34.2, 58.6)
}

// sonidos (bitmask)
pub const SFX_JUMP: u32        = 1 << 0;
pub const SFX_DASH: u32        = 1 << 1;
pub const SFX_SHOOT: u32       = 1 << 2;
pub const SFX_PARRY: u32       = 1 << 3;
pub const SFX_HIT: u32         = 1 << 4;
pub const SFX_POTATO_SPIT: u32 = 1 << 5;
pub const SFX_CARROT_BEAM: u32 = 1 << 6;
pub const SFX_KNOCKOUT: u32    = 1 << 7;
pub const SFX_EX_FIRE: u32     = 1 << 8;
pub const SFX_EX_HIT: u32      = 1 << 9;
pub const SFX_PARRY_FULL: u32  = 1 << 10;
pub const SFX_LAND: u32        = 1 << 11;
pub const SFX_PARRY_POWER: u32 = 1 << 12;
pub const SFX_DAMAGE_CRACK: u32 = 1 << 13;
pub const SFX_POTATO_GROUND: u32 = 1 << 14;
pub const SFX_POTATO_WORM: u32 = 1 << 15;
pub const SFX_ONION_RISE: u32  = 1 << 16;
pub const SFX_ONION_CRY: u32   = 1 << 17;
pub const SFX_ONION_DROP: u32  = 1 << 18;
pub const SFX_ONION_DIE: u32   = 1 << 19;
pub const SFX_ONION_BASHFUL: u32 = 1 << 20;
pub const SFX_RADISH_START: u32 = 1 << 21;
pub const SFX_RADISH_DIE: u32  = 1 << 22;
pub const SFX_CARROT_RISE: u32 = 1 << 23;
pub const SFX_CARROT_MIND: u32 = 1 << 24;
pub const SFX_CARROT_DIE: u32  = 1 << 25;
pub const SFX_BOSS_EXPLO: u32  = 1 << 26;
pub const SFX_WORM_EXPLODE: u32 = 1 << 27; // VeggiesLevelSpit.Die(): solo si CanParry
pub const SFX_CARROT_BOMB: u32   = 1 << 28; // level_veggies_carrot_projectile_death
pub const SFX_RADISH_END: u32  = 1 << 29; // level_veggies_raddish_end (al morir el rábano)
pub const SFX_RADISH_VOICE_DIE: u32 = 1 << 30; // veggies_raddish_voice_death (@0.25s)

// Level.cs: LevelIntroTime = 1f. startBattle_cr espera 0.4 (transicion) + 0.25 (intro del
// jugador) + 0.25 + 1.0 = 1.9s antes de la tarjeta; anim_level_intro_play dura 2.0833s y su
// evento StartLevel ("WALLOP!") cae en 0.9167. veggiesPattern_cr espera 1s tras OnLevelStart.
pub const INTRO_STATE_BATTLE: u8 = 0;
pub const INTRO_STATE_SPAWN: u8 = 1;
pub const INTRO_STATE_FIGHT: u8 = 2;
pub const INTRO_CARD_START: f32 = 1.9;
pub const INTRO_READY_LEN: f32 = 0.9166667;
pub const INTRO_CARD_LEN: f32 = 2.0833333;
pub const INTRO_ANNOUNCE_READY: f32 = 0.4;
pub const INTRO_SPAWN_DELAY: f32 = 1.0;
pub const WIN_KO_LEN: f32 = 1.125; // anim_level_win_outro

#[repr(C)] #[derive(Clone, Copy)]
pub struct ExBullet {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub anim_time: f32,
    pub total_damage: f32,
    pub boss_cd: f32,
    pub radish_cd: f32,
    pub freeze_timer: f32,
    pub active: bool,
    pub dead: bool,
    pub _pad0: u8,
    pub _pad1: u8,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct Bullet {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct Enemy {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    pub anim_id: u8,
    pub anim_time: f32,
    pub shot_fired: bool,
    pub burst_index: i32,
    pub phase: u8,
    pub beam_vx: f32,
    pub beam_vy: f32,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct EnemyBullet {
    pub active: bool,
    pub parryable: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub kind: u8, // 0 = Papa, 1 = lágrima Cebolla, 2 = mini-zanahoria, 3 = anillo, 4 = explosión mini-zanahoria
    pub hp: f32,
    pub anim_time: f32,
    pub death_delay: f32,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct Radish {
    pub active: bool,
    pub dead: bool,
    pub anim_id: u8, // 0 = Intro, 1 = Move, 2 = Death
    pub facing: i8,  // -1 = entra por izquierda, +1 = entra por derecha
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub timer: f32,
    pub anim_time: f32,
    pub hit_flash: f32,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct BgCarrot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct Vfx {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub anim_time: f32,
    pub gravity: f32,
    pub rot: f32,
    pub rot_speed: f32,
    pub kind: u8,
    pub variant: u8,
    pub active: bool,
    pub facing: i8,
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct VeggiesState {
    pub carrot_beam_state: u8,
    pub onion_pattern_idx: u8,
    pub onion_passive: bool,
    pub onion_sad_pending: bool, // primer golpe durante In_Idle: SadStart espera a que termine
    pub carrot_spark_timer: f32,
    pub carrot_beam_timer: f32,
    pub onion_happy_timer: f32,
    pub onion_right_timer: f32,
    pub onion_left_idx: i32,
    pub onion_right_idx: i32,
    pub onion_left_pink: i32,
    pub onion_right_pink: i32,
    pub onion_cry_target: i32,
    pub carrot_bg_count: i32,
    pub carrot_bg_target: i32,
    pub radish: Radish,
    pub bg_carrots: [BgCarrot; MAX_BG_CARROTS],
}

#[repr(C)] #[derive(Clone, Copy)]
pub struct InputState {
    pub move_x: i8,
    pub jump_pressed: bool,
    pub jump_held: bool,
    pub dash_pressed: bool,
    pub move_y: i8,
    pub lock_held: bool,
    pub shoot_held: bool,
    pub ex_pressed: bool,
}

#[repr(C)]
pub struct GameState {
    //movimiento
    pub x: f32,
    pub y: f32,
    //salto
    pub y_norm: f32,
    pub grounded: bool,
    pub jump_holding: bool,
    pub jump_timer: f32,
    //dash
    pub facing: i8,
    pub dash_timer: f32,
    pub dash_dir: i8,
    pub dash_cooldown: f32,
    pub air_dash_used: bool,
    //
    pub locked: bool,
    pub ducking: bool,
    pub aim_x: i8,
    pub aim_y: i8,
    //disparar
    pub fire_timer: f32,
    pub bullets: [Bullet; MAX_BULLETS],
    //enemi
    pub enemy: Enemy,
    //daño
    pub hp: i32,
    pub hit_stun_timer: f32,
    pub hit_dir: i8,
    pub invuln_timer: f32,
    pub enemy_fire_timer: f32,
    pub enemy_shot_count: i32,
    pub enemy_bullets: [EnemyBullet; MAX_ENEMY_BULLETS],
    //parry
    pub parry_ready: bool,
    pub parry_timer: f32,
    //animaciones 
    pub anim_id: u8,
    pub anim_time: f32,
    //audios
    pub sfx_flags: u32,
    pub rng: u32,
    pub shot_wave_idx: u8,
    pub is_shooting: bool,
    pub level_won: bool,
    pub world_time: f32,
    pub hitstop_timer: f32,
    pub buffer_timer: f32,
    pub buffered_input: u8, // 0 = Ninguno, 1 = Salto/Parry, 2 = Dash, 3 = EX
    pub veggies: VeggiesState,
    pub shake_x: f32,
    pub shake_y: f32,
    pub shake_timer: f32,
    pub shake_duration: f32,
    pub shake_amount: f32,
    pub cam_x: f32,
    pub vfx: [Vfx; MAX_VFX],
    pub super_meter: f32,
    pub ex_timer: f32,
    pub ex_fired: bool,
    pub ex_air_able: bool,
    pub ex_aim_x: i8,
    pub ex_aim_y: i8,
    pub ex_bullets: [ExBullet; MAX_EX_BULLETS],
    pub turn_timer: f32,
    pub duck_trans_timer: f32,
    // Secuencia de inicio de pelea (Level.startBattle_cr) y KO (LevelEnd.win_cr)
    pub intro_state: u8,
    pub _intro_pad: [u8; 3],
    pub intro_timer: f32,
    pub win_timer: f32,
    // RNG solo para efectos visuales. Va al final para no mover los offsets anteriores.
    pub vfx_rng: u32,
}

const _: () = {
    assert!(core::mem::size_of::<Bullet>() == 20);
    assert!(core::mem::size_of::<ExBullet>() == 40);
    assert!(core::mem::size_of::<Enemy>() == 60);
    assert!(core::mem::size_of::<EnemyBullet>() == 36);
    assert!(core::mem::size_of::<Radish>() == 36);
    assert!(core::mem::size_of::<BgCarrot>() == 12);
    assert!(core::mem::size_of::<Vfx>() == 36);
    assert!(core::mem::size_of::<VeggiesState>() == 156);
    assert!(core::mem::size_of::<InputState>() == 8);
    assert!(core::mem::size_of::<GameState>() == 3496);
    // Mismos offsets que verifica plataform_pc/ffi_core.h del lado C++
    assert!(core::mem::offset_of!(GameState, bullets) == 48);
    assert!(core::mem::offset_of!(GameState, enemy) == 688);
    assert!(core::mem::offset_of!(GameState, enemy_bullets) == 772);
    assert!(core::mem::offset_of!(GameState, rng) == 1944);
    assert!(core::mem::offset_of!(GameState, veggies) == 1968);
    assert!(core::mem::offset_of!(GameState, vfx_rng) == 3492);
};
