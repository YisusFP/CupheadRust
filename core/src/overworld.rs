#[repr(C)]
pub struct OverworldState {
    pub x: f32,
    pub y: f32,
    pub facing: f32,
    pub walk_distance: f32,
    pub moving: u32,
}

fn walkable(x: f32, y: f32) -> bool {
    let x = (x - 640.0) / 480.0;
    let y = (y - 375.0) / 246.0;
    x * x + y * y <= 1.0
}

#[unsafe(no_mangle)]
extern "C" fn overworld_init(state: *mut OverworldState) {
    if let Some(state) = unsafe { state.as_mut() } {
        *state = OverworldState {
            x: 450.0,
            y: 435.0,
            facing: 1.0,
            walk_distance: 0.0,
            moving: 0,
        };
    }
}

#[unsafe(no_mangle)]
extern "C" fn overworld_step(state: *mut OverworldState, x_input: i8, y_input: i8, dt: f32) {
    let Some(state) = (unsafe { state.as_mut() }) else {
        return;
    };
    let x_input = x_input.clamp(-1, 1);
    let y_input = y_input.clamp(-1, 1);
    let scale = if x_input != 0 && y_input != 0 {
        core::f32::consts::FRAC_1_SQRT_2
    } else {
        1.0
    };
    let dx = f32::from(x_input) * scale * 245.0 * dt.clamp(0.0, 0.05);
    let dy = f32::from(y_input) * scale * 245.0 * dt.clamp(0.0, 0.05);
    let (old_x, old_y) = (state.x, state.y);
    if x_input != 0 {
        state.facing = f32::from(x_input);
    }
    if walkable(state.x + dx, state.y) {
        state.x += dx;
    }
    if walkable(state.x, state.y + dy) {
        state.y += dy;
    }
    let (dx, dy) = (state.x - old_x, state.y - old_y);
    state.moving = u32::from(dx != 0.0 || dy != 0.0);
    state.walk_distance = (state.walk_distance + crate::math::sqrtf(dx * dx + dy * dy)) % 4096.0;
}

#[unsafe(no_mangle)]
extern "C" fn overworld_at_level_entry(state: *const OverworldState) -> bool {
    let Some(state) = (unsafe { state.as_ref() }) else {
        return false;
    };
    let dx = state.x - 640.0;
    let dy = state.y - 338.0;
    dx * dx + dy * dy <= 68.0 * 68.0
}

const _: () = assert!(core::mem::size_of::<OverworldState>() == 20);
