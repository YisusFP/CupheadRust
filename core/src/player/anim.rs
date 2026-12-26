// Extraido de player.rs (sin cambios de logica).
use super::*;

/// anim_player_*_fire.anim: 3 cuadros a 24.
const FIRE_LEN: f32 = 0.125;
/// STOP_SHOOTING_DELAY = 0.0833 s: al soltar el boton, la capa ShootRun sigue estos cuadros.
const RUN_AIM_FRAMES: u8 = 6;

/// Memoria del gesto de disparo (LevelPlayerAnimationController).
#[repr(C)] // va dentro de IntroPlayer (shared/house_tutorial.h)
#[derive(Clone, Copy, Default)]
pub struct ShootGesture {
    /// Trigger OnFire por consumir.
    pub on_fire: bool,
    /// WeaponManager.IsShooting del cuadro anterior: el que ve el Animator (Steam veggies 215735 f0 -> f1).
    pub shooting: bool,
    /// Cuadros que le quedan a ShootRun tras soltar el boton.
    pub run_aim: u8,
    /// Rama del Animator (STILL_*) y cuadros que le faltan para llegar a su *_hold.
    pub branch: u8,
    pub settle: u8,
    /// Rama y clip *_fire del cuadro anterior: el Animator tambien los ve un cuadro tarde.
    pub seen: [u8; 2],
}

/// Ramas del Animator en suelo y quieto. 0: corriendo, en el aire, golpeado...
const STILL_GROUND: u8 = 1;
const STILL_LOCKED: u8 = 2;
const STILL_DUCK: u8 = 3;

/// Clip *_hold (ANIM_HOLD_* de shared/player_hold_atlas.h) de cada clip *_fire.
const fn hold_of(fire: u8) -> u8 {
    match fire {
        5 => 45,
        6 => 46,
        7 => 47,
        14 => 48,
        15 => 49,
        _ => 50,
    }
}

impl ShootGesture {
    pub(crate) const NEW: ShootGesture = ShootGesture {
        on_fire: false,
        shooting: false,
        run_aim: 0,
        branch: STILL_GROUND,
        settle: 0,
        seen: [STILL_GROUND, 5],
    };

    /// Una vez por cuadro. Devuelve (Shooting del Animator, capa ShootRun).
    pub(crate) fn tick(&mut self, is_shooting: bool) -> (bool, bool) {
        let shooting = core::mem::replace(&mut self.shooting, is_shooting);
        self.run_aim = if shooting { RUN_AIM_FRAMES } else { self.run_aim.saturating_sub(1) };
        (shooting, self.run_aim > 0)
    }

    /// Corriendo, en el aire o en un parry: no hay gesto (la carrera lleva su propia capa).
    pub(crate) fn leave(&mut self) {
        (self.on_fire, self.branch, self.seen) = (false, 0, [0; 2]);
    }

    /// Clip de una postura quieta: `still` = (agachado, apuntado fijo, aim_x, aim_y). animator_player.controller:
    /// *_fire salta con un tiro y no se corta; *_hold espera al siguiente. El tiro que cae en un cambio de clip no hace
    /// gesto: el Peashooter, con uno cada 8 cuadros, lo hace en uno si y otro no (Steam veggies 215735). None: el
    /// jugador no esta disparando.
    pub(crate) fn still(
        &mut self,
        now: (u8, f32),
        still: (bool, bool, i8, i8),
        shooting: bool,
        fired: bool,
        dt: f32,
    ) -> Option<(u8, f32)> {
        let (ducking, locked, aim_x, aim_y) = still;
        let branch = if ducking {
            STILL_DUCK
        } else if locked {
            STILL_LOCKED
        } else {
            STILL_GROUND
        };
        let [branch, fire] = core::mem::replace(&mut self.seen, [branch, still_pose(ducking, aim_x, aim_y)]);
        if branch == 0 {
            return None;
        }
        let hold = hold_of(fire);
        let (anim, t) = (now.0, now.1 + dt);
        let from = core::mem::replace(&mut self.branch, branch);
        if from != branch {
            // Start y Locked_* (o Idle), y el cuadro en que entra a *_hold.
            self.settle = if from == STILL_LOCKED || branch == STILL_LOCKED { 3 } else { 1 };
            if from == 0 {
                self.on_fire = false;
                return None; // un cuadro de Idle
            }
        }
        if self.settle > 0 {
            self.settle -= 1;
            self.on_fire = false;
            return shooting.then_some((hold, if anim == hold { t } else { 0.0 }));
        }
        if !matches!(anim, 5..=7 | 13..=15 | 45..=50) {
            self.on_fire = false;
            return shooting.then_some((hold, 0.0));
        }
        if anim == fire && t < FIRE_LEN - 1e-4 {
            self.on_fire |= fired;
            return Some((fire, t));
        }
        if anim < 45 {
            return Some((hold_of(anim), if anim == fire { t - FIRE_LEN } else { 0.0 }));
        }
        if anim == hold && (self.on_fire || fired) {
            self.on_fire = false;
            return Some((fire, 0.0));
        }
        shooting.then_some((hold, if anim == hold { t } else { 0.0 }))
    }
}

/// Clip *_fire de la postura en suelo, quieto o con el apuntado fijo.
fn still_pose(ducking: bool, aim_x: i8, aim_y: i8) -> u8 {
    match (aim_y.signum(), aim_x == 0) {
        _ if ducking => 13,
        (1, true) => 6,
        (1, false) => 7,
        (-1, true) => 14,
        (-1, false) => 15,
        _ => 5,
    }
}

/// Eleccion del clip del jugador al final del cuadro y polvo de carrera (OnRunDust).
pub(super) fn finish_anim(state: &mut GameState, input: &InputState, dt: f32) {
    let fired = state.sfx_flags & SFX_SHOOT != 0;
    let mut gesture = crate::weapons::loadout::ws(state).gesture;
    let (shooting, run_shoot) = gesture.tick(state.is_shooting);
    let still = state.parry_timer <= 0.0 && state.grounded && (state.ducking || state.locked || input.move_x == 0);
    let clip = if still {
        let pose = (state.ducking, state.locked, state.aim_x, state.aim_y);
        gesture.still((state.anim_id, state.anim_time), pose, shooting, fired, dt)
    } else {
        gesture.leave();
        None
    };
    crate::weapons::loadout::ws(state).gesture = gesture;
    if let Some((id, t)) = clip {
        (state.anim_id, state.anim_time) = (id, t);
        return;
    }
    let new_anim: u8 = if state.parry_timer > 0.0 {
        8
    } else if !state.grounded {
        2
    } else if state.ducking {
        if state.duck_trans_timer > 0.0 { 31 } else { 3 }
    } else if !state.locked && input.move_x != 0 {
        if state.turn_timer > 0.0 {
            if run_shoot { 33 } else { 32 }
        } else if run_shoot {
            if state.aim_y > 0 { 12 } else { 11 }
        } else {
            1
        }
    } else {
        0
    };

    let prev_anim = state.anim_id;
    let prev_t = state.anim_time;
    set_anim(state, new_anim, dt);

    // anim_player_run.anim: OnRunDust en t=0.25s y t=0.50s del ciclo de 16 frames @24fps (0.6667s)
    if state.grounded && (new_anim == 1 || new_anim == 11 || new_anim == 12) && prev_anim == new_anim {
        const CYCLE: f32 = 16.0 / 24.0;
        let a = prev_t % CYCLE;
        let b = a + dt;
        if (a < 0.25 && b >= 0.25) || (a < 0.50 && b >= 0.50) {
            let rx = state.x - (state.facing as f32) * 14.0;
            crate::vfx::spawn_vfx(state, VFX_RUN_DUST, 0, rx, state.ground_y + 8.0, 0.0, 0.0, 0.0, 0.0, 1);
        }
    }
}
