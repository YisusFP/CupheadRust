//! Armas equipadas en el ciclo real del juego (LevelPlayerWeaponManager + AbstractLevelWeapon).
//!
//! - GameState.weapon_primary / weapon_secondary / weapon_slot dicen que arma dispara (WEAPON_*).
//! - Peashooter sigue usando `state.bullets` y `state.ex_bullets` (validado contra Steam desde antes).
//! - Las demas viven en `state.weapons` como un `WeaponsState` opaco (mismo truco que `level_data`).
//! - Posicion de salida: LevelPlayerWeaponManager.GetBulletPosition (ProjectilePosition por pose, la misma
//!   tabla que ya usa el Peashooter en shoot.rs, sin su onda en y). Rotacion: GetBulletRotation/UpdateAim.
//! - EX: ExRoot (0, 70) con la pose de StartEx (ex_aim_x/ex_aim_y, ver player/ex.rs).
use super::kinds::boomerang::BoomerangShot;
use super::kinds::boomerang_ex::BoomerangEx;
use super::kinds::bouncer::BouncerShot;
use super::kinds::charge::ChargeState;
use super::kinds::charge_ex::ChargeExBurst;
use super::kinds::homing::HomingShot;
use super::kinds::homing_ex::{self, HomingEx};
use super::kinds::{FireTimer, ShotPool, WeaponId};
pub(super) use super::loadout_aim::homing_targets;
pub use super::loadout_aim::pose_angle;
#[cfg(test)]
pub use super::loadout_fire::fire_on_pause_frame;
pub use super::loadout_fire::{fire_ex, flush_pending_ex, latch_only, on_ex_start, start_ex_aim, step_fire};
use super::*;

pub const MAX_BOUNCERS: usize = 12;
pub const MAX_BOOMERANGS: usize = 8;
pub const MAX_HOMINGS: usize = 24;
pub const MAX_HOMING_EX: usize = 8;
pub const MAX_BOUNCER_EX: usize = 2;
pub const MAX_CHARGE_EX: usize = 2;
pub const MAX_BOOMERANG_EX: usize = 2;

/// Proyectiles y temporizadores de las armas que no son Peashooter.
pub struct WeaponsState {
    /// Spread basico, hijos del Spread EX y Charge basico (BasicProjectile en linea recta).
    pub pool: ShotPool,
    pub bouncers: [BouncerShot; MAX_BOUNCERS],
    pub boomerangs: [BoomerangShot; MAX_BOOMERANGS],
    pub homings: [HomingShot; MAX_HOMINGS],
    pub homing_ex: [HomingEx; MAX_HOMING_EX],
    pub bouncer_ex: [BouncerShot; MAX_BOUNCER_EX],
    pub charge_ex: [ChargeExBurst; MAX_CHARGE_EX],
    /// WeaponChargeExBurst hace dano una vez (CollisionPhase.Enter).
    pub charge_ex_hit: [bool; MAX_CHARGE_EX],
    pub boomerang_ex: [BoomerangEx; MAX_BOOMERANG_EX],
    /// totalDamage y espera de DamageRate (damageRate + hitFreezeTime) de cada Roundabout EX.
    pub boomerang_ex_dmg: [f32; MAX_BOOMERANG_EX],
    pub boomerang_ex_cd: [f32; MAX_BOOMERANG_EX],
    pub charge: ChargeState,
    pub fire: FireTimer,
    /// WeaponBoomerang.distanceIndex.
    pub boomerang_index: usize,
    /// `firing.Get(Basic) && IsShooting`: lo pone el Update del WeaponManager con la entrada del cuadro, y
    /// fireWeapon_cr (WaitForFixedUpdate) lo lee en el FixedUpdate siguiente.
    pub firing_latched: bool,
    /// Posicion y pose del jugador al empezar el cuadro (del FixedUpdate anterior, antes de que camine/apunte este cuadro).
    pub frame_start: (f32, f32),
    pub prev_facing: i8,
    pub aim_facing: i8,
    pub prev_aim_x: i8,
    pub prev_aim_y: i8,
    pub prev_ducking: bool,
    pub prev_grounded: bool,
    pub prev_running: bool,
    pub cur_running: bool,
    /// fireWeapon_cr de este cuadro ya llego a rapidFireRate (FireTimer::tick en loadout_step::update).
    pub fire_ready: bool,
    /// try_shoot corrio este cuadro (si no, el WeaponManager no tenia `firing`: EX, golpe, etc.).
    pub shot_seen: bool,
    pub switched_in_ex: bool,
    /// `t` de fireWeapon_cr de cada arma equipada (primaria, secundaria) mientras no esta en uso.
    pub slot_fire_t: [f32; 2],
    /// EX disparado en el cuadro anterior, por crear.
    pub pending_ex: bool,
    /// Estado de UnityEngine.Random que gastan las armas (Chaser).
    pub urand: [u32; 4],
    /// Camara (con temblor) que ven los proyectiles en ContainsPoint: la de dos LateUpdate atras respecto al final
    /// de este cuadro (Steam 180243 f4655 se destruye con la camara de f4654), y la del cuadro anterior por guardar.
    pub cam_bounds: (f32, f32),
    pub cam_prev: (f32, f32),
    /// Cuadro del parry: las coroutines de las armas (WaitForFixedUpdate, despues de la fisica donde ocurre el parry)
    /// ya ven CupheadTime.FixedDelta = 0, aunque el FixedUpdate de los proyectiles si avanzo.
    pub coroutine_paused: bool,
    /// Ultima posicion del cuadro por choque o salida de camara (tipo, x, y).
    /// 0 Spread, 1 Lobber, 2 Roundabout, 3 Chaser, 4 Peashooter, 5 Charge, 6 Spread EX.
    pub deaths: [(u8, f32, f32); 16],
    pub n_deaths: u8,
    /// StartEx -> UpdateAim: `aim` (hijo del WeaponManager) toma la rotacion con el LookDirection de la entrada y el
    /// localScale.x de ese momento. Si el jugador se voltea antes de FireEx, aim.eulerAngles.z se lee espejado (-z).
    pub ex_aim_rot: f32,
    pub ex_aim_facing: i8,
    /// Efectos visuales de las armas (fx.rs)
    pub fx: [super::fx::WeaponFx; super::fx::MAX_FX],
    /// Eventos de sonido del cuadro (sfx.rs) y loop activo
    pub sfx: u32,
    pub loop_prev: u32,
    /// PlayerData.Loadout.charm (CHARM_*): game_set_charm; reset() lo conserva.
    pub charm: u8,
    /// LevelPlayerMotor.hardExitParry (P. Sugar: ya hubo parry en este salto, no fuerza otro).
    pub hard_exit_parry: bool,
    /// LevelPlayerMotor.dashManager.groundDash: el cooldown solo corre si el dash empezo y termino en suelo.
    pub dash_started_grounded: bool,
    /// Coffee (CHARM_SUPER_BUILDER): acumulador de 1.0 s para sumar +0.4 de super meter.
    pub coffee_timer: f32,
    /// Whetstone (CHARM_PARRY_ATTACK): ya gasto el golpe de parry en este salto.
    pub whetstone_used: bool,
    /// Avion: bombas desbloqueadas por Canteen Hughes.
    pub plane_bomb_unlocked: bool,
    pub plane_switch_pending: bool,
    /// Avion: `plane::weapons::WeaponManager::changed`, para el icono de LevelHUDWeapon.
    pub plane_changed: [u8; 2],
    /// Super Art equipado (SUPER_*).
    pub super_art: u8,
    /// Maquina de estado de Super Art I (0 inactivo, 1 intro, 2 disparo, 3 fin).
    pub super_state: u8,
    /// Super Art I ya anoto su +5 de uso al impactar por primera vez.
    pub super_scored: bool,
    pub super_facing: i8,
    pub super_t: f32,
    pub super_hit_cd: f32,
    pub super_x: f32,
    pub super_y: f32,
    /// Super Arts II y III (player/super_arts.rs).
    pub arts: crate::player::SuperArts,
    /// Clips *_fire / *_hold del jugador (player/anim.rs). Solo dibujo.
    pub(crate) gesture: crate::player::ShootGesture,
}

const _: () = assert!(core::mem::size_of::<WeaponsState>() <= WEAPON_WORDS * 8);
const _: () = assert!(core::mem::align_of::<WeaponsState>() <= 8);

impl WeaponsState {
    pub const fn new() -> Self {
        WeaponsState {
            pool: ShotPool::new(),
            bouncers: [BOUNCER_OFF; MAX_BOUNCERS],
            boomerangs: [BOOMERANG_OFF; MAX_BOOMERANGS],
            homings: [HOMING_OFF; MAX_HOMINGS],
            homing_ex: [HOMING_EX_OFF; MAX_HOMING_EX],
            bouncer_ex: [BOUNCER_OFF; MAX_BOUNCER_EX],
            charge_ex: [ChargeExBurst { active: false, x: 0.0, y: 0.0, t: 0.0 }; MAX_CHARGE_EX],
            charge_ex_hit: [false; MAX_CHARGE_EX],
            boomerang_ex: [BOOMERANG_EX_OFF; MAX_BOOMERANG_EX],
            boomerang_ex_dmg: [0.0; MAX_BOOMERANG_EX],
            boomerang_ex_cd: [0.0; MAX_BOOMERANG_EX],
            charge: ChargeState::new(),
            fire: FireTimer::new(),
            boomerang_index: 0,
            firing_latched: false,
            frame_start: (0.0, 0.0),
            prev_facing: 1,
            aim_facing: 1,
            prev_aim_x: 1,
            prev_aim_y: 0,
            prev_ducking: false,
            prev_grounded: true,
            prev_running: false,
            cur_running: false,
            fire_ready: false,
            shot_seen: false,
            switched_in_ex: false,
            pending_ex: false,
            urand: [123_456_789, 362_436_069, 521_288_629, 88_675_123],
            cam_bounds: (0.0, 0.0),
            cam_prev: (0.0, 0.0),
            coroutine_paused: false,
            deaths: [(0, 0.0, 0.0); 16],
            n_deaths: 0,
            ex_aim_rot: 0.0,
            ex_aim_facing: 1,
            fx: [super::fx::WeaponFx { kind: 0, spark: 0, x: 0.0, y: 0.0, rot: 0.0, t: 0.0 }; super::fx::MAX_FX],
            sfx: 0,
            loop_prev: 0,
            charm: CHARM_NONE,
            hard_exit_parry: false,
            dash_started_grounded: false,
            slot_fire_t: [1000.0; 2],
            coffee_timer: 0.0,
            whetstone_used: false,
            plane_bomb_unlocked: false,
            plane_switch_pending: false,
            super_art: SUPER_NONE,
            super_state: 0,
            super_scored: false,
            super_facing: 1,
            super_t: 0.0,
            super_hit_cd: 0.0,
            super_x: 0.0,
            super_y: 0.0,
            arts: crate::player::SuperArts::new(),
            gesture: crate::player::ShootGesture::NEW,
            plane_changed: [0; 2],
        }
    }
}

const BOUNCER_OFF: BouncerShot =
    BouncerShot { active: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, freeze: 0.0, bounces: 0, first_update: false };
const BOOMERANG_OFF: BoomerangShot = BoomerangShot {
    active: false,
    x: 0.0,
    y: 0.0,
    fwd: (0.0, 0.0),
    lat: (0.0, 0.0),
    fwd_dist: 0.0,
    lat_dist: 0.0,
    stage: 0,
    t: 0.0,
    seg_start: (0.0, 0.0),
    origin: (0.0, 0.0),
};
const HOMING_OFF: HomingShot =
    HomingShot { active: false, x: 0.0, y: 0.0, rotation: 0.0, speed: 0.0, t: 0.0, target: -1, small: false };
const HOMING_EX_OFF: HomingEx = HomingEx {
    active: false,
    x: 0.0,
    y: 0.0,
    rotation: 0.0,
    state: homing_ex::HomingState::Swirling,
    t: 0.0,
    launch: (0.0, 0.0),
    launch_rot: 0.0,
    swirl_rot: 0.0,
    target: None,
};
const BOOMERANG_EX_OFF: BoomerangEx = BoomerangEx {
    active: false,
    dead: false,
    x: 0.0,
    y: 0.0,
    fwd: (0.0, 0.0),
    lat: (0.0, 0.0),
    turned: false,
    caught: false,
    seg_start: (0.0, 0.0),
    turn_pos: (0.0, 0.0),
    t: 0.0,
    freeze: 0.0,
};

pub fn ws(state: &mut GameState) -> &mut WeaponsState {
    unsafe { &mut *(state.weapons.as_mut_ptr() as *mut WeaponsState) }
}

pub fn ws_ref(state: &GameState) -> &WeaponsState {
    unsafe { &*(state.weapons.as_ptr() as *const WeaponsState) }
}

/// Deja el estado de armas vacio (game_set_weapon).
pub fn reset(state: &mut GameState) {
    let prev = ws_ref(state);
    let (charm, super_art, plane_bomb_unlocked) = (prev.charm, prev.super_art, prev.plane_bomb_unlocked);
    unsafe { core::ptr::write(state.weapons.as_mut_ptr() as *mut WeaponsState, WeaponsState::new()) };
    let w = ws(state);
    w.charm = charm;
    w.super_art = super_art;
    w.plane_bomb_unlocked = plane_bomb_unlocked;
}

/// Amuleto equipado (CHARM_*).
pub fn charm(state: &GameState) -> u8 {
    ws_ref(state).charm
}

/// Multiplicador de dano por amuleto (AbstractProjectile.DamageMultiplier: Heart -5%, Twin Heart -10%).
pub fn charm_damage_mult(state: &GameState) -> f32 {
    match charm(state) {
        CHARM_HEALTH_UP_1 => 0.95,
        CHARM_HEALTH_UP_2 => 0.90,
        _ => 1.0,
    }
}

pub fn take_plane_switch(state: &mut GameState) -> bool {
    let w = ws(state);
    let v = w.plane_switch_pending;
    w.plane_switch_pending = false;
    v
}

/// Desactiva temporalmente la actualizacion del mundo durante el intro de un Super Art (PauseManager.Pause).
pub fn super_world_paused(state: &GameState) -> bool {
    let w = ws_ref(state);
    w.super_state == 1 || w.arts.intro != 0
}

/// `DamageSource.Super`: el golpe `dmg` que se esta aplicando viene del rayo o del fantasma.
pub fn from_super(state: &GameState, dmg: f32) -> bool {
    let w = ws_ref(state);
    w.arts.hitting || (w.super_state == 2 && dmg >= SUPER_BEAM_DAMAGE)
}

/// Cambio de arma: el temporizador y la carga del Charge empiezan de cero (AbstractLevelWeapon nuevo).
pub fn on_switch(state: &mut GameState) {
    // Cada AbstractLevelWeapon tiene su propio `t` y solo lo avanza mientras es CurrentWeapon: se guarda el del
    // arma que sale y se recupera el de la que entra (Steam 180758 f5600: el Peashooter dispara al volver).
    let new_slot = state.weapon_slot as usize & 1;
    let in_ex = state.ex_timer > 0.0;
    let w = ws(state);
    w.switched_in_ex = in_ex;
    w.slot_fire_t[new_slot ^ 1] = w.fire.t;
    w.fire.t = w.slot_fire_t[new_slot];
    w.fire_ready = false;
    w.charge = ChargeState::new();
}

/// rapidFireRate del arma (WEAPON_*); solo el arnes Golden Master.
#[cfg(test)]
pub fn fire_rate_of(w: u8) -> f32 {
    weapon_id(w).fire_rate()
}

/// Arma en uso (WEAPON_*).
pub fn active_weapon(state: &GameState) -> u8 {
    if state.weapon_slot == 1 && state.weapon_secondary != WEAPON_NONE {
        state.weapon_secondary
    } else {
        state.weapon_primary
    }
}

pub(super) fn weapon_id(w: u8) -> WeaponId {
    match w {
        WEAPON_SPREAD => WeaponId::Spread,
        WEAPON_HOMING => WeaponId::Homing,
        WEAPON_BOUNCER => WeaponId::Bouncer,
        WEAPON_CHARGE => WeaponId::Charge,
        WEAPON_BOOMERANG => WeaponId::Boomerang,
        _ => WeaponId::Peashot,
    }
}
