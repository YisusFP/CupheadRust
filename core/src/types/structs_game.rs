// Extraido de types/mod.rs (sin cambios de logica).
use super::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct InputState {
    pub move_x: i8,
    pub jump_pressed: bool,
    pub jump_held: bool,
    pub dash_pressed: bool,
    pub move_y: i8,
    pub lock_held: bool,
    pub shoot_held: bool,
    pub ex_pressed: bool,
    /// Boton de dash sostenido (el avion se encoge mientras se mantiene).
    pub dash_held: bool,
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
    /// Estos dos ya no se usan: el giro y el agachado los lleva player/animator.rs.
    pub turn_timer: f32,
    pub duck_trans_timer: f32,
    // Secuencia de inicio de pelea (Level.startBattle_cr) y KO (LevelEnd.win_cr)
    pub intro_state: u8,
    pub parries_count: u8,
    pub super_used: u8,
    pub death_secret: bool,
    pub intro_timer: f32,
    pub win_timer: f32,
    pub fight_time: f32,
    pub death_timer: f32,
    pub death_progress: f32,
    // RNG solo para efectos visuales. Va al final para no mover los offsets anteriores.
    pub vfx_rng: u32,
    pub level_id: u8,
    pub difficulty: u8, // DIFF_EASY/NORMAL/HARD; ocupa el antiguo byte de relleno, no mueve offsets
    // LevelPlayerColliderManager.state (PCOL_*), elegido antes del motor. Ocupa el antiguo byte de
    // relleno `_lpad1` (asi se sigue llamando en ffi_core.h): no mueve offsets.
    pub p_collider: u8,
    /// exMove_cr del EX anterior sigue corriendo si se encadena otro EX en el mismo cuadro que termina
    /// (ResetSuperAndEx llama StopCoroutine(exMove_cr()) y no lo detiene; ocupa `_lpad2` en ffi_core.h).
    pub ex_recoil: u8,
    pub ground_y: f32,
    pub devil: DevilState,
    // 'Ruse of an Ooze' se agrega al final para no mover los offsets existentes del ABI.
    pub slime: SlimeState,
    // Datos del nivel de turno (FrogsGame, FlowerGame...) guardados como palabras para no exponer su layout.
    // Un solo buffer compartido: dos niveles nunca corren a la vez (ahorra RAM).
    pub level_data: [u64; crate::levels::LEVEL_WORDS],
    /// Armas equipadas (WEAPON_*, Weapon.cs) y la que esta en uso (0 = primaria, 1 = secundaria).
    /// Se agregan al final para no mover offsets; se configuran con game_set_weapon despues del init.
    pub weapon_primary: u8,
    pub weapon_secondary: u8,
    pub weapon_slot: u8,
    /// LevelPlayerParryEffect vivo (1): su OnHitCancel sigue suscrito a motor.OnHitEvent hasta que el efecto se
    /// destruye (aterrizar, dash, EX o parry exitoso), no solo los 0.2 s del collider. Ocupa el byte `_wpad0`
    /// (asi se sigue llamando en ffi_core.h): no mueve offsets.
    pub parry_fx: u8,
    pub _wpad1: u32,
    /// Proyectiles de las armas que no son Peashooter (weapons::loadout::WeaponsState), opaco para C++.
    pub weapons: [u64; WEAPON_WORDS],
}
