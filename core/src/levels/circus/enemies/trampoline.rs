//! CircusPlatformingLevelTrampoline: persigue al jugador a lo ancho de la carpa y lo lanza cuando pisa su suelo solido.
use super::*;

/// BoxCollider2D: centro relativo y semiejes.
const BOX: (f32, f32, f32, f32) = (-1.543_571_5, 23.0, 119.156_425, 45.0);
const X: f32 = MOVERS[TRAMP_MOVER].ox;
const Y: f32 = MOVERS[TRAMP_MOVER].oy;
const BOUNDS: f32 = 2000.0;
const MAX_SPEED: f32 = 850.0;
const ACCEL: f32 = 650.0;
const KNOCK_UP: f32 = -1.6;
/// AwakeningZone (CheckIfShouldSleep; solo cambia el clip).
const AWAKENING: f32 = 200.0;
/// Clips: Bounce A/B 7 cuadros a 24 Hz.
const BOUNCE_LEN: f32 = 7.0 / 24.0;

#[derive(Clone, Copy)]
pub struct Trampoline {
    pub x: f32,
    pub vx: f32,
    /// loop_cr: WaitForSeconds(0.2) antes de moverse.
    wait: UWait,
    /// Animator: parametro Sleep y tiempo del clip de rebote (< 0 = Idle).
    pub sleep: bool,
    pub bounce_t: f32,
}

pub fn init() -> Trampoline {
    Trampoline { x: X, vx: 0.0, wait: UWait { t: 0.0, time: 0.2 }, sleep: false, bounce_t: -1.0 }
}

/// Un cuadro de loop_cr.
pub fn update(s: &mut Trampoline, px: f32, dt: f32) {
    if s.bounce_t >= 0.0 {
        s.bounce_t += dt;
        if s.bounce_t >= BOUNCE_LEN {
            s.bounce_t = -1.0;
        }
    }
    if !s.wait.poll(dt) {
        return;
    }
    if px > s.x {
        s.vx = if s.x < X + BOUNDS { s.vx + ACCEL * dt } else { 0.0 };
    } else {
        s.vx = if s.x > X - BOUNDS { s.vx - ACCEL * dt } else { 0.0 };
    }
    s.vx = s.vx.clamp(-MAX_SPEED, MAX_SPEED);
    s.x += s.vx * dt;
    if s.x < X - BOUNDS {
        s.x = X - BOUNDS;
        s.vx = 0.0;
    } else if s.x > X + BOUNDS {
        s.x = X + BOUNDS;
        s.vx = 0.0;
    }
    if px < X + BOUNDS + AWAKENING && px > X - BOUNDS - AWAKENING {
        s.sleep = false;
    } else if s.x >= X + BOUNDS || s.x <= X - BOUNDS {
        s.sleep = true;
    }
}

/// OnCollision (Enter/Stay) con el jugador en el suelo -> LevelPlayerMotor.OnTrampolineKnockUp. La colision usa la caja
/// de este tick: al aterrizar en el aire (50 x 50) por encima de y = 61 aun no toca y rebota un cuadro despues.
pub fn bounce(state: &mut GameState) {
    if !state.grounded || state.hp <= 0 {
        return;
    }
    let (cy, hw, hh) = player_combat_box(state);
    let x = game_ref(state).en.tramp.x;
    if !util::box_box(x + BOX.0, Y + BOX.1, BOX.2, BOX.3, state.x, cy, hw, hh) {
        return;
    }
    state.hit_stun_timer = 0.0;
    state.dash_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.parry_timer = 0.0;
    super::super::motor::leave_ground(state, false);
    state.y_norm = KNOCK_UP;
    state.air_dash_used = false;
    state.parry_ready = true;
    let g = game(state);
    g.knock_t = 0.0;
    g.en.tramp.bounce_t = 0.0;
    g.en.sfx |= SFX_TRAMPOLINE;
}
