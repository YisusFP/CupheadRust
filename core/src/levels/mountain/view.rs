//! Vista plana (repr(C)) de Rugged Ridge para el render: camara, piezas moviles, plataformas rotas, monedas, salida y
//! enemigos (`ForestEnemySprite`: tipo, estado del Animator, tiempo y transform). El core no sabe de sprites.
use super::enemies::data::*;
use super::enemies::{cyclops, dragon, fan, flamer, miner, mudman, satyr, wall};
use super::game::{ForestGame, game_ref};
use super::geom::GROUND;
use super::motor::{self, COL_CAM_LEFT};
use super::movers::N_MOVERS;
use super::scene_gen::{COINS, FIRST_GIANT, MV_ELEVATOR, MV_SCALE, N_GIANT};
use crate::levels::forest::enemies::view::ForestEnemySprite;
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MountainView {
    /// Posicion de CupheadLevelCamera (modo Path, sin temblor).
    pub cam_x: f32,
    pub cam_y: f32,
    /// Origen de cada pieza movil (MOVERS): 3 de pingpong_cr, Scale_Left/Right de las 3 balanzas y ScrollingPieces.
    pub mover_x: [f32; N_MOVERS],
    pub mover_y: [f32; N_MOVERS],
    /// Desplazamiento de ScrollingPieces y de Drag_Ruins (su hijo) respecto a la escena.
    pub scroll_x: f32,
    pub scroll_y: f32,
    /// `speed` del elevador (los ScrollingBackgroundElevator frenan igual) y su fase (machines::EL_*).
    pub lift_speed: f32,
    /// directionManager.down.pos.y (LevelPlayerShadow).
    pub down_y: f32,
    /// Posicion de cada LevelCoin (la tercera viaja con el elevador).
    pub coin_x: [f32; COINS.len()],
    pub coin_y: [f32; COINS.len()],
    /// MountainLevelGiantPlatform (orden por x): bit i = rota / rota en este cuadro. Partidas en dos u32.
    pub giant_gone: [u32; 2],
    pub giant_events: [u32; 2],
    /// ScaleState de cada balanza (0 derecha abajo, 1 izquierda abajo, 2 quieta).
    pub scale_state: [u8; SCALES.len()],
    pub lift_phase: u8,
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub coin_count: u8,
}

const _: () = assert!(N_MOVERS == 10 && MV_SCALE == 3 && MV_ELEVATOR == 9);
const _: () = assert!(core::mem::size_of::<MountainView>() == 168);

/// Tipos (ForestEnemySprite.kind) de Rugged Ridge.
pub const MK_MINER: u8 = 0;
pub const MK_ROPE: u8 = 1;
pub const MK_PICKAXE: u8 = 2;
pub const MK_SATYR: u8 = 3;
/// `anim` | MK_BIT_BIG en el hombre de barro grande.
pub const MK_MUDMAN: u8 = 4;
/// `anim` | MK_BIT_BIG en el prefab del costado.
pub const MK_DRAGON: u8 = 5;
/// `anim` = 1 rosa (tambien en MK_OIL).
pub const MK_FIRE: u8 = 6;
/// `anim` 0 Flame_Appear_Loop, 1 Flame_Appear, 2 Flame_Face.
pub const MK_FLAMER: u8 = 7;
/// `anim` | MK_BIT_WIND con el viento encendido.
pub const MK_FAN: u8 = 8;
pub const MK_WALL: u8 = 9;
pub const MK_WALL_HEAD: u8 = 10;
pub const MK_OIL: u8 = 11;
/// `anim` 0 corre, 1 cae.
pub const MK_CYCLOPS: u8 = 12;
/// Sombra del satiro en el aire (UpdateShadow): `t` = altura / maxShadowDistance.
pub const MK_SHADOW: u8 = 13;

pub const MK_BIT_BIG: u8 = 16;
pub const MK_BIT_WIND: u8 = 16;
/// Minero: sprite Up / Down de look_direction_cr (sin bits = Straight).
pub const MK_BIT_UP: u8 = 16;
pub const MK_BIT_DOWN: u8 = 32;
/// Satiro en la capa Background (change_layer_cr: primeros 0.5 s).
pub const MK_BIT_BACK: u8 = 16;

pub const MOUNTAIN_EN_MAX: usize = 80;
/// Satyr.prefab: maxShadowDistance.
const SATYR_SHADOW: f32 = 150.0;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MountainEnemyView {
    pub count: u32,
    /// Bits enemies::SFX_*.
    pub sfx: u32,
    pub items: [ForestEnemySprite; MOUNTAIN_EN_MAX],
}

fn split(v: u64) -> [u32; 2] {
    [v as u32, (v >> 32) as u32]
}

fn fill(g: &ForestGame) -> MountainView {
    let scroll = g.scroll();
    let gone = (0..N_GIANT).filter(|&k| !g.col_enabled((FIRST_GIANT + k) as i16)).fold(0u64, |m, k| m | 1 << k);
    MountainView {
        cam_x: g.cam.x,
        cam_y: g.cam.y,
        mover_x: core::array::from_fn(|i| g.movers[i].x),
        mover_y: core::array::from_fn(|i| g.movers[i].y),
        scroll_x: scroll.0,
        scroll_y: scroll.1,
        lift_speed: if g.mach.moving { g.mach.speed } else { 0.0 },
        down_y: g.rays.down.pos,
        coin_x: core::array::from_fn(|i| g.coin_pos(i).0),
        coin_y: core::array::from_fn(|i| g.coin_pos(i).1),
        giant_gone: split(gone),
        giant_events: split(g.en.broken),
        scale_state: g.mach.scale,
        lift_phase: g.mach.phase,
        coins: g.coins,
        coin_events: g.coin_events,
        exit_state: g.exit_state,
        coin_count: COINS.len() as u8,
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mountain_view(state: *const GameState, out: *mut MountainView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_MOUNTAIN {
        return 0;
    }
    unsafe { out.write(fill(game_ref(s))) };
    1
}

struct Out<'a> {
    v: &'a mut MountainEnemyView,
}

/// Un sprite: tipo, hueco, estado, tiempo del clip, transform, centro del collider, escala x, giro y vida.
struct Item(u8, usize, u8, f32, (f32, f32), (f32, f32), f32, f32, f32);

impl Out<'_> {
    fn push(&mut self, it: Item) {
        let n = self.v.count as usize;
        if n >= MOUNTAIN_EN_MAX {
            return;
        }
        let Item(kind, slot, anim, t, pos, c, sx, rot, hp) = it;
        self.v.items[n] = ForestEnemySprite {
            x: pos.0,
            y: pos.1,
            cx: c.0,
            cy: c.1,
            t,
            sx,
            sy: 1.0,
            rot,
            hp,
            kind,
            anim,
            id: ((kind as u16) << 8) | slot as u16,
        };
        self.v.count += 1;
    }
}

fn enemies(g: &ForestGame, player: (f32, f32), o: &mut Out) {
    let en = &g.en;
    let scroll = g.scroll();
    for (i, m) in en.miners.iter().enumerate() {
        if let Some((x, y, sx)) = miner::rope(m, i) {
            o.push(Item(MK_ROPE, i, m.anim.st, m.anim.t, (x, y), (x, y), sx, 0.0, -1.0));
        }
        if m.alive() {
            // look_direction_cr: +-30 px respecto a LookAt (183 px sobre los pies)
            let d = player.1 - (m.y + 183.0);
            let look = match m.aware {
                true if d > 30.0 => MK_BIT_UP,
                true if d <= -30.0 => MK_BIT_DOWN,
                _ => 0,
            };
            let b = m.bounds();
            o.push(Item(MK_MINER, i, m.anim.st | look, m.anim.t, (m.x, m.y), (b.0, b.1), m.sx(), 0.0, m.hp));
        }
    }
    for (i, p) in en.picks.iter().enumerate().filter(|(_, p)| p.active) {
        o.push(Item(MK_PICKAXE, i, p.leg, p.t, (p.x, p.y), (p.x, p.y), 1.0, p.rot, -1.0));
    }
    for (i, e) in en.satyrs.iter().enumerate().filter(|(_, e)| e.active) {
        let b = e.bounds();
        let back = if e.col_on { 0 } else { MK_BIT_BACK };
        let high = (e.b.y - e.b.down_y) / SATYR_SHADOW;
        if !e.b.grounded && e.b.down_y != 0.0 && (0.0..1.0).contains(&high) {
            let p = (e.b.x, e.b.down_y);
            o.push(Item(MK_SHADOW, i, 0, high, p, p, 1.0, 0.0, -1.0));
        }
        o.push(Item(MK_SATYR, i, e.anim.st | back, e.anim.t, (e.b.x, e.b.y), (b.0, b.1), e.sx(), 0.0, e.hp));
    }
    for (i, m) in en.muds.iter().enumerate().filter(|(_, m)| m.active) {
        let b = m.bounds();
        o.push(Item(
            MK_MUDMAN,
            i,
            m.anim.st | (m.big * MK_BIT_BIG),
            m.anim.t,
            (m.b.x, m.b.y),
            (b.0, b.1),
            m.sx(),
            0.0,
            m.hp,
        ));
    }
    for (i, d) in en.dragons.iter().enumerate().filter(|(_, d)| d.active) {
        let c = d.circle();
        let side = d.side() as u8 * MK_BIT_BIG;
        o.push(Item(MK_DRAGON, i, d.anim.st | side, d.anim.t, (d.x(), d.y), (c.0, c.1), d.sx(), 0.0, d.hp));
    }
    for (i, f) in en.fires.iter().enumerate().filter(|(_, f)| f.active) {
        let rot = crate::math::atan2f(f.vy, f.vx).to_degrees();
        o.push(Item(MK_FIRE, i, f.pink as u8, 0.0, (f.x, f.y), (f.x, f.y), 1.25, rot, -1.0));
    }
    for (i, f) in en.flamers.iter().enumerate().filter(|(_, f)| !f.off) {
        let c = f.circle();
        let (st, t) = if f.t < 0.0 {
            (0, 0.0)
        } else if f.t < 0.25 {
            (1, f.t)
        } else {
            (2, f.face_t())
        };
        o.push(Item(MK_FLAMER, i, st, t, (f.x, f.y), (c.0, c.1), 1.0, 0.0, f.hp));
    }
    for (i, f) in en.fans.iter().enumerate() {
        let b = fan::bounds(f, i);
        let wind = if f.fan_on { MK_BIT_WIND } else { 0 };
        o.push(Item(MK_FAN, i, f.anim.st | wind, f.anim.t, (FANS[i].x, FANS[i].y), (b.0, b.1), 1.0, 0.0, f.hp));
    }
    for (i, w) in en.walls.iter().enumerate().filter(|(_, w)| !w.gone) {
        let d = &WALLS[i];
        let sc = if d.scroll { scroll } else { (0.0, 0.0) };
        let shake = if !w.dead {
            0.0
        } else if w.up {
            4.0
        } else {
            -4.0
        };
        let p = (d.x + sc.0, d.y + sc.1 + shake);
        o.push(Item(MK_WALL, i, w.anim.st, w.anim.t, p, p, 1.0, 0.0, w.hp));
        let h = wall::head_pos(w, i, scroll);
        let h = (h.0, h.1 + shake);
        o.push(Item(MK_WALL_HEAD, i, w.face.st, w.face.t, h, h, 1.0, 0.0, w.hp));
    }
    for (i, p) in en.oils.iter().enumerate().filter(|(_, p)| p.active) {
        let c = p.circle();
        o.push(Item(MK_OIL, i, p.pink as u8, p.hit_t, (p.x, p.y), (c.0, c.1), 1.0, p.rot, -1.0));
    }
    if let Some(b) = cyclops::bounds(&en.cyclops) {
        let st = (en.cyclops.phase >= cyclops::P_FALL) as u8;
        o.push(Item(MK_CYCLOPS, 0, st, en.cyclops.t, (en.cyclops.x, CYCLOPS.y), (b.0, b.1), 1.0, 0.0, -1.0));
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mountain_enemy_view(state: *const GameState, out: *mut MountainEnemyView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_MOUNTAIN {
        return 0;
    }
    let v = unsafe { &mut *out };
    let g = game_ref(s);
    v.count = 0;
    v.sfx = g.en.sfx;
    enemies(g, (s.x, s.y), &mut Out { v });
    1
}

/// Colliders cerca de la camara como `[tipo, x, y, hw, hh, angulo en radianes]` (F1): 5 suelo/plataforma, 11 pared o
/// techo, 12 enemigos.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn mountain_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_MOUNTAIN {
        return 0;
    }
    let g = game_ref(s);
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let near = |x: f32, y: f32, r: f32| (x - g.cam.x).abs() < 1400.0 + r && (y - g.cam.y).abs() < 900.0 + r;
    let mut shapes = [[0.0f32; 6]; 96];
    let k = super::enemies::debug_shapes(s, &mut shapes);
    let terrain = (0..COL_CAM_LEFT + 2).filter(|&i| g.col_enabled(i)).filter_map(|i| {
        let (c, dx, dy) = motor::collider(g, i);
        let kind = if c.kind == GROUND { 5.0 } else { 11.0 };
        let sh = [kind, c.cx + dx, c.cy + dy, c.hw, c.hh, c.rot.to_radians()];
        near(sh[1], sh[2], c.hw.max(c.hh)).then_some(sh)
    });
    let hazards = shapes[..k].iter().copied().filter(|h| near(h[1], h[2], h[3].max(h[4])));
    let mut n = 0u32;
    for (slot, sh) in buf.iter_mut().zip(terrain.chain(hazards)) {
        *slot = sh;
        n += 1;
    }
    n
}
