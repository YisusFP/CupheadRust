//! Cuadro de los proyectiles de las armas no-Peashooter: movimiento (modulos de `kinds/`, validados contra
//! `_shots.csv`), choque con el jefe y salida de pantalla.
//!
//! Choques (CircleCollider2D de cada prefab contra el collider del jefe, `enemy_hit_circle`):
//! - Spread basico r24 (1.24), hijo del Spread EX r50 (4.3, Ex), Charge basico (6 / 46), Chaser basico r5
//!   (2.85), Lobber basico r20 (11.6), Roundabout basico r30 (8.5): BasicProjectile muere al tocar.
//! - Chaser EX r10 (7, Ex) muere al tocar. Lobber EX r40 explota (WeaponArcProjectileExplosion r140, 28).
//! - Charge EX r119.7 (26) pega una vez. Roundabout EX r60 (5 cada 0.3 s, congela 0.1 s, muere pasados 35).
//! Por ahora solo se prueba contra el jefe principal (no rabanos, minions ni proyectiles destructibles).
use super::kinds::boomerang_ex;
use super::kinds::bouncer_ex;
use super::kinds::charge_ex;
use super::kinds::homing_ex::{self, HomingState};
use super::kinds::{boomerang, bouncer, homing};
use super::loadout::{homing_targets, ws, ws_ref};
use super::*;
mod ex;
use self::ex::*;
mod shots;
use self::shots::*;

const BOUNCER_BASIC_RADIUS: f32 = 20.0;
const HOMING_BASIC_RADIUS: f32 = 5.0;
const BOOMERANG_BASIC_RADIUS: f32 = 30.0;
const HOMING_EX_RADIUS: f32 = 10.0;
const HOMING_DESTROY_PAD: f32 = 50.0;
const BOUNCER_EX_EXPLOSION_RADIUS: f32 = 140.0;
/// AbstractProjectile: ContainsPoint(position, (150, 150)).
const SCREEN_PAD: f32 = 150.0;

/// AbstractCupheadCamera.CalculateContainsBounds(padding).Contains(point) con la posicion de la camara (con temblor).
pub(super) fn record_death(state: &mut GameState, kind: u8, x: f32, y: f32) {
    let w = ws(state);
    if (w.n_deaths as usize) < w.deaths.len() {
        w.deaths[w.n_deaths as usize] = (kind, x, y);
        w.n_deaths += 1;
    }
}

pub(crate) fn on_screen(state: &GameState, x: f32, y: f32, pad: f32) -> bool {
    if crate::levels::is_platforming(state.level_id) {
        return crate::levels::platforming_on_screen(state, x, y, (pad, pad, pad));
    }
    let (px, py) = ws_ref(state).cam_bounds;
    let (cx, cy, ortho) = if state.level_id == LEVEL_DEVIL && state.devil.cam_zoom > 0.0 {
        projectile_camera(
            (px, py, 360.0),
            (state.cam_x + state.shake_x, state.shake_y + state.devil.cam_y_off, 360.0 / state.devil.cam_zoom),
        )
    } else {
        (px, py, 360.0)
    };
    let hw = ortho * 1.777_777_8 + pad;
    let hh = ortho + pad;
    x >= cx - hw && x < cx + hw && y >= cy - hh && y < cy + hh
}

fn arena_floor_y(state: &GameState) -> f32 {
    match state.level_id {
        LEVEL_FLOWER => crate::levels::flower::GROUND_Y,
        LEVEL_FROGS => crate::levels::frogs::FROGS_GROUND_Y,
        LEVEL_CLOWN => crate::levels::clown::FLOOR,
        LEVEL_BARONESS => crate::levels::baroness::FLOOR,
        LEVEL_GRIM => crate::levels::grim::floor_y(),
        LEVEL_BEE => crate::levels::bee::floor_y(),
        LEVEL_PIRATE => crate::levels::pirate::FLOOR,
        LEVEL_MOUSE => crate::levels::mouse::FLOOR,
        LEVEL_SALLY => crate::levels::sally::FLOOR,
        LEVEL_TRAIN if crate::types::ISLAS_2_3 => crate::levels::train::floor_y(),
        id if crate::levels::dice_palace::is_palace(id) => crate::levels::dice_palace::floor(id),
        LEVEL_SLIME => SLIME_GROUND_Y,
        LEVEL_DEVIL if state.devil.underground => -10000.0,
        LEVEL_DEVIL => state.ground_y,
        LEVEL_CUSTOM if crate::types::ISLAS_2_3 => {
            let a = &crate::levels::custom::game_ref(state).spec().arena;
            if a.hazard_floor { -10000.0 } else { a.ground_y }
        }
        _ => GROUND_Y,
    }
}

/// Choque de un proyectil basico (CollisionDeath.PlayerProjectileDefault) con lo que tiene DamageReceiver, en el
/// mismo orden que las balas del Peashooter (bullets.rs): jefe, Rabano secreto y mini zanahorias
/// (Veggies_Carrot_Homing, CarrotHitbox). Devuelve true si pego.
fn hit_boss(state: &mut GameState, x: f32, y: f32, r: f32, dmg: f32, ex: bool) -> bool {
    hit_projectile(state, x, y, r, dmg, ex, false)
}

fn hit_projectile(state: &mut GameState, x: f32, y: f32, r: f32, dmg: f32, ex: bool, roundabout: bool) -> bool {
    if state.hp <= 0 || state.level_won {
        return false;
    }
    if enemy_hit_circle(x, y, r, state) {
        // En el bosque la bala muere al tocar cualquier collider con tag Enemy (CollisionDeath.Enemies), aunque su
        // DamageReceiver este apagado (Chomper, Spiker, seta escondida).
        if damage_boss(state, dmg, !ex, true) || crate::levels::is_platforming(state.level_id) {
            return true;
        }
    }
    if state.level_id == LEVEL_DEVIL && crate::levels::devil::check_devil_minion_hit(state, x, y, r, dmg, !ex, true) {
        return true;
    }
    hit_targets(state, x, y, r, dmg, ex, if roundabout { Contact::Roundabout } else { Contact::Single })
}

enum Contact {
    Single,
    Area,
    Roundabout,
}

fn hit_area_secondary(state: &mut GameState, x: f32, y: f32, r: f32, dmg: f32) -> bool {
    let mut hit = hit_targets(state, x, y, r, dmg, true, Contact::Area);
    if state.level_id == LEVEL_DEVIL
        && crate::levels::devil::check_devil_minion_beam(
            state,
            x,
            y,
            r,
            r,
            dmg * super::loadout::charm_damage_mult(state),
        )
    {
        hit = true;
    }
    hit
}

fn hit_secondary(state: &mut GameState, x: f32, y: f32, r: f32, dmg: f32, ex: bool) -> bool {
    hit_targets(state, x, y, r, dmg, ex, Contact::Single)
}

fn hit_targets(state: &mut GameState, x: f32, y: f32, r: f32, dmg: f32, ex: bool, contact: Contact) -> bool {
    let area = matches!(contact, Contact::Area);
    // Conservar el alcance anterior de Roundabout hasta revisar el barrido
    // de regreso (regresion de una muestra en Steam 180758).
    let scale = if matches!(contact, Contact::Roundabout) { 0.5 } else { 1.0 };
    let mut hit = false;
    if state.veggies.radish.active && !state.veggies.radish.dead {
        let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
        if (x - rcx).abs() < rhw + r && (y - rcy).abs() < rhh + r {
            damage_radish(state, dmg, !ex, true);
            hit = true;
            if !area {
                return true;
            }
        }
    }
    for idx in 0..MAX_ENEMY_BULLETS {
        let eb = state.enemy_bullets[idx];
        if eb.active
            && crate::levels::veggies::carrot_minis::collider_on(&eb)
            && mini_carrot_hurtbox_hit(x, y, r, &eb, mini_scale(idx) * scale)
        {
            let effective_dmg = dmg * super::loadout::charm_damage_mult(state);
            if !ex {
                state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
            }
            state.enemy_bullets[idx].hp -= effective_dmg;
            if eb.hp > 0.0 && state.enemy_bullets[idx].hp <= 0.0 {
                state.enemy_bullets[idx].death_delay = 0.10;
                state.sfx_flags |= SFX_CARROT_BOMB;
            }
            hit = true;
            if !area {
                return true;
            }
        }
    }
    hit
}

/// Impacto simultaneo (WeaponChargeExBurst / DamageDealer): dana a cada blanco solapado.
fn hit_all_targets_ex(state: &mut GameState, x: f32, y: f32, r: f32, dmg: f32) -> bool {
    if state.hp <= 0 || state.level_won {
        return false;
    }
    let mut hit = false;
    if enemy_hit_circle(x, y, r, state) && damage_boss(state, dmg, false, true) {
        hit = true;
    }
    if state.veggies.radish.active && !state.veggies.radish.dead {
        let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
        if (x - rcx).abs() < rhw + r && (y - rcy).abs() < rhh + r {
            damage_radish(state, dmg, false, true);
            hit = true;
        }
    }
    let effective_dmg = dmg * super::loadout::charm_damage_mult(state);
    for idx in 0..MAX_ENEMY_BULLETS {
        let eb = state.enemy_bullets[idx];
        if eb.active
            && crate::levels::veggies::carrot_minis::collider_on(&eb)
            && mini_carrot_hurtbox_hit(x, y, r, &eb, mini_scale(idx))
        {
            state.enemy_bullets[idx].hp -= effective_dmg;
            if eb.hp > 0.0 && state.enemy_bullets[idx].hp <= 0.0 {
                state.enemy_bullets[idx].death_delay = 0.10;
                state.sfx_flags |= SFX_CARROT_BOMB;
            }
            hit = true;
        }
    }
    hit
}

pub fn update(state: &mut GameState, dt: f32) {
    if matches!(
        state.level_id,
        LEVEL_BLIMP
            | LEVEL_SHMUP_TUTORIAL
            | LEVEL_DJIMMI
            | LEVEL_WALLY
            | LEVEL_ROBOT
            | LEVEL_MERMAID
            | LEVEL_DICE_HORSE
            | LEVEL_DICE_MEMORY
    ) || crate::levels::custom::flying(state)
    {
        return;
    }
    let (sx_cam, sy_cam) = (state.cam_x + state.shake_x, state.shake_y);
    let (sx, sy, sf, ax, ay, dk, gr, lk) =
        (state.x, state.y, state.facing, state.aim_x, state.aim_y, state.ducking, state.grounded, state.locked);
    let active_w = super::loadout::active_weapon(state);
    let w = super::loadout::ws(state);
    w.frame_start = (sx, sy);
    w.aim_facing = w.prev_facing;
    w.prev_facing = sf;
    w.prev_aim_x = ax;
    w.prev_aim_y = ay;
    // LevelPlayerWeaponManager: al aterrizar sin bloqueo, mirar verticalmente
    // hacia abajo ya usa Pose.Duck antes de que el motor actualice Ducking.
    // Steam 180243 f928 (horizontal) y f937 (bloqueo, vertical).
    w.prev_ducking = dk || (gr && !lk && ax == 0 && ay < 0);
    w.prev_grounded = gr;
    // Pose Run del Animator: se decide con el estado al final del cuadro anterior (ya aterrizado). Steam 180758
    // f501: aterriza en f500 caminando y dispara con la boca de correr (70, 46), no la de parado (78, 64).
    w.prev_running = w.cur_running && gr && !w.prev_ducking && !lk;
    // fireWeapon_cr avanza aunque try_shoot no corra (EX, golpe...); sin try_shoot el boton no cuenta.
    if !w.shot_seen {
        w.firing_latched = false;
        if active_w == WEAPON_CHARGE {
            w.charge.tick_cooldown(dt);
        }
    }
    w.shot_seen = false;
    w.n_deaths = 0;
    w.cam_bounds = w.cam_prev;
    w.cam_prev = (sx_cam, sy_cam);
    super::fx::step(state, dt);
    // BasicSoundLoop (BeginBasic) / StopLoopSound (EndBasic) del Spread y el Chaser; el Chaser suena ademas su inicio
    let weapon_now = super::loadout::active_weapon(state);
    // LevelPlayerWeaponManager: OnDash / StartEx / dano llaman EndBasic y el siguiente cuadro con disparo, BeginBasic
    let firing_now = ws_ref(state).firing_latched
        && state.hp > 0
        && state.dash_timer <= 0.0
        && state.ex_timer <= 0.0
        && state.hit_stun_timer <= 0.0;
    let loop_bits = match weapon_now {
        WEAPON_SPREAD if firing_now => super::sfx::WSFX_LOOP_SPREAD,
        WEAPON_HOMING if firing_now => super::sfx::WSFX_LOOP_HOMING,
        _ => 0,
    };
    let w = ws(state);
    if loop_bits & super::sfx::WSFX_LOOP_HOMING != 0 && w.loop_prev & super::sfx::WSFX_LOOP_HOMING == 0 {
        w.sfx |= super::sfx::WSFX_HOMING_START;
    }
    w.sfx |= loop_bits;
    w.loop_prev = loop_bits;
    let weapon = super::loadout::active_weapon(state);
    let dashing = state.dash_timer > 0.0;
    let wid = super::loadout::weapon_id(weapon);
    let w = super::loadout::ws(state);
    w.fire_ready = w.fire.tick(wid, dashing, dt);
    step_pool(state, dt);
    step_bouncers(state, dt);
    step_boomerangs(state, dt);
    step_homings(state, dt);
    step_homing_ex(state, dt);
    step_bouncer_ex(state, dt);
    step_charge_ex(state, dt);
    step_boomerang_ex(state, dt);
}
