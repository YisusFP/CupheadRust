//! Vista para C++ del tutorial de avion (ShmupTutView).
use super::*;
use crate::plane::view::PlaneView;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ShmupTutView {
    pub plane: PlaneView,
    /// Las dos esferas y el letrero, en el mundo.
    pub target_x: [f32; 2],
    pub target_y: [f32; 2],
    pub exit_x: f32,
    pub exit_y: f32,
    pub cam_x: f32,
    pub cam_y: f32,
    /// La esfera rosa encendida.
    pub pink: u8,
    /// Cuadro del plano (0 a 45: 37 de abrirse y 9 en bucle) y el que le sigue.
    pub paper: u8,
    pub paper_next: u8,
    /// El avion esta en la salida y se puede aceptar.
    pub in_exit: u8,
}

const _: () = assert!(core::mem::size_of::<ShmupTutView>() == core::mem::size_of::<PlaneView>() + 36);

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
    let v = ShmupTutView {
        plane: PlaneView::of(&g.rig, !g.rig.intro_played),
        target_x: [PARRY_POS[0].0, PARRY_POS[1].0],
        target_y: [PARRY_POS[0].1, PARRY_POS[1].1],
        exit_x: EXIT_SIGN.0,
        exit_y: EXIT_SIGN.1,
        cam_x: CAM_POS.0,
        cam_y: CAM_POS.1,
        pink: g.pink,
        paper: g.paper(0.0),
        paper_next: g.paper(1.0 / PAPER_FPS),
        in_exit: u8::from(g.in_exit && !g.exit_triggered),
    };
    unsafe { *out = v };
    1
}
