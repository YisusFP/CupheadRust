use crate::types::*;
use crate::weapons;

mod anim;
pub use self::anim::ShootGesture;
mod dash;
mod ex;
pub use self::ex::{reset_super_and_ex, step_super_beam_intro};
mod hit;
mod super_arts;
pub use self::super_arts::{SuperArts, fixed as step_supers, late as end_supers, start_super, super_invincible};
mod super_ghost;
pub use self::super_ghost::try_parry_heart;
#[cfg(test)]
pub(crate) use self::super_ghost::{GHOST_DIE, SPIN_ASSIST};
mod update;
pub use self::update::update_player;

pub fn buffer_inputs(state: &mut GameState, input: &InputState) {
    // LevelPlayerMotor.cs:1545 -> no bufferea Dash mientras IsDashing ni EX durante EX
    if input.jump_pressed {
        state.buffered_input = 1;
        state.buffer_timer = 0.0;
    } else if input.dash_pressed && state.dash_timer <= 0.0 {
        state.buffered_input = 2;
        state.buffer_timer = 0.0;
    } else if input.ex_pressed && state.ex_timer <= 0.0 {
        state.buffered_input = 3;
        state.buffer_timer = 0.0;
    }
}

/// buffered_input: EX ya cobrado por el WeaponManager, empieza en el FixedUpdate siguiente.
const EX_PAID: u8 = 4;
/// EX cobrado en el cuadro exacto en que termino el anterior: `exMove_cr` sigue activo durante el arranque.
const EX_PAID_RECOIL: u8 = 5;
/// Ventana de jumpManager.timeInAir para saltar tras caer sin saltar (jump_timer = -COYOTE_TIME).
pub(crate) const COYOTE_TIME: f32 = 0.0834;

/// ex_timer < 0: el EX acaba de terminar y falta la EnableGravity() de exDelay_cr/exMove_cr.
const EX_GRAVITY_REARM: f32 = -1.0;

// Replay asistido (solo tests): el evento _WeaponFireEx llega en Update con deltaTime real (Animator en
// m_UpdateMode Normal), asi que su cuadro respecto al motor no se puede simular. Si la traza trae
// <traza>_ev.csv, tests/golden_ev.rs marca aqui el cuadro del evento ex_fire grabado.
#[cfg(test)]
std::thread_local! {
    pub(crate) static EX_FIRE_ASSIST: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
    /// _WeaponEndEx tiene el mismo problema: Some(true) en la fila del ex_end grabado (Steam frogs 002504 f607).
    pub(crate) static EX_END_ASSIST: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
    /// true: el Update de exDelay_cr (segunda EnableGravity) ya corrio antes del motor de la fila del fin.
    pub(crate) static EX_REARM_DONE: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
    /// true: en esta fila exMove_cr aun no desperto (el cuadro de render del ex_end+1 tuvo dos FixedUpdate),
    /// asi que la segunda EnableGravity se corre una fila mas (Steam flower 220928: ex_end 4321, vy=0 en 4323).
    pub(crate) static EX_REARM_LATE: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

/// Replay asistido: la segunda EnableGravity aun no corre en esta fila.
fn ex_rearm_late() -> bool {
    #[cfg(test)]
    if EX_REARM_LATE.with(|c| c.get()) {
        return true;
    }
    false
}

/// La segunda EnableGravity() cae en el cuadro siguiente al fin del EX, salvo que el replay diga lo contrario.
fn ex_rearm_marker() -> f32 {
    #[cfg(test)]
    if EX_REARM_DONE.with(|c| c.get()) {
        return 0.0;
    }
    EX_GRAVITY_REARM
}

/// superManager vuelve a Ready en este FixedUpdate (`remaining` = ex_timer tras restar el cuadro).
fn ex_end_due(remaining: f32) -> bool {
    #[cfg(test)]
    if let Some(v) = EX_END_ASSIST.with(|c| c.get()) {
        return v;
    }
    remaining <= 0.0
}

/// _WeaponFireEx a 0.25 s del clip del EX.
fn ex_fire_due(elapsed: f32) -> bool {
    #[cfg(test)]
    if let Some(v) = EX_FIRE_ASSIST.with(|c| c.get()) {
        return v;
    }
    elapsed >= 0.25
}

fn clear_buffer(state: &mut GameState) {
    state.buffered_input = 0;
    state.buffer_timer = INPUT_BUFFER_TIME;
}

fn has_buffered(state: &GameState, kind: u8) -> bool {
    state.buffered_input == kind && state.buffer_timer < INPUT_BUFFER_TIME
}

/// LevelPlayerMotor.Ducking = LookDirection.y < 0 && !Locked && Grounded. HandleLooking() actualiza LookDirection
/// en cada FixedUpdate (tambien durante el dash) y LevelPlayerColliderManager lee Ducking despues del motor, asi
/// que un aterrizaje o el fin de un dash con abajo mantenido ya dejan la caja agachada en la fila siguiente
/// (Steam 155411 f721 -> 722, 155128 f942 -> 943).
fn refresh_ducking(state: &mut GameState, input: &InputState) {
    let duck = input.move_y < 0 && !input.lock_held && state.grounded;
    if duck && !state.ducking {
        state.duck_trans_timer = 4.0 / 24.0; // anim_player_duck_transition_in.anim
    }
    state.ducking = duck;
}

/// OnGrounded() para los niveles que hacen sus propios raycasts (plataformas): sin snap, como HandleRaycasts.
pub(crate) fn land_player_pub(state: &mut GameState) {
    land_player(state, false);
}

fn land_player(state: &mut GameState, snap_y: bool) {
    let gy = state.ground_y;
    if !state.grounded && state.hp > 0 {
        state.sfx_flags |= SFX_LAND;
        crate::vfx::spawn_vfx(state, VFX_GROUND_DUST, 0, state.x, gy, 0.0, 0.0, 0.0, 0.0, 1);
    }
    if snap_y {
        state.y = gy;
    }
    state.y_norm = 0.0;
    state.grounded = true;
    state.jump_holding = false;
    state.jump_timer = state.jump_timer.max(0.0);
    state.air_dash_used = false;
    state.dash_cooldown = 0.0; // LevelPlayerMotor.cs: timeSinceGroundDash = 1000f al aterrizar
    state.ex_air_able = true;
    state.parry_ready = true;
    state.parry_timer = 0.0;
    // LevelPlayerParryEffect.OnGroundedCancel llama Object.Destroy(gameObject), pero en Unity OnDestroy()
    // se difiere hasta el final del cuadro: OnHitEvent aun puede correr en el siguiente FixedUpdate y
    // disparar parryHit_cr (Steam flower 183659 f947->f948: -player_parry y vy=0 en f949).
    state.parry_fx = if state.parry_fx != 0 { 2 } else { 0 };
    crate::weapons::loadout::ws(state).whetstone_used = false;
}

fn set_anim(state: &mut GameState, new_anim: u8, dt: f32) {
    if state.anim_id != new_anim {
        state.anim_id = new_anim;
        state.anim_time = 0.0;
    } else {
        state.anim_time += dt;
    }
}

fn ex_anim_id(state: &GameState) -> u8 {
    let dir_off: u8 = if state.ex_aim_y > 0 && state.ex_aim_x == 0 {
        1
    } else if state.ex_aim_y > 0 {
        2
    } else if state.ex_aim_y < 0 && state.ex_aim_x == 0 {
        3
    } else if state.ex_aim_y < 0 {
        4
    } else {
        0
    };
    let base_ex: u8 = if state.grounded { 18 } else { 23 };
    base_ex + dir_off
}

/// LevelPlayerMotor.ForceParry (P. Sugar): sin golpe ni hardExitParry, el jugador queda en parry (Parrying = true,
/// parryManager NotReady) sin apretar salto; LevelPlayerParryEffect sale igual que con el boton.
pub fn force_parry(state: &mut GameState) {
    if state.hit_stun_timer > 0.0 || crate::weapons::loadout::ws_ref(state).hard_exit_parry {
        return;
    }
    state.parry_ready = false;
    state.parry_timer = PARRY_DURATION;
    state.parry_fx = 1;
}

/// LeaveGround: con P. Sugar y sin dash, ForceParry.
pub fn charm_leave_ground(state: &mut GameState) {
    if crate::weapons::loadout::charm(state) == CHARM_PARRY_PLUS && state.dash_timer <= 0.0 {
        force_parry(state);
    }
}
