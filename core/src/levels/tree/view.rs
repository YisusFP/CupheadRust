//! Vista plana (repr(C)) de Treetop Trouble para el render de plataform_pc: camara, plataformas (pingpong_cr y las
//! LevelPlatform de los mosquitos), monedas, salida y los enemigos (tipo, estado del Animator, tiempo y transform).
//! El core no sabe de sprites: render_tree_enemies.cpp traduce (tipo, estado) al clip de tree_enemy_atlas.h.
use super::enemies::data::*;
use super::enemies::{butterfly, dragonfly, ladybug, log_shot, mosquito};
use super::game::{ForestGame, game_ref};
use super::geom::{GROUND, WALL};
use super::motor::{self, COL_CAM_LEFT};
use super::movers::N_MOVERS;
use super::scene_gen::{COINS, COLLIDERS, MOSQS};
use crate::levels::forest::enemies::view::ForestEnemySprite;
use crate::types::*;

pub const TREE_MOVERS: usize = N_MOVERS;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct TreeView {
    /// Posicion de CupheadLevelCamera (modo Path, con moveY).
    pub cam_x: f32,
    pub cam_y: f32,
    /// Origen de cada plataforma movil (MOVERS) y despues la LevelPlatform de cada mosquito (MOSQS).
    pub mover_x: [f32; N_MOVERS],
    pub mover_y: [f32; N_MOVERS],
    /// Hundimiento (PlatformingLevelPlatformSag) de la plataforma hija de cada mover.
    pub mover_sag: [f32; N_MOVERS],
    /// directionManager.down.pos.y (LevelPlayerShadow).
    pub down_y: f32,
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub coin_count: u8,
}

const _: () = assert!(N_MOVERS == 36);

/// Tipos (ForestEnemySprite.kind) del arbol.
pub const TK_WOODPECKER: u8 = 0;
pub const TK_BEETLE: u8 = 1;
pub const TK_LOG: u8 = 2;
pub const TK_LOG_SHOT: u8 = 3;
pub const TK_LADYBUG: u8 = 4;
pub const TK_MOSQUITO: u8 = 5;
pub const TK_DRAGONFLY: u8 = 6;
pub const TK_DF_SHOT: u8 = 7;
pub const TK_BUTTERFLY: u8 = 8;

/// Bits de `anim` de los mosquitos (los 4 bajos son el Type, AA..CC = 0..8).
pub const MQ_STRUGGLING: u8 = 16;
pub const MQ_DYING: u8 = 32;
/// SetLetters ya corrio (activate_cr termino al menos una vez): Pick_Type pasa al Idle de su tipo.
pub const MQ_LETTERS: u8 = 64;
/// Woodpecker: isAttacking (capa FX).
pub const WP_ATTACKING: u8 = 128;
/// Mariquita en el suelo (la que rebota salta y suena "level_platform_ladybug_bounce").
pub const LB_GROUNDED: u8 = 16;

pub const TREE_EN_MAX: usize = 128;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct TreeEnemyView {
    pub count: u32,
    pub sfx: u32,
    pub items: [ForestEnemySprite; TREE_EN_MAX],
}

fn fill(g: &ForestGame, out: &mut TreeView) {
    out.cam_x = g.cam.x;
    out.cam_y = g.cam.y;
    for i in 0..N_MOVERS {
        out.mover_x[i] = g.movers[i].x;
        out.mover_y[i] = g.movers[i].y;
        out.mover_sag[i] = 0.0;
    }
    for (slot, &c) in g.sag_col.iter().enumerate() {
        if c >= 0 {
            let m = COLLIDERS[c as usize].mover;
            if m >= 0 {
                out.mover_sag[m as usize] = g.sag[slot].y;
            }
        }
    }
    out.down_y = g.rays.down.pos;
    out.coins = g.coins;
    out.coin_events = g.coin_events;
    out.exit_state = g.exit_state;
    out.coin_count = COINS.len() as u8;
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn tree_view(state: *const GameState, out: *mut TreeView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_TREE {
        return 0;
    }
    fill(game_ref(s), unsafe { &mut *out });
    1
}

struct Out<'a> {
    v: &'a mut TreeEnemyView,
}

impl Out<'_> {
    #[allow(clippy::too_many_arguments)]
    fn push(
        &mut self,
        kind: u8,
        slot: usize,
        anim: u8,
        t: f32,
        pos: (f32, f32),
        c: (f32, f32),
        scale: (f32, f32),
        rot: f32,
        hp: f32,
    ) {
        let n = self.v.count as usize;
        if n >= TREE_EN_MAX {
            return;
        }
        self.v.items[n] = ForestEnemySprite {
            x: pos.0,
            y: pos.1,
            cx: c.0,
            cy: c.1,
            t,
            sx: scale.0,
            sy: scale.1,
            rot,
            hp,
            kind,
            anim,
            id: ((kind as u16) << 8) | slot as u16,
        };
        self.v.count += 1;
    }
}

fn enemies(g: &ForestGame, o: &mut Out) {
    let en = &g.en;
    for (i, (w, d)) in en.woodpeckers.iter().zip(WOODPECKERS.iter()).enumerate() {
        if w.gone {
            continue;
        }
        let att = if w.anim.bools & (1 << super::enemies::wp_anim::P_ISATTACKING) != 0 { WP_ATTACKING } else { 0 };
        o.push(TK_WOODPECKER, i, w.anim.state | att, w.anim.t, (w.x, w.y), (w.x, w.y), (d.sx, d.sy), d.rot, -1.0);
    }
    for (i, (b, d)) in en.beetles.iter().zip(BEETLES.iter()).enumerate() {
        if !b.sr_on {
            continue;
        }
        let (cx, cy, _) = super::enemies::beetle::circle(b, d);
        let step = b.motion_frame.min(13 - b.motion_frame);
        let sprite_y = b.y + 2.0 * step as f32;
        o.push(TK_BEETLE, i, b.anim.state, b.anim.t, (b.x, sprite_y), (cx, cy), (b.scale_x, 1.0), 0.0, b.hp);
    }
    for (h_i, (h, d)) in en.handlers.iter().zip(LOG_HANDLERS.iter()).enumerate() {
        if !h.alive {
            continue;
        }
        let sx = if d.facing_right { -1.0 } else { 1.0 };
        for (i, l) in h.logs[..h.n as usize].iter().enumerate() {
            // orden de dibujo = i (sortingOrder num++ de SetupLogs); el tipo va en los 4 bits altos
            o.push(TK_LOG, h_i * 8 + i, l.st | (l.ty << 4), l.t, (d.x, l.y), (d.x, l.y), (sx, 1.0), 0.0, h.hp);
        }
    }
    for (i, s) in en.log_shots.iter().enumerate() {
        if !s.active {
            continue;
        }
        let (cx, cy) = log_shot::center(s);
        o.push(
            TK_LOG_SHOT,
            i,
            s.pink as u8,
            s.life,
            (s.x, s.y),
            (cx, cy),
            (if s.left { 1.0 } else { -1.0 }, 1.0),
            0.0,
            -1.0,
        );
    }
    for (i, b) in en.ladybugs.iter().enumerate() {
        if !b.active || b.fresh {
            continue;
        }
        let (cx, cy, _) = ladybug::circle(b);
        // localScale: 0.94 del prefab hasta CalculateDirection, luego (+-1, 1)
        // PlatformingLevelGroundMovementEnemy.CalculateDirection: native art faces left.
        let sc = if b.scaled { (-(b.dir as f32), 1.0) } else { (0.94, 0.94) };
        let g = if b.grounded { LB_GROUNDED } else { 0 };
        o.push(TK_LADYBUG, i, b.ty | g, 0.0, (b.x, b.y), (cx, cy), sc, 0.0, b.hp);
    }
    for (k, (m, d)) in en.mosq.iter().zip(MOSQS.iter()).enumerate() {
        let mut a = d.kind & 15;
        if mosquito::struggling(m) {
            a |= MQ_STRUGGLING;
        }
        if mosquito::dying(m) {
            a |= MQ_DYING;
        }
        if mosquito::letters_set(m) {
            a |= MQ_LETTERS;
        }
        o.push(TK_MOSQUITO, k, a, 0.0, (d.x, m.y), (d.x, m.y), (1.0, 1.0), 0.0, -1.0);
    }
    let df = &en.dragonfly;
    if dragonfly::visible(df) {
        o.push(TK_DRAGONFLY, 0, df.anim.state, df.anim.t, (df.x, df.y), dragonfly::center(df), (1.0, 1.0), 0.0, df.hp);
    }
    for (i, s) in en.df_shots.iter().enumerate() {
        if !s.active() {
            continue;
        }
        let rot = crate::math::atan2f(s.vy, s.vx).to_degrees();
        o.push(TK_DF_SHOT, i, 0, 10.0 - s.life, (s.x, s.y), (s.x, s.y), (1.0, 1.0), rot, -1.0);
    }
    for (i, b) in en.butterflies.iter().enumerate() {
        if !b.active() {
            continue;
        }
        let s = b.scale as f32;
        o.push(
            TK_BUTTERFLY,
            i,
            b.color | (b.anim << 4),
            0.0,
            (b.x, b.y),
            (b.x, b.y),
            (s, 1.0),
            butterfly::ROT * s,
            -1.0,
        );
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn tree_enemy_view(state: *const GameState, out: *mut TreeEnemyView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_TREE {
        return 0;
    }
    let v = unsafe { &mut *out };
    v.count = 0;
    let g = game_ref(s);
    v.sfx = g.en.sfx;
    enemies(g, &mut Out { v });
    1
}

/// Colliders del nivel cerca de la camara como `[tipo, x, y, hw, hh, angulo en radianes]` (F1): 5 suelo/plataforma,
/// 11 pared o techo, 12 enemigos (cajas de dano).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn tree_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_TREE {
        return 0;
    }
    let g = game_ref(s);
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let mut n = 0usize;
    let near = |x: f32, y: f32, r: f32| (x - g.cam.x).abs() < 1400.0 + r && (y - g.cam.y).abs() < 900.0 + r;
    for i in 0..COL_CAM_LEFT + 2 {
        if n >= buf.len() {
            break;
        }
        if !g.col_enabled(i) {
            continue;
        }
        let (c, dx, dy) = motor::collider(g, i);
        let (x, y) = (c.cx + dx, c.cy + dy);
        if !near(x, y, c.hw.max(c.hh)) {
            continue;
        }
        let kind = if c.kind == GROUND {
            5.0
        } else if c.kind == WALL {
            11.0
        } else {
            11.0
        };
        buf[n] = [kind, x, y, c.hw, c.hh, c.rot * (core::f32::consts::PI / 180.0)];
        n += 1;
    }
    let mut shapes = [[0.0f32; 6]; 96];
    let k = super::enemies::debug_shapes(s, &mut shapes);
    for sh in shapes.iter().take(k) {
        if n >= buf.len() {
            break;
        }
        if near(sh[1], sh[2], 200.0) {
            buf[n] = *sh;
            n += 1;
        }
    }
    n as u32
}

/// Monedas de Forest Follies / Treetop Trouble ya recogidas en la partida guardada (bit i = LevelCoin i, orden de
/// COINS): LevelCoin.Awake las destruye al cargar el nivel. Se llama justo despues de game_init_forest/tree.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn platforming_set_saved_coins(state: *mut GameState, bits: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    match s.level_id {
        LEVEL_FOREST => crate::levels::forest::set_saved_coins(s, bits),
        LEVEL_TREE => super::set_saved_coins(s, bits),
        LEVEL_CIRCUS => crate::levels::circus::set_saved_coins(s, bits),
        LEVEL_FUNHOUSE => crate::levels::funhouse::view::funhouse_set_saved_coins(s, bits),
        LEVEL_MOUNTAIN => crate::levels::mountain::set_saved_coins(s, bits),
        LEVEL_HARBOUR => crate::levels::harbour::set_saved_coins(s, bits),
        _ => {}
    }
}
