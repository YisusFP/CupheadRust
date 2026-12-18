//! Disparo y EX del arma activa (AbstractLevelWeapon.fireWeapon_cr / BeginEx): step_fire, spawn_ex y ayudas del arnes.
use super::kinds::boomerang;
use super::kinds::boomerang_ex;
use super::kinds::bouncer;
use super::kinds::charge;
use super::kinds::charge_ex;
use super::kinds::homing;
use super::kinds::homing_ex;
use super::kinds::{bouncer_ex, spread, spread_ex};
use super::loadout::*;
use super::*;

/// Al empezar un EX, Charge suelta inmediatamente si estaba cargando (en C#, IsShooting pasa a false).
pub fn on_ex_start(state: &mut GameState, input: &InputState, dt: f32) {
    ws(state).switched_in_ex = false;
    if active_weapon(state) == WEAPON_CHARGE {
        let w = ws(state);
        if w.charge.charging || w.charge.already_released {
            w.firing_latched = true;
            step_fire(state, input, false, dt);
            ws(state).firing_latched = false;
        }
    }
}

/// Disparo basico de las armas que no son Peashooter (AbstractLevelWeapon.fireWeapon_cr). Corre cada cuadro
/// de control normal; `firing` = boton sostenido y el jugador puede disparar.
pub fn step_fire(state: &mut GameState, _input: &InputState, firing: bool, dt: f32) {
    let weapon = active_weapon(state);
    let dashing = state.dash_timer > 0.0;
    let firing = core::mem::replace(&mut ws(state).firing_latched, firing);
    ws(state).shot_seen = true;
    let fire_now = if weapon == WEAPON_CHARGE {
        let blocked = dashing || state.ex_timer > 0.0 || state.hit_stun_timer > 0.0;
        let (on0, full0) = (ws(state).charge.effect_on, ws(state).charge.fully_charged);
        let r = ws(state).charge.step(firing, blocked, dt);
        let (on1, full1) = (ws(state).charge.effect_on, ws(state).charge.fully_charged);
        if on1 && !on0 {
            super::sfx::emit(state, super::sfx::WSFX_CHARGE_START);
        }
        if full1 && !full0 && on1 {
            super::sfx::emit(state, super::sfx::WSFX_CHARGE_READY);
        }
        r
    } else {
        let w = ws(state);
        w.shot_seen = true;
        // fireWeapon_cr mira motor.Dashing con el estado del inicio del cuadro (ya va en fire_ready): el dash que
        // empieza en este cuadro no corta el disparo (Steam 180243 f4323: dash y Chaser en el mismo cuadro).
        if w.fire_ready && firing {
            w.fire.t = 0.0;
            w.fire_ready = false;
            Some(false)
        } else {
            None
        }
    };
    let Some(full) = fire_now else { return };
    state.sfx_flags |= SFX_SHOOT;
    let w_ref = ws_ref(state);
    let (px, py) = w_ref.frame_start;
    let (mx, my) = super::shoot::muzzle_for(
        w_ref.prev_facing,
        w_ref.prev_aim_x,
        w_ref.prev_aim_y,
        w_ref.prev_ducking,
        w_ref.prev_grounded,
        w_ref.prev_running,
    );
    // Pose EX, incluso en el aire (Steam 225815, f1103 y f1954).
    let (mx, my) = if state.ex_timer > 0.0 && w_ref.switched_in_ex { (0.0, 54.0) } else { (mx, my) };
    let (x, y) = (px + mx, py + my);
    // Steam 180133 f155: al girar el origen ya mira a la derecha, pero el abanico
    // conserva el angulo de UpdateAim. GetBulletRotation usa la pose actual al agacharse.
    let facing = if !w_ref.prev_ducking {
        w_ref.aim_facing
    } else {
        w_ref.prev_facing
    };
    let rot = pose_angle(w_ref.prev_aim_x, w_ref.prev_aim_y, facing, w_ref.prev_ducking);
    let look = w_ref.prev_facing as f32;
    let ducking = state.ducking;
    // Player_Weapon_*_Muzzle (basicEffectPrefab) en la boca del arma.
    // WeaponCharge.fireBasic apaga basicEffectPrefab cuando fullyCharged == true.
    let mk = super::fx::muzzle_kind(weapon);
    if mk != 0 && !(weapon == WEAPON_CHARGE && full) {
        super::fx::push(state, mk, x, y, rot);
    }
    match weapon {
        WEAPON_SPREAD => spread::fire_basic(&mut ws(state).pool, x, y, rot),
        WEAPON_CHARGE => {
            super::sfx::emit(state, if full { super::sfx::WSFX_CHARGE_FULL } else { super::sfx::WSFX_CHARGE_SMALL });
            let mut s = charge::fire_basic(x, y, rot, full);
            s.ignore_ground = full && ducking;
            ws(state).pool.spawn(s);
        }
        WEAPON_BOUNCER => {
            super::sfx::emit(state, super::sfx::WSFX_BOUNCER);
            let s = bouncer::fire_basic(x, y, rot);
            if let Some(slot) = ws(state).bouncers.iter_mut().find(|b| !b.active) {
                *slot = s;
            }
        }
        WEAPON_BOOMERANG => {
            super::sfx::emit(state, super::sfx::WSFX_BOOMERANG);
            let w = ws(state);
            let s = boomerang::fire_basic(x, y, rot, look, &mut w.boomerang_index);
            if let Some(slot) = w.boomerangs.iter_mut().find(|b| !b.active) {
                *slot = s;
            }
        }
        WEAPON_HOMING => {
            let (t, n) = homing_targets(state);
            let s = homing::fire_basic(x, y, rot, &t[..n], &mut ws(state).urand);
            if let Some(slot) = ws(state).homings.iter_mut().find(|b| !b.active) {
                *slot = s;
            }
        }
        _ => {}
    }
}

/// `firing` del WeaponManager sin pasar por fireWeapon_cr (dash: motor.Dashing hace `continue`).
pub fn latch_only(state: &mut GameState, input: &InputState) {
    let firing = state.hp > 0 && !state.level_won && input.shoot_held;
    let w = ws(state);
    w.firing_latched = firing;
    w.shot_seen = true;
}

/// LevelPlayerWeaponManager.StartEx -> UpdateAim: corre en el Update del cuadro de la pulsacion, con el LookDirection
/// de ese FixedUpdate (`ex_aim`) y el localScale.x que el jugador tenia antes de voltearse en ese cuadro (la
/// orientacion de la fila anterior, `aim_facing`). Steam 180243 f2377: (0,1) -> Up aunque la fila siguiente traiga
/// (1,1); 180758 f4638: (-1,1) mirando aun a la derecha -> Up_D = 45, y el volteo lo deja en 315.
pub fn start_ex_aim(state: &mut GameState) {
    let facing = ws_ref(state).aim_facing;
    let rot = pose_angle(state.ex_aim_x, state.ex_aim_y, facing, false);
    let w = ws(state);
    w.ex_aim_rot = rot;
    w.ex_aim_facing = facing;
}

/// LevelPlayerWeaponManager.FireEx: el EX del arma en uso desde ExRoot.
pub fn fire_ex(state: &mut GameState) {
    // El evento de animacion del EX (Update) crea el proyectil despues del FixedUpdate: en la fila de Steam del
    // cuadro siguiente aparece quieto en ExRoot (180243 f2393 ex_fire -> f2394 los 8 hijos sin mover). Se crea en
    // flush_pending_ex, despues de mover los proyectiles de ese cuadro.
    ws(state).pending_ex = true;
}

/// fireWeapon_cr en el cuadro en que empieza una pausa (PauseManager deja FixedDelta en 0): no suma tiempo, pero
/// si ya llego a rapidFireRate dispara (Steam 180758: parry en f1301 con disparo en f1301; parry en f324 a 3
/// cuadros del disparo anterior sin avanzar el temporizador). Solo lo usa el arnes Golden Master.
#[cfg(test)]
pub fn fire_on_pause_frame(state: &mut GameState, input: &InputState) {
    let rate = weapon_id(active_weapon(state)).fire_rate();
    let w = ws(state);
    w.fire_ready = w.fire.t >= rate;
    super::try_shoot(state, input, 0.0);
}

/// Crea el EX pendiente (update.rs, despues de update_player_bullets / update_ex_bullets).
pub fn flush_pending_ex(state: &mut GameState) {
    if core::mem::replace(&mut ws(state).pending_ex, false) {
        spawn_ex(state);
    }
}

pub(super) fn spawn_ex(state: &mut GameState) {
    let weapon = active_weapon(state);
    if weapon == WEAPON_PEASHOT {
        fire_peashot_ex(state);
        return;
    }
    if ws_ref(state).switched_in_ex && matches!(weapon, WEAPON_SPREAD | WEAPON_BOUNCER) {
        let w = ws(state);
        w.fire.t = 0.0;
        w.fire_ready = false;
    }
    state.super_used = state.super_used.saturating_add(1);
    let (x, y) = (state.x, state.y + 70.0);
    // Steam veggies 180758 f4638: EX con (-1, 1) mirando a la derecha (Up_D -> 45) y el volteo a -1 en el mismo
    // cuadro: el Roundabout EX sale a 315 (= -45).
    let w = ws_ref(state);
    let rot = crate::math::wrap_degrees(if state.facing == w.ex_aim_facing { w.ex_aim_rot } else { -w.ex_aim_rot });
    let rad = rot.to_radians();
    let (dx, dy) = (crate::math::cosf(rad), crate::math::sinf(rad));
    crate::vfx::spawn_vfx(
        state,
        VFX_EX_DUST,
        0,
        state.x - dx * 15.0,
        state.y + 70.0 - dy * 15.0,
        dx,
        dy,
        0.0,
        0.0,
        state.facing,
    );
    match weapon {
        WEAPON_SPREAD => {
            super::sfx::emit(state, super::sfx::WSFX_SPREAD_EX);
            spread_ex::fire_ex(&mut ws(state).pool, x, y)
        }
        WEAPON_BOUNCER => {
            let s = bouncer_ex::fire_ex(x, y, rot);
            if let Some(slot) = ws(state).bouncer_ex.iter_mut().find(|b| !b.active) {
                *slot = s;
            }
        }
        WEAPON_CHARGE => {
            let b = charge_ex::fire_ex(x, y, rot);
            let w = ws(state);
            if let Some(i) = w.charge_ex.iter().position(|b| !b.active) {
                w.charge_ex[i] = b;
                w.charge_ex_hit[i] = false;
            }
        }
        WEAPON_BOOMERANG => {
            let b = boomerang_ex::fire_ex(x, y, rot, state.facing as f32, 1.0 / 60.0);
            let w = ws(state);
            if let Some(i) = w.boomerang_ex.iter().position(|b| !b.active) {
                w.boomerang_ex[i] = b;
                w.boomerang_ex_dmg[i] = 0.0;
                w.boomerang_ex_cd[i] = 0.0;
            }
        }
        WEAPON_HOMING => {
            // WeaponHoming.fireEx: los que siguen orbitando salen a perseguir (StopSwirling) antes de crear los nuevos
            let (t, n) = homing_targets(state);
            let n = usize::from(n > 0 && t[0].0 == 0);
            let list: [(f32, f32, f32, f32); 1] = [(t[0].1, t[0].2, 0.0, 0.0)];
            let cam = (state.cam_x, 0.0, 360.0);
            let w = ws(state);
            for h in w.homing_ex.iter_mut().filter(|h| h.active && h.state == homing_ex::HomingState::Swirling) {
                homing_ex::stop_swirling(h, &list[..n], cam);
            }
            let new = homing_ex::fire_ex(x, y, rot);
            let mut k = 0;
            for slot in w.homing_ex.iter_mut() {
                if k < new.len() && !slot.active {
                    *slot = new[k];
                    k += 1;
                }
            }
        }
        _ => {}
    }
}
