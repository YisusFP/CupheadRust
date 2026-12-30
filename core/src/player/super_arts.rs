//! Super Art II (PlayerSuperInvincible.cs) y lo comun a la II y la III: pulsacion, pausa y salto al soltar al jugador
//! (LevelPlayerWeaponManager.StartSuper, AbstractPlayerSuper.cs). La III sigue en super_ghost.rs; la I, en ex.rs.
//!
//! Un cuadro de Unity: motor del jugador -> StartSuper -> FixedUpdate del fantasma -> fisica (golpes y parry) -> Update
//! (corrutinas) -> Animator (eventos de los clips). `start_super` y `fixed` van tras el motor; `late`, tras el combate.
use super::super_ghost::{Ghost, Heart};
use super::*;
use crate::weapons::loadout::{ws, ws_ref};

/// Estado de los Super Arts II y III (dentro de `WeaponsState`, opaco para C++).
#[derive(Clone, Copy)]
pub struct SuperArts {
    /// SUPER_INVINCIBLE o SUPER_GHOST mientras dura PauseManager.Pause (0: el mundo corre).
    pub intro: u8,
    /// Reloj del clip que empezo con la pausa (el Animator del super ignora la pausa).
    pub clip_t: f32,
    /// transform del super: posicion y localScale del jugador en StartSuper.
    pub x: f32,
    pub y: f32,
    pub facing: i8,
    pub scale_y: i8,
    /// El jugador no pisaba el suelo (BigCupAppears, cupheadBottom.enabled).
    pub airborne: bool,
    /// El motor de tierra corrio este cuadro con la barra llena, y GetButtonDown(Super) con la entrada ya filtrada.
    claimed: bool,
    press: bool,
    /// El cuadro empezo en dash: fireWeapon_cr no sumo tiempo.
    dashing: bool,
    /// LevelPlayerMotor.LookDirection (se queda quieta con DisableInput).
    pub look: (i8, i8),
    /// El dano que se aplica ahora es del fantasma (DamageSource.Super).
    pub hitting: bool,
    pub inv: Invincible,
    pub ghost: Ghost,
    pub heart: Heart,
}

/// PlayerSuperInvincible.super_cr y PlayerStatsManager.emptySuper_cr.
#[derive(Clone, Copy)]
pub struct Invincible {
    /// PlayerStatsManager.SuperInvincible: ni golpes, ni barra (CanGainSuperMeter), ni EX (CanUseEx).
    pub on: bool,
    wait: f32,
    /// SuperMeter mientras `on`: solo la mueve emptySuper_cr.
    meter: f32,
}

impl SuperArts {
    pub const fn new() -> Self {
        SuperArts {
            intro: 0,
            clip_t: 0.0,
            x: 0.0,
            y: 0.0,
            facing: 1,
            scale_y: 1,
            airborne: false,
            claimed: false,
            press: false,
            dashing: false,
            look: (1, 0),
            hitting: false,
            inv: Invincible { on: false, wait: 0.0, meter: 0.0 },
            ghost: Ghost::OFF,
            heart: Heart::OFF,
        }
    }
}

/// Margen para sumas de 1/60 contra las marcas de un clip.
pub(super) const CLIP_EPS: f32 = 1e-4;

/// CupheadTime.WaitForSeconds: suma Delta al empezar y en cada Update hasta llegar a `time`. true: termino.
pub(super) fn wait_done(t: &mut f32, time: f32, dt: f32) -> bool {
    if *t + CLIP_EPS < time {
        *t += dt;
        return false;
    }
    true
}

/// PlayerStatsManager.SuperInvincible.
pub fn super_invincible(state: &GameState) -> bool {
    ws_ref(state).arts.inv.on
}

/// LevelPlayerMotor.GravityReversalMultiplier: -1 si cuelga del techo (Funhouse Frazzle).
pub(super) fn gravity_dir(state: &GameState) -> i8 {
    if state.level_id == LEVEL_FUNHOUSE && crate::levels::funhouse::gravity_reversed(state) { -1 } else { 1 }
}

/// Hay barra para un Super Art II o III equipado.
fn ready(state: &GameState) -> bool {
    let w = ws_ref(state);
    matches!(w.super_art, SUPER_INVINCIBLE | SUPER_GHOST)
        && w.arts.intro == 0
        && !state.level_won
        && state.super_meter >= SUPER_METER_MAX
}

/// HandleLooking corre en todo FixedUpdate con control, tambien golpeado y en dash.
pub(super) fn note_look(state: &mut GameState, input: &InputState) {
    ws(state).arts.look = (input.move_x, input.move_y);
}

/// Antes del motor. true: la barra llena es del super y el boton no lanza un EX. StartSuper hace EndBasic antes que
/// fireWeapon_cr, asi que el cuadro de la pulsacion no dispara.
pub(super) fn claim_press(state: &mut GameState, input: &InputState) -> bool {
    if !ready(state) {
        return false;
    }
    let dashing = state.dash_timer > 0.0;
    let starts = !dashing && (input.ex_pressed || has_buffered(state, 3));
    let w = ws(state);
    (w.arts.claimed, w.arts.press) = (true, input.ex_pressed);
    w.arts.dashing = dashing;
    if starts {
        w.firing_latched = false;
    }
    true
}

/// LevelPlayerWeaponManager.StartSuper, despues del motor: el cuadro de la pulsacion aun se mueve (Steam flower 113020
/// f2216, veggies 111000 f1771) y el siguiente con fila ya es el del salto.
pub fn start_super(state: &mut GameState, dt: f32) {
    let claimed = core::mem::replace(&mut ws(state).arts.claimed, false);
    if !claimed
        || !ready(state)
        || state.hp <= 0
        || state.dash_timer > 0.0
        || state.hit_stun_timer > 0.0
        || !(ws_ref(state).arts.press || has_buffered(state, 3))
    {
        return;
    }
    clear_buffer(state);
    let scale_y = gravity_dir(state);
    let (x, y, facing, airborne) = (state.x, state.y, if state.facing >= 0 { 1 } else { -1 }, !state.grounded);
    let w = ws(state);
    let art = w.super_art;
    // La pausa deja FixedDelta en 0 antes de fireWeapon_cr: el cuadro no cuenta para la cadencia (Steam 111818: tiros
    // a -1 y +8 de la pulsacion, uno mas que el ritmo normal).
    w.firing_latched = false;
    if !w.fire_ready && !w.arts.dashing {
        w.fire.t = (w.fire.t - dt).max(0.0);
    }
    let a = &mut w.arts;
    (a.intro, a.clip_t) = (art, dt);
    (a.x, a.y, a.facing, a.airborne) = (x, y, facing, airborne);
    a.scale_y = scale_y;
    if art == SUPER_INVINCIBLE {
        // OnSuper no toca la barra de este super: la vacia emptySuper_cr al soltar al jugador.
        a.inv = Invincible { on: true, wait: 0.0, meter: SUPER_METER_MAX };
        state.super_used = state.super_used.saturating_add(5);
    } else {
        a.ghost = Ghost::OFF;
        state.super_meter = 0.0;
    }
    // LevelPlayerParryEffect.OnWeaponCancel. El LeaveGround de StartSuper espera a step_intro: nada lo ve en la pausa, y
    // la fila de Steam de este cuadro (postfix del motor) aun trae Grounded = 1.
    state.parry_timer = 0.0;
    state.parry_fx = 0;
    state.is_shooting = false;
    set_anim(state, 2, dt);
}

/// LevelPlayerMotor.LeaveGround + jumpManager.state = Used.
fn leave_ground(state: &mut GameState) {
    state.grounded = false;
    state.devil.grounded_plat = -1;
    state.ducking = false;
    state.locked = false;
    state.jump_holding = false;
    state.jump_timer = 0.0;
    state.y_norm = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.ex_recoil = 0;
}

/// Un cuadro con el mundo en pausa. El evento EndPlayerAnimation suelta al jugador: Steam deja 79 cuadros sin filas con
/// la II (80 si el Animator cae justo en 1.3333) y 157 con la III.
pub(super) fn step_intro(state: &mut GameState, dt: f32) {
    let a = &mut ws(state).arts;
    a.clip_t += dt;
    let art = a.intro;
    let end = if art == SUPER_INVINCIBLE { SUPER_INVINCIBLE_INTRO } else { SUPER_GHOST_INTRO };
    if a.clip_t + CLIP_EPS < end {
        return;
    }
    a.intro = 0;
    if art == SUPER_INVINCIBLE {
        // EndPlayerAnimation reinicia super_cr y OnSuperEnd arranca emptySuper_cr: los dos suman ya este Delta.
        a.inv.wait = dt;
        a.inv.drain(dt);
        state.super_meter = a.inv.meter;
    } else {
        a.ghost = Ghost::released(a);
    }
    // LevelPlayerMotor.OnSuperEnd -> DoPostSuperHop, tambien desde el suelo (StartSuper ya hizo LeaveGround).
    leave_ground(state);
    state.y_norm = if art == SUPER_INVINCIBLE { SUPER_INVINCIBLE_KNOCK_UP } else { SUPER_KNOCK_UP };
    // PauseManager.Unpause vuelve a llamar PlayerStatsManager.OnEnable: charmSuperBuilder_cr empieza de cero.
    ws(state).coffee_timer = 0.0;
    let hop = state.y_norm;
    charm_leave_ground(state);
    state.y_norm = hop;
}

impl Invincible {
    /// Reloj de super_cr.
    pub(super) fn wait(&self) -> f32 {
        self.wait
    }

    fn drain(&mut self, dt: f32) {
        self.meter = (self.meter - SUPER_METER_MAX * dt / SUPER_INVINCIBLE_FX_TIME).max(0.0);
    }
}

/// FixedUpdate del fantasma y del corazon, y los golpes de esa fisica.
pub fn fixed(state: &mut GameState, dt: f32) {
    if ws_ref(state).arts.ghost.active() {
        super_ghost::fixed(state, dt);
    }
    if ws_ref(state).arts.heart.active {
        super_ghost::raise_heart(state, dt);
    }
}

/// Update y Animator, despues del combate. Un parry de este cuadro ya dejo Delta en 0.
pub fn late(state: &mut GameState, dt: f32) {
    if ws_ref(state).arts.inv.on {
        // CanGainSuperMeter == false: lo que otros sumaron a la barra este cuadro no cuenta.
        state.super_meter = ws_ref(state).arts.inv.meter;
    }
    if state.hitstop_timer > 0.0 {
        return;
    }
    let a = &mut ws(state).arts;
    if a.inv.on {
        a.clip_t += dt;
        a.inv.drain(dt);
        if wait_done(&mut a.inv.wait, SUPER_INVINCIBLE_TIME, dt) {
            a.inv.on = false;
        }
        let meter = a.inv.meter;
        state.super_meter = meter;
    }
    if ws_ref(state).arts.ghost.active() {
        super_ghost::late(state, dt);
    }
}
