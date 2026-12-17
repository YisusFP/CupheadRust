//! Vista para C++ del tutorial de avion (ShmupTutView).
use super::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ShmupTutShotView {
    pub x: f32,
    pub y: f32,
    pub kind: u8, // 0 ex, 1 bomb, 2 boom, 3 bomb_ex
    pub active: u8,
    pub _pad: [u8; 2],
    pub t: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ShmupTutView {
    pub plane_x: f32,
    pub plane_y: f32,
    pub plane_rot: f32,
    pub plane_anim_t: f32,
    pub plane_anim_state: u8,
    pub shrunk: u8,
    pub weapon: u8,
    pub bomb_unlocked: u8,
    pub in_exit: u8,
    pub exit_triggered: u8,
    pub target_active: [u8; 2],
    pub target_x: [f32; 2],
    pub target_y: [f32; 2],
    pub exit_x: f32,
    pub exit_y: f32,
    pub cam_x: f32,
    pub cam_y: f32,
    pub shot_count: u8,
    pub _pad: [u8; 3],
    pub shots: [ShmupTutShotView; 24],
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shmup_tutorial_view(state: *const GameState, out: *mut ShmupTutView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_SHMUP_TUTORIAL {
        return 0;
    }
    let g = game_ref(s);
    let mut shots = [ShmupTutShotView { x: 0.0, y: 0.0, kind: 0, active: 0, _pad: [0; 2], t: 0.0 }; 24];
    let mut n = 0usize;
    let mut push = |x: f32, y: f32, kind: u8, t: f32| {
        if n < 24 {
            shots[n] = ShmupTutShotView { x, y, kind, active: 1, _pad: [0; 2], t };
            n += 1;
        }
    };
    for e in &g.arsenal.ex {
        if e.active {
            push(e.x, e.y, 0, e.life);
        }
    }
    for b in &g.arsenal.bombs {
        if b.active {
            push(b.x, b.y, 1, 0.0);
        }
    }
    for bm in &g.arsenal.booms {
        if bm.active {
            push(bm.x, bm.y, 2, bm.t);
        }
    }
    for bx in &g.arsenal.bex {
        if bx.active {
            push(bx.x, bx.y, 3, bx.t);
        }
    }
    let v = ShmupTutView {
        plane_x: g.plane.motor.x,
        plane_y: g.plane.motor.y,
        plane_rot: g.plane.rotation,
        plane_anim_t: g.plane.anim.t,
        plane_anim_state: g.plane.anim.state,
        shrunk: u8::from(g.plane.status.shrunk()),
        weapon: g.plane.weapons.current,
        bomb_unlocked: u8::from(g.plane.bomb_unlocked),
        in_exit: u8::from(g.in_exit),
        exit_triggered: u8::from(g.exit_triggered),
        target_active: [u8::from(g.targets[0].active), u8::from(g.targets[1].active)],
        target_x: [g.targets[0].x, g.targets[1].x],
        target_y: [g.targets[0].y, g.targets[1].y],
        exit_x: EXIT_POS.0,
        exit_y: EXIT_POS.1,
        cam_x: CAM_POS.0,
        cam_y: CAM_POS.1,
        shot_count: n as u8,
        _pad: [0; 3],
        shots,
    };
    unsafe { *out = v };
    1
}
