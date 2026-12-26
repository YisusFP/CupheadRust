// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub(crate) fn muzzle_for(fx: i8, ax: i8, ay: i8, ducking: bool, grounded: bool, running: bool) -> (f32, f32) {
    let fxf = fx as f32;
    let axf = ax as f32;
    if ducking {
        return (fxf * 102.0, 24.0);
    }
    if running {
        return if ay > 0 { (axf * 73.0, 107.0) } else { (fxf * 70.0, 46.0) };
    }
    let up_x = if grounded { fxf * 27.0 } else { 0.0 };
    let dn_x = if grounded { fxf * 28.0 } else { 0.0 };
    match (ay.signum(), ax == 0) {
        (1, true) => (up_x, 158.0),
        (1, false) => (axf * 71.0, 107.0),
        (-1, true) => (dn_x, -11.0),
        (-1, false) => (axf * 71.0, 20.0),
        _ => (fxf * 78.0, 64.0),
    }
}

pub fn try_shoot(state: &mut GameState, input: &InputState, dt: f32) {
    super::loadout::ws(state).cur_running = input.move_x != 0;
    let firing = state.hp > 0 && !state.level_won && input.shoot_held;
    if super::loadout::active_weapon(state) != WEAPON_PEASHOT {
        super::loadout::step_fire(state, input, firing, dt);
        return;
    }
    let latched = core::mem::replace(&mut super::loadout::ws(state).firing_latched, firing);
    // motor.Dashing ya va en fire_ready (inicio del cuadro); un dash que empieza en este cuadro no corta el tiro.
    let _ = dt;
    let w = super::loadout::ws(state);
    w.shot_seen = true;
    if !(w.fire_ready && latched) {
        return;
    }
    w.fire.t = 0.0;
    w.fire_ready = false;
    state.sfx_flags |= SFX_SHOOT;
    state.fire_timer = FIRE_RATE;

    let w = super::loadout::ws_ref(state);
    let spark = super::fx::spark_flags(w) | super::fx::NEW;
    let facing = w.prev_facing;
    let (px, py) = w.frame_start;
    let (mx, my) =
        muzzle_for(w.prev_facing, w.prev_aim_x, w.prev_aim_y, w.prev_ducking, w.prev_grounded, w.prev_running);
    let (mut dx, mut dy) = if w.prev_ducking {
        (w.prev_facing as f32, 0.0)
    } else {
        // Steam 180758 f42: al cambiar de diagonal el angulo se calcula antes del giro.
        let dx = if w.prev_aim_x == 0 && w.prev_aim_y != 0 {
            0.0
        } else {
            w.aim_facing as f32
        };
        (dx, w.prev_aim_y as f32)
    };
    if dx != 0.0 && dy != 0.0 {
        dx *= core::f32::consts::FRAC_1_SQRT_2;
        dy *= core::f32::consts::FRAC_1_SQRT_2;
    }

    // WeaponPeashot.cs: yPositions = [0, 20, 40, 20] siempre en +Y
    const WAVE_Y: [f32; 4] = [0.0, 20.0, 40.0, 20.0];
    let step = (state.shot_wave_idx % 4) as usize;
    state.shot_wave_idx = state.shot_wave_idx.wrapping_add(1);
    let wy = WAVE_Y[step];

    for b in &mut state.bullets {
        if !b.active {
            b.active = true;
            b.x = px + mx;
            b.y = py + my + wy;
            b.vx = dx * BULLET_SPEED;
            b.vy = dy * BULLET_SPEED;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_MUZZLE, spark, px + mx, py + my, 0.0, 0.0, 0.0, 0.0, facing);
            break;
        }
    }
}
