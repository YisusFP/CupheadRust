//! Lo que C++ dibuja y toca de los Super Arts II y III (`SuperArtsView` de shared/ffi_core.h).
use super::super_arts::SuperArts;
use super::super_ghost::{GHOST_OFF, GHOST_START, Ghost};
use super::*;
use crate::weapons::loadout::ws_ref;

/// anim_super_invincible_start.anim entero: el vaso gigante sigue en su sitio despues de soltar al jugador.
const INVINCIBLE_CLIP: f32 = 3.25;
/// PlayerSuperInvincible.invincibility_fx_cr en cuadros: dorado 3.3 s y despues cinco parpadeos de 0.125 s, que con
/// CupheadTime.WaitForSeconds son 8 cuadros cada uno.
const GOLD: i32 = 198;
const BLINK: i32 = 8;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct SuperArtsView {
    /// SUPER_* equipado.
    pub equipped: u8,
    /// SUPER_INVINCIBLE o SUPER_GHOST mientras el mundo esta en pausa; 0 fuera.
    pub intro: u8,
    /// SUPER_* cuyo clip de entrada se ve (sigue un poco tras la pausa); 0 si ninguno.
    pub clip: u8,
    /// Empezo en el aire: la sombra va al suelo (II) o no sale (III).
    pub airborne: u8,
    /// localScale del super.
    pub facing: i8,
    pub scale_y: i8,
    /// El jugador lleva el material dorado.
    pub gold: u8,
    /// GHOST_*.
    pub ghost: u8,
    /// 0, o el GravityReversalMultiplier del corazon.
    pub heart: i8,
    pub _pad: [u8; 3],
    pub clip_t: f32,
    pub x: f32,
    pub y: f32,
    /// Segundos desde que la II solto al jugador (0 si no esta activa).
    pub fx_t: f32,
    pub ghost_t: f32,
    pub ghost_x: f32,
    pub ghost_y: f32,
    /// Seno y coseno de localRotation.
    pub ghost_sin: f32,
    pub ghost_cos: f32,
    pub heart_x: f32,
    pub heart_y: f32,
    pub heart_t: f32,
}

/// El jugador va dorado en el cuadro `t` de invincibility_fx_cr.
fn golden(t: f32) -> bool {
    let k = (t * 60.0 + 0.5) as i32;
    k <= GOLD || (k <= GOLD + 10 * BLINK && (k - GOLD - 1) / BLINK % 2 == 1)
}

impl SuperArtsView {
    fn of(equipped: u8, a: &SuperArts) -> Self {
        let g: &Ghost = &a.ghost;
        let inv = a.inv.on && a.intro == 0;
        let ghost_clip = a.intro == SUPER_GHOST || g.anim == GHOST_START;
        let clip = if a.intro != 0 {
            a.intro
        } else if ghost_clip {
            SUPER_GHOST
        } else if inv && a.clip_t < INVINCIBLE_CLIP {
            SUPER_INVINCIBLE
        } else {
            0
        };
        let (sin, cos) = g.rotation();
        let fx_t = if inv { a.inv.wait() } else { 0.0 };
        SuperArtsView {
            equipped,
            intro: a.intro,
            clip,
            airborne: a.airborne as u8,
            facing: a.facing,
            scale_y: a.scale_y,
            gold: (inv && golden(fx_t)) as u8,
            ghost: g.anim,
            heart: if a.heart.active { a.heart.dir } else { 0 },
            _pad: [0; 3],
            clip_t: if g.anim == GHOST_START && a.intro == 0 { g.anim_t } else { a.clip_t },
            x: a.x,
            y: a.y,
            fx_t,
            ghost_t: g.anim_t,
            ghost_x: g.x,
            ghost_y: g.y,
            ghost_sin: sin,
            ghost_cos: cos,
            heart_x: a.heart.x,
            heart_y: a.heart.y,
            heart_t: a.heart.t,
        }
    }
}

/// Super Arts II y III. 1: hay algo que dibujar. `out` se rellena siempre.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_super_arts_view(state: *const GameState, out: *mut SuperArtsView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let w = ws_ref(unsafe { &*state });
    let v = SuperArtsView::of(w.super_art, &w.arts);
    let busy = v.clip != 0 || v.gold != 0 || v.fx_t > 0.0 || v.ghost != GHOST_OFF || v.heart != 0;
    unsafe { *out = v };
    busy as i32
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn gold_blinks_five_times_before_it_ends() {
        let on: Vec<bool> = (1..300).map(|k| golden(k as f32 / 60.0)).collect();
        let changes: Vec<usize> = (1..on.len()).filter(|&i| on[i] != on[i - 1]).map(|i| i + 1).collect();
        assert!(on[0] && !on[298]);
        // 198 cuadros dorado y cambios cada 8 hasta 4.55 s largos
        assert_eq!(changes, [199, 207, 215, 223, 231, 239, 247, 255, 263, 271, 279]);
    }
}
