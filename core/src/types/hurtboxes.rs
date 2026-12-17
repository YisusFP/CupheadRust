// Extraido de types/mod.rs (sin cambios de logica).
use super::*;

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

// LevelPlayerColliderManager.State (mismos valores que el enum de C#).
pub const PCOL_DEFAULT: u8 = 0;
pub const PCOL_AIR: u8 = 1;
pub const PCOL_DUCKING: u8 = 2;
pub const PCOL_DASHING: u8 = 3;

// LevelPlayerColliderManager.UpdateColliders: Dashing > !Grounded > Ducking > Default.
// `Ducking` de LevelPlayerMotor exige Grounded, por eso va despues del aire.
pub fn player_collider_state(grounded: bool, ducking: bool, dashing: bool) -> u8 {
    if dashing {
        PCOL_DASHING
    } else if !grounded {
        PCOL_AIR
    } else if ducking {
        PCOL_DUCKING
    } else {
        PCOL_DEFAULT
    }
}

// Caja de un estado (centro y semiejes) sobre la `y` actual del transform. pairs[3] = ducking en C#.
pub fn player_collider_box(y: f32, pcol: u8) -> (f32, f32, f32) {
    match pcol {
        PCOL_DASHING | PCOL_DUCKING => (y + 25.0, 25.0, 17.5),
        PCOL_AIR => (y + 57.0, 25.0, 25.0),
        _ => (y + 62.0, 25.0, 52.5),
    }
}

// Caja con la que colisiona el jugador de tierra en este tick. LevelPlayerColliderManager
// (executionOrder -80) elige forma y offset con el estado del motor ANTES de LevelPlayerMotor (-20);
// la fisica corre despues de todos los FixedUpdate, con el transform ya movido. Asi: forma de
// `p_collider` (fijada al empezar update_player) y posicion actual `state.y`.
pub fn player_combat_box(state: &GameState) -> (f32, f32, f32) {
    let (sx, sy) = crate::levels::platforming_parent_scale(state);
    let (cy, hw, hh) = player_collider_box(0.0, state.p_collider);
    if sx == 1.0 && sy == 1.0 {
        return (state.y + cy, hw, hh);
    }
    // Hijo de una LevelPlatform escalada (mosquitos del arbol, 0.94): el BoxCollider2D del jugador hereda su escala.
    (state.y + cy * sy, hw * sx, hh * sy)
}

// Hurtbox exacta del Rábano (Veggies_Onion_Radish.prefab + anim_level_veggies_radish_intro.anim)
pub fn radish_hurtbox(r: &Radish) -> (f32, f32, f32, f32) {
    let dir = if r.facing < 0 { 1.0 } else { -1.0 }; // scale.x=+1 cuando entra por izquierda
    if r.anim_id == 0 {
        const KF: [(f32, f32, f32, f32, f32); 7] = [
            (0.0, 262.7, -83.1, 68.4, 47.1),
            (0.208, 149.8, 89.6, 84.0, 99.9),
            (0.417, 50.7, -51.4, 139.6, 63.5),
            (0.583, 29.9, 48.2, 95.2, 125.9),
            (1.583, 24.7, 36.6, 96.0, 134.4),
            (1.792, -0.4, -55.4, 126.3, 61.5),
            (1.917, -1.3, -26.4, 68.4, 117.2),
        ];
        let t = r.anim_time.clamp(0.0, 1.917);
        for w in KF.windows(2) {
            if t <= w[1].0 {
                let u = ((t - w[0].0) / (w[1].0 - w[0].0)).clamp(0.0, 1.0);
                let ox = (w[0].1 + (w[1].1 - w[0].1) * u) * dir;
                let oy = w[0].2 + (w[1].2 - w[0].2) * u;
                return (
                    r.x + ox,
                    r.y + oy,
                    (w[0].3 + (w[1].3 - w[0].3) * u) * 0.5,
                    (w[0].4 + (w[1].4 - w[0].4) * u) * 0.5,
                );
            }
        }
    }
    // anim_level_veggies_radish_move.anim: offset (-0.3, -24.8), size (106.1, 117.17)
    (r.x - 0.3 * dir, r.y - 24.8, 53.05, 58.585)
}

// Hurtbox dinamica del jefe segun anim_level_veggies_potato_in y anim_level_veggies_onion_in
pub fn boss_hurtbox(e: &Enemy) -> (f32, f32, f32, f32) {
    if e.phase == 0 && e.anim_id == 4 && e.anim_time >= 0.875 && e.anim_time < 1.2916666 {
        let u = ((e.anim_time - 0.875) / (1.2916666 - 0.875)).clamp(0.0, 1.0);
        let oy = -104.02 + (50.2 - (-104.02)) * u;
        let sx = 274.16296 + (305.77832 - 274.16296) * u;
        let sy = 386.24377 + (563.76245 - 386.24377) * u;
        return (245.0 + 155.6473, -90.0 + oy, sx * 0.5, sy * 0.5);
    }
    if e.phase == 1 && e.anim_id == 4 && e.anim_time >= 0.9166667 {
        let u = ((e.anim_time - 0.9166667) / (1.1666666 - 0.9166667)).clamp(0.0, 1.0);
        let r = 2.0 + (200.0 - 2.0) * u;
        return (e.x, e.y, r, r);
    }
    (e.x, e.y, e.half_w, e.half_h)
}
