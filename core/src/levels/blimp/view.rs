//! Vista plana (repr(C)) del nivel para el render de plataform_pc.
use super::consts::*;
use super::game::*;
use crate::math::atan2f;
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BlimpObj {
    pub x: f32,
    pub y: f32,
    pub rot: f32,
    pub age: f32,
    pub kind: u8,
    pub variant: u8,
    pub flag: u8,
    pub anim: u8,
}

impl BlimpObj {
    pub const EMPTY: BlimpObj = BlimpObj { x: 0.0, y: 0.0, rot: 0.0, age: 0.0, kind: 0, variant: 0, flag: 0, anim: 0 };
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BlimpView {
    pub sfx: u32,
    pub loops: u32,
    // BlimpLady
    pub lady_x: f32,
    pub lady_y: f32,
    pub lady_anim_t: f32,
    pub l1_t: f32,
    pub l2_t: f32,
    pub l3_t: f32,
    pub cst_t: f32,
    pub cst_alpha: f32,
    pub dim: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub lady_anim: u8,
    pub l1: u8,
    pub l2: u8,
    pub l3: u8,
    pub cst: u8,
    pub constellation: u8,
    pub lady_state: u8,
    pub lady_flags: u8, // 1 moving, 2 fading, 4 small_clouds, 8 dash_explosions, 16 HitFlash jefa, 32 HitFlash luna,
    // 64 GeminiTop delante del cuerpo (si no, detras), 128 GeminiSphere en orden 2 (si no, 0: detras de todo)
    // Luna
    pub moon_x: f32,
    pub moon_y: f32,
    pub moon_t: f32,
    pub moon_l1_t: f32,
    pub moon_anim: u8,
    pub moon_l1: u8,
    pub moon_state: u8,
    pub moon_started: u8,
    // Geminis
    pub gemini_x: f32,
    pub gemini_y: f32,
    pub gemini_rot: f32,
    pub gemini_t: f32,
    pub gemini_anim: u8,
    pub gemini_on: u8,
    // Tornado
    pub tornado_x: f32,
    pub tornado_y: f32,
    pub tornado_t: f32,
    pub night_t: f32,
    pub tornado_on: u8,
    pub tornado_moving: u8,
    // Avion
    pub plane_x: f32,
    pub plane_y: f32,
    pub plane_t: f32,
    pub plane_dead_t: f32,
    pub plane_anim: u8,
    pub plane_flags: u8, // 1 shrunk, 2 invulnerable, 4 dead, 8 shooting
    pub enemies: [BlimpObj; MAX_ENEMIES],
    pub shots: [BlimpObj; MAX_SHOTS],
    pub stars: [BlimpObj; MAX_STARS],
    pub arrows: [BlimpObj; MAX_ARROWS],
    pub ufos: [BlimpObj; MAX_UFO],
    pub clouds: [BlimpObj; MAX_CLOUDS],
    // Super Bomb y proyectiles EX del avion
    pub plane_scale: f32,
    pub super_x: f32,
    pub super_y: f32,
    pub super_t: f32,
    pub super_r: f32,
    pub super_phase: u8, // 0=Off, 1=Intro, 2=Countdown, 3=Explode
    pub plane_hidden: u8,
    pub ex_count: u8,
    /// Retrato y frase de la tarjeta de derrota (FlyingBlimpLevel.BossPortrait/BossQuote por estado):
    /// 0 Main/Generic, 1 Sagittarius/Taurus/Gemini/SagOrGem, 2 Moon.
    pub portrait: u8,
    pub ex_shots: [BlimpObj; crate::plane::projectiles::MAX_EX],
    /// Bit i: el peashot `GameState.bullets[i]` es la version encogida (Plane_Weapon_Peashot_Shrunk).
    pub pea_shrunk: u32,
    /// Bits bajo/alto del Variant (0 A, 1 B, 2 C) de cada peashot `GameState.bullets[i]`.
    pub pea_var_lo: u32,
    pub pea_var_hi: u32,
    /// Escala del hijo Boom de Plane_Super_Bomb (boomScale_cr: x1.15 cada 1/24 s desde StartBoomScale).
    pub super_boom: f32,
    /// Sonidos del jugador (bits `plane::sfx::PSFX_*` = filas de BLIMP_PLAYER_SFX).
    pub psfx: u32,
    /// Bucles del avion: 1 = player_plane_weapon_fire_loop_cuphead (al apagarse suena el _end).
    pub ploops: u32,
    pub cam_y: f32,
}

/// Rellena la vista del nivel. Devuelve 0 si el GameState no es de este nivel.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn blimp_view(state: *const GameState, out: *mut BlimpView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_BLIMP {
        return 0;
    }
    let g = game_ref(st);
    let mut v: BlimpView = unsafe { core::mem::zeroed() };
    v.sfx = g.sfx;
    v.loops = g.loops;
    v.lady_x = g.lady.x;
    v.lady_y = g.lady.y;
    v.lady_anim = g.lady.anim.state;
    v.lady_anim_t = g.lady.anim.clip_time(&super::anim_lady_gen::TABLE);
    let (shown, t, left) = g.lady.fade[0];
    if left > 0.0 {
        (v.lady_anim, v.lady_anim_t) = (shown, t);
    }
    v.cam_y = g.cam_y;
    v.l1 = g.lady.l1.state;
    v.l1_t = g.lady.l1.clip_time(&super::anim_lady_gen::TABLE_L1);
    v.l2 = g.lady.l2.state;
    v.l2_t = g.lady.l2.clip_time(&super::anim_lady_gen::TABLE_L2);
    v.l3 = g.lady.l3.state;
    v.l3_t = g.lady.l3.clip_time(&super::anim_lady_gen::TABLE_L3);
    v.cst = g.lady.cst.state;
    v.cst_t = g.lady.cst.clip_time(&super::anim_const_gen::TABLE);
    v.cst_alpha = g.lady.const_alpha;
    v.dim = g.lady.dim;
    v.hp = g.hp;
    v.max_hp = g.max_hp();
    v.constellation = g.lady.constellation;
    v.lady_state = g.lady.state;
    v.lady_flags = (g.lady.moving as u8)
        | ((g.lady.fading as u8) << 1)
        | ((g.lady.small_clouds as u8) << 2)
        | ((g.lady.dash_explosions as u8) << 3)
        | ((g.lady_flash.on() as u8) << 4)
        | ((g.moon_flash.on() as u8) << 5)
        | ((g.lady.clone_top as u8) << 6)
        | (((g.lady.sphere_order == 2) as u8) << 7);
    v.moon_x = g.moon.x;
    v.moon_y = g.moon.y;
    v.moon_anim = g.moon.anim.state;
    v.moon_t = g.moon.anim.clip_time(&super::anim_moon_gen::TABLE);
    v.moon_l1 = g.moon.l1.state;
    v.moon_l1_t = g.moon.l1.clip_time(&super::anim_moon_gen::TABLE_L1);
    v.moon_state = g.moon.state;
    v.moon_started = g.moon_started as u8;
    if let Some(gem) = &g.gemini {
        v.gemini_on = 1;
        v.gemini_x = gem.x;
        v.gemini_y = gem.y;
        v.gemini_rot = gem.rot;
        v.gemini_t = gem.t;
        v.gemini_anim = gem.anim.state;
    }
    v.tornado_on = g.tornado.active as u8;
    v.tornado_moving = g.tornado.moving as u8;
    v.tornado_x = g.tornado.x;
    v.tornado_y = g.tornado.y;
    v.tornado_t = g.tornado.t;
    v.night_t = g.night_t;
    v.plane_x = g.plane.motor.x;
    v.plane_y = g.plane.motor.y;
    v.plane_anim = g.plane.anim.state;
    v.plane_t = g.plane.anim.clip_time(&crate::plane::anim_plane_gen::TABLE);
    v.plane_dead_t = g.plane.dead_anim;
    v.plane_flags = (g.plane.shrunk() as u8)
        | ((g.plane.invulnerable() as u8) << 1)
        | ((g.plane.dead() as u8) << 2)
        | ((st.is_shooting as u8) << 3);
    for (d, s) in v.enemies.iter_mut().zip(g.enemies.iter()) {
        *d = BlimpObj {
            x: s.x,
            y: s.y,
            rot: 0.0,
            age: s.anim_t,
            kind: s.variant,
            variant: s.state,
            flag: s.active as u8,
            anim: s.anim,
        };
        // flag: 1 activo (tambien mientras explota: variant == 4 y anim 3 = Enemy_Explode), 2 parry, 4 volteado.
        d.flag |= (s.parry as u8) << 1;
        d.flag |= (s.flip as u8) << 2;
        d.flag |= ((s.flash > 0.0832) as u8) << 3; // HitFlash
    }
    for (d, s) in v.shots.iter_mut().zip(g.shots.iter()) {
        *d = BlimpObj {
            x: s.x,
            y: s.y,
            rot: atan2f(s.vy, s.vx) * 180.0 / core::f32::consts::PI,
            age: s.t,
            kind: s.kind,
            variant: s.variant,
            flag: (s.parry as u8) | ((s.active as u8) << 1),
            anim: 0,
        };
    }
    for (d, s) in v.stars.iter_mut().zip(g.stars.iter()) {
        *d = BlimpObj {
            x: s.x,
            y: s.y,
            rot: s.angle,
            age: s.t,
            kind: s.kind,
            variant: 0,
            flag: (s.active as u8) | ((s.flip as u8) << 1),
            anim: 0,
        };
    }
    for (d, a) in v.arrows.iter_mut().zip(g.arrows.iter()) {
        *d = BlimpObj {
            x: a.x,
            y: a.y,
            rot: atan2f(a.dy, a.dx) * 180.0 / core::f32::consts::PI,
            age: a.t,
            kind: a.homing as u8,
            variant: 0,
            flag: a.active as u8 | (a.flash.on() as u8) << 1, // 2: HitFlash
            anim: 0,
        };
    }
    for (d, u) in v.ufos.iter_mut().zip(g.ufos.iter()) {
        // flag: 1 activo, 2 collider del rayo encendido, 4 clip beam_end (UFO_BEAM_END_LEN; el collider solo
        // sus primeros UFO_BEAM_END_TIME s). age = tiempo que le queda al aviso + rayo (0 en beam_end) y
        // anim = cuadros de 60 Hz desde End.
        let end = u.beam_ended() && u.beam_clock < UFO_BEAM_END_LEN;
        *d = BlimpObj {
            x: u.x,
            y: u.y,
            rot: u.t, // los OVNIs no giran: `rot` lleva su tiempo de vida para animar el cuerpo
            age: u.beam_t,
            kind: u.kind,
            variant: u.state,
            flag: (u.active as u8) | ((super::hits::ufo_beam_box(u).is_some() as u8) << 1) | ((end as u8) << 2),
            anim: if end { (u.beam_clock * 60.0 + 0.5) as u8 } else { 0 },
        };
    }
    for (d, c) in v.clouds.iter_mut().zip(g.clouds.iter()) {
        *d = BlimpObj { x: c.x, y: c.y, rot: 0.0, age: c.t, kind: c.kind, variant: 0, flag: 0, anim: 0 };
    }
    v.plane_scale = g.plane.sup.player_scale;
    v.super_x = g.plane.sup.x;
    v.super_y = g.plane.sup.y;
    v.super_t = g.plane.sup.clip_t;
    v.super_r = g.plane.sup.collider().map_or(0.0, |c| c.2);
    v.super_boom = g.plane.sup.boom_scale;
    v.psfx = g.psfx;
    v.ploops = g.plane.weapons.fire_loop as u32;
    v.super_phase = match g.plane.sup.phase {
        crate::plane::super_bomb::SuperPhase::Off => 0,
        crate::plane::super_bomb::SuperPhase::Intro => 1,
        crate::plane::super_bomb::SuperPhase::Countdown => 2,
        crate::plane::super_bomb::SuperPhase::Explode => 3,
    };
    v.plane_hidden = ((g.plane.paused && v.super_phase == 3) || super::plane_intro::hidden(st)) as u8;
    v.portrait = {
        use super::props::States;
        match g.cur_state().name {
            States::Main | States::Generic => 0,
            States::Sagittarius | States::Taurus | States::Gemini | States::SagOrGem => 1,
            States::Moon => 2,
        }
    };
    let mut ex_n = 0u8;
    for (d, ex) in v.ex_shots.iter_mut().zip(g.arsenal.ex.iter()) {
        *d = BlimpObj { x: ex.x, y: ex.y, rot: 0.0, age: ex.life, kind: 0, variant: 0, flag: ex.active as u8, anim: 0 };
        if ex.active {
            ex_n += 1;
        }
    }
    v.ex_count = ex_n;
    for (i, m) in g.arsenal.pea.iter().enumerate().take(32) {
        if m.shrunk && st.bullets[i].active {
            v.pea_shrunk |= 1 << i;
        }
        let var = g.arsenal.pea[i].variant;
        if var & 1 != 0 {
            v.pea_var_lo |= 1 << i;
        }
        if var & 2 != 0 {
            v.pea_var_hi |= 1 << i;
        }
    }
    unsafe { *out = v };
    1
}

/// Proyectiles secundarios del avion (mini-bombas, explosiones e iman EX) en Hilda Berg.
/// Mismo formato `PlaneShot` y posiciones fijas `[bombs | booms | bex]` que `PlaneView::fill_shots`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn blimp_plane_shots(
    state: *const GameState,
    out: *mut crate::plane::view::PlaneShot,
    max_out: i32,
) -> i32 {
    use crate::plane::view::{PlaneShot, SHOT_BOMB, SHOT_BOMB_EX, SHOT_BOOM};
    if state.is_null() || out.is_null() || max_out <= 0 {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_BLIMP {
        return 0;
    }
    let a = &super::game::game_ref(st).arsenal;
    let shot = |on: bool, kind: u8, x: f32, y: f32, t: f32, rot: f32| {
        if on { PlaneShot { x, y, t, rot, kind, _pad: [0; 3] } } else { PlaneShot::default() }
    };
    let cap = max_out as usize;
    let mut n = 0usize;
    for s in a
        .bombs
        .iter()
        .map(|b| shot(b.active, SHOT_BOMB, b.x, b.y, b.life, 0.0))
        .chain(a.booms.iter().map(|b| shot(b.active, SHOT_BOOM, b.x, b.y, b.t, 0.0)))
        .chain(a.bex.iter().map(|b| shot(b.active, SHOT_BOMB_EX, b.x, b.y, b.t, b.rotation)))
    {
        if n >= cap {
            break;
        }
        unsafe { *out.add(n) = s };
        n += 1;
    }
    n as i32
}
