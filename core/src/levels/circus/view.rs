//! Vista plana (repr(C)) de Funfair Fever para el render: camara, plataformas (pingpong_cr y, la ultima, la trampolin),
//! tablas del pozo, monedas, salida y enemigos. El core no sabe de sprites: el render traduce (tipo, estado) a su clip.
use super::enemies::data::*;
use super::enemies::{self, shots};
use super::game::{ForestGame, game_ref};
use super::geom::GROUND;
use super::motor::{self, COL_CAM_LEFT};
use super::movers::N_MOVERS;
use super::scene_gen::COINS;
use crate::levels::forest::enemies::view::ForestEnemySprite;
use crate::types::*;

pub const CIRCUS_MOVERS: usize = N_MOVERS;
pub const CIRCUS_DUNKS: usize = DUNKS.len();

#[repr(C)]
#[derive(Clone, Copy)]
pub struct CircusView {
    /// Posicion de CupheadLevelCamera (modo Path, solo sigue en x).
    pub cam_x: f32,
    pub cam_y: f32,
    /// Origen de cada plataforma movil en el orden de MOVERS; la ultima es la trampolin.
    pub mover_x: [f32; CIRCUS_MOVERS],
    pub mover_y: [f32; CIRCUS_MOVERS],
    /// Tablas del pozo (por x): tiempo en el estado y desde el golpe al blanco.
    pub dunk_t: [f32; CIRCUS_DUNKS],
    pub dunk_spin: [f32; CIRCUS_DUNKS],
    /// 0 arriba, 1 blanco golpeado, 2 caida, 3 subiendo.
    pub dunk_state: [u8; CIRCUS_DUNKS],
    /// Trampolin: tiempo del clip de rebote (< 0 = Idle).
    pub tramp_bounce: f32,
    /// directionManager.down.pos.y (LevelPlayerShadow).
    pub down_y: f32,
    /// Tiempo de juego sin pausas desde que cargo la escena (Animator que corren solos, monedas).
    pub clock: f32,
    pub tramp_sleep: u8,
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub coin_count: u8,
    pub _pad: [u8; 3],
}

const _: () = assert!(N_MOVERS == 14);
const _: () = assert!(core::mem::size_of::<CircusView>() == 248);

/// Tipos (ForestEnemySprite.kind).
pub const CK_BELL: u8 = 0;
pub const CK_RUNNER: u8 = 1;
pub const CK_BALL: u8 = 2;
pub const CK_BALLOON: u8 = 3;
pub const CK_MAGICIAN: u8 = 4;
pub const CK_CANNON: u8 = 5;
pub const CK_POLE_BOT: u8 = 6;
pub const CK_PRETZEL: u8 = 7;
pub const CK_ARCADE: u8 = 8;
pub const CK_ARCADE_INTRO: u8 = 9;
pub const CK_HOTDOG: u8 = 10;
/// Proyectiles: `anim` = Shot::var (color, condimento y lado); bit 7 = rosa.
pub const CK_BALLOON_SHOT: u8 = 11;
pub const CK_CANNON_SHOT: u8 = 12;
pub const CK_MAGIC_SHOT: u8 = 13;
/// `anim` 1 = clip de muerte.
pub const CK_ARCADE_SHOT: u8 = 14;
pub const CK_HOTDOG_SHOT: u8 = 15;

/// Bit de `anim` del globo que revienta.
pub const BALLOON_DYING: u8 = 16;
pub const SHOT_PINK: u8 = 128;

pub const CIRCUS_EN_MAX: usize = 100;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct CircusEnemyView {
    pub count: u32,
    /// Sonidos del cuadro (enemies::SFX_*).
    pub sfx: u32,
    pub items: [ForestEnemySprite; CIRCUS_EN_MAX],
}

impl CircusEnemyView {
    fn push(&mut self, kind: u8, slot: usize, anim: u8, t: f32, pos: (f32, f32)) -> Option<&mut ForestEnemySprite> {
        let it = self.items.get_mut(self.count as usize)?;
        *it = ForestEnemySprite {
            x: pos.0,
            y: pos.1,
            cx: pos.0,
            cy: pos.1,
            t,
            sx: 1.0,
            sy: 1.0,
            rot: 0.0,
            hp: -1.0,
            kind,
            anim,
            id: (kind as u16) << 8 | slot as u16,
        };
        self.count += 1;
        Some(it)
    }
    /// Enemigo con vida y centro del collider.
    #[allow(clippy::too_many_arguments)]
    fn enemy(&mut self, kind: u8, slot: usize, anim: u8, t: f32, pos: (f32, f32), c: (f32, f32), hp: f32) {
        if let Some(it) = self.push(kind, slot, anim, t, pos) {
            (it.cx, it.cy, it.hp) = (c.0, c.1, hp.max(0.0));
        }
    }
}

fn fill(g: &ForestGame, out: &mut CircusView) {
    out.cam_x = g.cam.x;
    out.cam_y = g.cam.y;
    for (i, m) in g.movers.iter().enumerate() {
        out.mover_x[i] = m.x;
        out.mover_y[i] = m.y;
    }
    for (i, d) in g.en.dunks.iter().enumerate() {
        out.dunk_t[i] = d.t.max(0.0);
        out.dunk_spin[i] = d.spin;
        out.dunk_state[i] = d.st;
    }
    out.mover_x[CIRCUS_MOVERS - 1] = g.en.tramp.x;
    out.tramp_bounce = g.en.tramp.bounce_t;
    out.tramp_sleep = g.en.tramp.sleep as u8;
    out.down_y = g.rays.down.pos;
    out.clock = g.en.clock;
    out.coins = g.coins;
    out.coin_events = g.coin_events;
    out.exit_state = g.exit_state;
    out.coin_count = COINS.len() as u8;
    out._pad = [0; 3];
}

fn enemies(g: &ForestGame, o: &mut CircusEnemyView) {
    let en = &g.en;
    for (i, b) in en.bells.iter().enumerate().filter(|(_, b)| !b.gone) {
        let ring = (0.0..enemies::RING_LEN).contains(&b.off_t);
        o.push(CK_BELL, i, ring as u8, if ring { b.off_t } else { en.clock }, (b.m.x, b.m.y));
    }
    for (i, r) in en.runners.iter().enumerate() {
        if r.hp > 0.0 {
            let c = (r.m.x + RUNNER_BOX.0, r.m.y + RUNNER_BOX.1);
            o.enemy(CK_RUNNER, i, 0, en.clock, (r.m.x, r.m.y), c, r.hp);
        }
        if let Some((x, y, _)) = r.ball() {
            o.push(CK_BALL, i, 0, en.clock, (x - BALL.0, y - BALL.1));
        }
    }
    for (i, b) in en.balloons.iter().enumerate().filter(|(_, b)| b.active) {
        let c = b.circle();
        let dying = b.death_t >= 0.0;
        let anim = b.color | if dying { BALLOON_DYING } else { 0 };
        o.enemy(
            CK_BALLOON,
            i,
            anim,
            if dying { b.death_t } else { b.age() },
            (b.x, b.y),
            (c.0, c.1),
            if dying { 0.0 } else { 1.0 },
        );
    }
    for (i, m) in en.magicians.iter().enumerate() {
        if m.on || m.anim == enemies::MAGICIAN_DEAD {
            o.enemy(CK_MAGICIAN, i, m.anim, m.t, (m.x, m.y), m.center(), m.hp);
        }
    }
    let c = &en.cannon;
    o.enemy(CK_CANNON, 0, c.anim, c.t, c.pos(), c.pos(), c.hp);
    for (h, bots) in en.bots.iter().enumerate() {
        for (i, b) in bots.iter().enumerate().filter(|(_, b)| b.visible()) {
            if let Some(it) = o.push(CK_POLE_BOT, h * 16 + i, b.anim, b.t, (b.x, b.y)) {
                (it.hp, it.rot) = (b.hp.max(0.0), b.rotation());
            }
        }
    }
    for (i, p) in en.pretzels.iter().enumerate().filter(|(_, p)| p.hp > 0.0) {
        let c = enemies::pretzel_box(i, &g.movers, en.pretzel_t);
        o.enemy(CK_PRETZEL, i, 0, en.pretzel_t, enemies::pretzel_pos(i, &g.movers), (c.0, c.1), p.hp);
    }
    let a = &en.arcade;
    o.enemy(CK_ARCADE, 0, a.anim, a.t, a.pos(), a.pos(), a.hp);
    if let Some((p, t)) = a.intro() {
        o.push(CK_ARCADE_INTRO, 0, 0, t, p);
    }
    let h = &en.hotdog;
    if h.anim != enemies::HOTDOG_GONE {
        o.enemy(CK_HOTDOG, 0, h.anim, h.t.max(0.0), h.pos(), h.pos(), h.hp);
    }
    for (i, s) in en.shots.iter().enumerate().filter(|(_, s)| s.active()) {
        let anim = match s.kind {
            shots::K_ARCADE => !s.alive() as u8,
            shots::K_MAGIC => 0,
            _ => s.var | if s.pink() { SHOT_PINK } else { 0 },
        };
        if let Some(it) = o.push(CK_BALLOON_SHOT + s.kind, i, anim, s.t, (s.x, s.y)) {
            let k = if s.kind == shots::K_ARCADE { shots::ARCADE_SCALE } else { 1.0 };
            (it.sx, it.sy) = (k * s.scale(), k);
            // el canon y el puesto crean la bala con angulo 0 y velocidad negativa
            if !matches!(s.kind, shots::K_CANNON | shots::K_HOTDOG) {
                it.rot = crate::math::atan2f(s.vy, s.vx).to_degrees();
            }
        }
    }
}

fn state_of<'a>(state: *const GameState) -> Option<&'a GameState> {
    // SAFETY: el puntero viene de C++; `as_ref` descarta null.
    unsafe { state.as_ref() }.filter(|s| s.level_id == LEVEL_CIRCUS)
}

/// Devuelve 1 si el nivel es este y escribio la vista.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn circus_view(state: *const GameState, out: *mut CircusView) -> i32 {
    let (Some(s), false) = (state_of(state), out.is_null()) else { return 0 };
    fill(game_ref(s), unsafe { &mut *out });
    1
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn circus_enemy_view(state: *const GameState, out: *mut CircusEnemyView) -> i32 {
    let (Some(s), false) = (state_of(state), out.is_null()) else { return 0 };
    let v = unsafe { &mut *out };
    let g = game_ref(s);
    v.count = 0;
    v.sfx = g.en.sfx;
    enemies(g, v);
    1
}

/// Colliders cerca de la camara como `[tipo, x, y, hw, hh, angulo en radianes]` (F1): 5 suelo/plataforma, 11 pared o
/// techo, 12 dano y 13 campanas y blancos.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn circus_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    let (Some(s), false) = (state_of(state), out.is_null()) else { return 0 };
    let g = game_ref(s);
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let near = |x: f32, y: f32, r: f32| (x - g.cam.x).abs() < 1400.0 + r && (y - g.cam.y).abs() < 900.0 + r;
    let mut n = 0usize;
    for i in (0..COL_CAM_LEFT + 2).filter(|&i| g.col_enabled(i)) {
        let (c, dx, dy) = motor::collider(g, i);
        let (x, y) = (c.cx + dx, c.cy + dy);
        if n < buf.len() && near(x, y, c.hw.max(c.hh)) {
            let kind = if c.kind == GROUND { 5.0 } else { 11.0 };
            buf[n] = [kind, x, y, c.hw, c.hh, c.rot.to_radians()];
            n += 1;
        }
    }
    let mut shapes = [[0.0f32; 6]; 128];
    let k = enemies::debug_shapes(s, &mut shapes);
    for sh in shapes.iter().take(k).filter(|sh| near(sh[1], sh[2], 200.0)) {
        if n < buf.len() {
            buf[n] = *sh;
            n += 1;
        }
    }
    n as u32
}

/// Monedas ya guardadas (bit i = COINS[i]). `platforming_set_saved_coins` vive en tree/view.rs y no conoce este nivel.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn circus_set_saved_coins(state: *mut GameState, bits: u8) {
    if let Some(s) = unsafe { state.as_mut() }
        && s.level_id == LEVEL_CIRCUS
    {
        super::set_saved_coins(s, bits);
    }
}
