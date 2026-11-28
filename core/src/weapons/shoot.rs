// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub(super) fn peashot_muzzle(state: &GameState, running: bool) -> (f32, f32) {
    let fx = state.facing as f32;
    let ax = state.aim_x as f32;
    if state.ducking {
        return (fx * 102.0, 24.0);
    }
    if running {
        return if state.aim_y > 0 { (ax * 73.0, 107.0) } else { (fx * 70.0, 46.0) };
    }
    let up_x = if state.grounded { fx * 27.0 } else { 0.0 };
    let dn_x = if state.grounded { fx * 28.0 } else { 0.0 };
    match (state.aim_y.signum(), state.aim_x == 0) {
        (1, true) => (up_x, 158.0),
        (1, false) => (ax * 71.0, 107.0),
        (-1, true) => (dn_x, -11.0),
        (-1, false) => (ax * 71.0, 20.0),
        _ => (fx * 78.0, 64.0),
    }
}

pub fn try_shoot(state: &mut GameState, input: &InputState) {
    if state.hp <= 0 || state.level_won || !input.shoot_held || state.fire_timer > 0.0 {
        return;
    }
    state.sfx_flags |= SFX_SHOOT;
    state.fire_timer = FIRE_RATE;

    let mut dx = state.aim_x as f32;
    let mut dy = state.aim_y as f32;
    if dx != 0.0 && dy != 0.0 {
        dx *= core::f32::consts::FRAC_1_SQRT_2;
        dy *= core::f32::consts::FRAC_1_SQRT_2;
    }

    let running = !state.locked && !state.ducking && state.grounded && input.move_x != 0;
    let (mx, my) = peashot_muzzle(state, running);

    // WeaponPeashot.cs: yPositions = [0, 20, 40, 20] siempre en +Y
    const WAVE_Y: [f32; 4] = [0.0, 20.0, 40.0, 20.0];
    let step = (state.shot_wave_idx % 4) as usize;
    state.shot_wave_idx = state.shot_wave_idx.wrapping_add(1);
    let wy = WAVE_Y[step];

    for b in &mut state.bullets {
        if !b.active {
            b.active = true;
            b.x = state.x + mx;
            b.y = state.y + my + wy;
            b.vx = dx * BULLET_SPEED;
            b.vy = dy * BULLET_SPEED;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_MUZZLE, 0, state.x + mx, state.y + my, 0.0, 0.0, 0.0, 0.0, 1);
            break;
        }
    }
}
