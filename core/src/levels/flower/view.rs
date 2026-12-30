//! Vista plana (repr(C)) del estado de la flor para el render de plataform_pc.
use super::game::*;
use super::state::*;
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct FlowerObj {
    pub alive: u8,
    pub kind: u8,
    pub flag: u8,
    pub flag2: u8,
    pub x: f32,
    pub y: f32,
    pub age: f32,
    pub extra: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct FlowerView {
    pub sfx: u32,
    pub man_state: u8,
    pub vine_state: u8,
    pub twinkle_state: u8,
    pub phase2: u8,
    pub dead: u8,
    pub mini_state: u8,
    pub mini_friendly: u8,
    pub mini_alive: u8,
    pub man_t: f32,
    pub vine_t: f32,
    pub twinkle_t: f32,
    pub mini_t: f32,
    pub mini_x: f32,
    pub mini_y: f32,
    pub plat_y: [f32; 3],
    pub seeds: [FlowerObj; MAX_SEEDS],
    pub booms: [FlowerObj; MAX_BOOM],
    pub buls: [FlowerObj; MAX_BUL],
    pub clouds: [FlowerObj; MAX_CLOUD],
    pub pollen: [FlowerObj; MAX_POLLEN],
    pub mbuls: [FlowerObj; MAX_MBUL],
    pub venus: [FlowerObj; MAX_VENUS],
    pub chomps: [FlowerObj; MAX_CHOMP],
    pub hands: [FlowerObj; MAX_HANDS],
    pub sprouts: [FlowerObj; MAX_SPROUT],
    /// Flower_Puff: flag = espejo Y, extra = giro (rad, LookAt2D al jugador)
    pub puffs: [FlowerObj; MAX_PUFF],
    /// giro z de la mini flor en grados (move_cr)
    pub mini_rot: f32,
}

fn o(alive: bool, kind: u8, flag: u8, flag2: u8, x: f32, y: f32, age: f32, extra: f32) -> FlowerObj {
    FlowerObj { alive: alive as u8, kind, flag, flag2, x, y, age, extra }
}

fn fill<T: Copy, const N: usize>(dst: &mut [FlowerObj; N], src: &[T; N], f: impl Fn(&T) -> FlowerObj) {
    for (d, s) in dst.iter_mut().zip(src.iter()) {
        *d = f(s);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn flower_view(state: *const GameState, out: *mut FlowerView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_FLOWER {
        return 0;
    }
    let g = game_ref(st);
    let s = &g.sim;
    let mut v: FlowerView = unsafe { core::mem::zeroed() };
    v.sfx = g.sfx;
    v.man_state = s.man.state;
    v.vine_state = s.vine.state;
    v.twinkle_state = s.twinkle.state;
    v.phase2 = s.phase2 as u8;
    v.dead = s.dead as u8;
    v.man_t = s.man.t;
    v.vine_t = s.vine.t;
    v.twinkle_t = s.twinkle.t;
    v.mini_alive = s.mini.alive as u8;
    v.mini_friendly = s.mini.friendly as u8 | (s.mini.flash.on() as u8) << 1; // 2: HitFlash
    v.mini_state = s.mini.anim.state;
    v.mini_t = s.mini.anim.t;
    if let Some((t, body)) = s.mini.dead_for() {
        // 2: explotando, con el cuerpo aun a la vista; 3: ya solo la explosion
        v.mini_alive *= if body { 2 } else { 3 };
        v.mini_t = t;
    }
    v.mini_x = s.mini.x;
    v.mini_y = s.mini.y;
    for i in 0..3 {
        v.plat_y[i] = s.plats[i].y;
    }
    fill(&mut v.seeds, &s.seeds, |q| o(q.alive, q.kind, q.landed as u8, q.look, q.x, q.y, q.age, q.land_t));
    fill(&mut v.booms, &s.booms, |q| o(q.alive, q.stage, 0, 0, q.x, q.y, q.t, q.vx));
    // flag2 = 1: Flower_Bullet_Poof en el suelo (age = tiempo desde el choque)
    fill(&mut v.buls, &s.buls, |q| {
        let dead = q.dead_t > 0.0;
        let age = if dead {
            q.dead_t
        } else if q.launched {
            q.t
        } else {
            q.spin_t
        };
        o(q.alive, 0, q.launched as u8, dead as u8, q.x, q.y, age, crate::math::atan2f(q.dy, q.dx))
    });
    fill(&mut v.clouds, &s.clouds, |q| o(q.alive, q.exploding as u8, 0, 0, q.x, q.y, q.t, 0.0));
    fill(&mut v.pollen, &s.pollen, |q| o(q.alive, q.pink as u8, q.moving as u8, 0, q.x, q.y, q.age, 0.0));
    fill(&mut v.mbuls, &s.mbuls, |q| {
        o(q.alive, q.friendly as u8, 0, 0, q.x, q.y, q.age, crate::math::atan2f(q.dy, q.dx))
    });
    fill(&mut v.venus, &s.venus, |q| {
        o(
            q.alive,
            (q.dying > 0.0) as u8,
            q.variant,
            q.flash.on() as u8,
            q.x,
            q.y,
            if q.dying > 0.0 { super::plants::VENUS_DEATH - q.dying } else { q.t },
            q.ang,
        )
    });
    fill(&mut v.chomps, &s.chomps, |q| {
        o(
            q.alive,
            (q.dying > 0.0) as u8,
            q.variant,
            q.flash.on() as u8,
            q.x,
            q.y,
            if q.dying > 0.0 { super::plants::CHOMP_DEATH - q.dying } else { q.t },
            0.0,
        )
    });
    fill(&mut v.hands, &s.hands, |q| o(q.alive, q.stage, 0, 0, q.x, super::consts::VINE_Y, q.t, 0.0));
    fill(&mut v.sprouts, &s.sprouts, |q| o(q.alive, q.kind, 0, 0, q.x, super::consts::GROUND_Y, q.t, 0.0));
    fill(&mut v.puffs, &s.puffs, |q| o(q.alive, 0, q.flip_y as u8, 0, q.x, q.y, q.t, q.ang));
    v.mini_rot = s.mini.rot;
    unsafe { *out = v };
    1
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn flower_pollen_fx(state: *const GameState) -> *const PollenFx {
    if state.is_null() { return core::ptr::null(); }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_FLOWER { return core::ptr::null(); }
    &game_ref(st).sim.fx_pollen
}
