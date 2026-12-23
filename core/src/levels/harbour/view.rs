//! Vistas planas (repr(C)) de Perilous Piers para el render: camara, plataformas, monedas y salida (`HarbourView`) y los
//! objetos (`HarbourEnemyView`, con el mismo `ForestEnemySprite` del bosque y del arbol).
use super::enemies::data::*;
use super::enemies::{barnacle, rides, shots, types::Shape, walker};
use super::game::{ForestGame, MAX_SAG, game_ref};
use super::geom::GROUND;
use super::motor::{self, COL_CAM_LEFT};
use super::scene_gen::COINS;
use crate::levels::forest::enemies::view::ForestEnemySprite;
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct HarbourView {
    /// Posicion de CupheadLevelCamera.
    pub cam_x: f32,
    pub cam_y: f32,
    /// Hundimiento de cada PlatformingLevelPlatformSag: cajas de x 13406, 14941, 3443 y 10893.
    pub sag: [f32; MAX_SAG],
    /// directionManager.down.pos.y (LevelPlayerShadow).
    pub down_y: f32,
    /// Tiempo de juego sin pausas: el de los Animator que corren solos (agua, boyas, monedas, icebergs, tentaculos).
    pub clock: f32,
    /// animator.speed del pulpo mientras esta en "Idle" (autoScrollSpeedMultiplier).
    pub ride_speed: f32,
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub coin_count: u8,
    /// Parametros del Animator del pulpo que no son su estado: RIDE_*.
    pub ride: u8,
    pub pad: [u8; 3],
}

/// Bits de `ride`: playerOn (el jugador va en la cabeza) y PlayerShooting (una bala lo toco en este cuadro).
pub const RIDE_ON: u8 = 1;
pub const RIDE_STRUCK: u8 = 2;

/// Tipos (ForestEnemySprite.kind). `anim` es el estado del Animator de cada controller; el resto, como se indica.
pub const HK_BARNACLE: u8 = 0;
/// `anim` + 16 * Type (B).
pub const HK_URCHIN: u8 = 1;
pub const HK_CRAB: u8 = 2;
/// Letra A..D + 16 si Is1.
pub const HK_FISH: u8 = 3;
/// Letra A..D + 16 * animacion (0 lenta, 1 rapida).
pub const HK_KRILL: u8 = 4;
/// Letra A..D.
pub const HK_STAR: u8 = 5;
pub const HK_LOBSTER: u8 = 6;
pub const HK_CLAM: u8 = 7;
/// Capa 0 del controller + OCTOPUS_*.
pub const HK_OCTOPUS: u8 = 8;
/// Tipo 0..2 (A, B, C).
pub const HK_TENTACLE: u8 = 9;
pub const HK_BUOY: u8 = 10;
/// Dibujo 0..2 (Iceberg1..3).
pub const HK_ICEBERG: u8 = 11;
/// shots::SHOT_*.
pub const HK_SHOT: u8 = 12;
pub const HK_OCTO_SHOT: u8 = 13;

/// Bits de `anim` del pulpo: gema rosa encendida, agachado (IsHit), sobre la camara y despidiendose.
pub const OCTOPUS_GEM: u8 = 16;
pub const OCTOPUS_HIT: u8 = 32;
pub const OCTOPUS_RIDE: u8 = 64;
pub const OCTOPUS_END: u8 = 128;

/// Dibujo de cada iceberg de `ICEBERGS` y transform (x, y) y tipo de cada tentaculo (Tentacle_Platform_A, B, C y A (1)).
const ICEBERG_ART: [u8; ICEBERGS.len()] = [1, 0, 2, 0];
const TENTACLES: [(f32, f32, u8); 4] =
    [(19768.0, -1177.6781, 0), (20421.0, -1236.0, 1), (21558.0, -1258.1128, 2), (22128.0, -1262.0, 0)];

pub const HARBOUR_EN_MAX: usize = 80;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct HarbourEnemyView {
    pub count: u32,
    pub sfx: u32,
    pub items: [ForestEnemySprite; HARBOUR_EN_MAX],
}

// Tamanos que debe repetir shared/ffi_core.h
const _: () = assert!(core::mem::size_of::<HarbourView>() == 44);
const _: () = assert!(core::mem::size_of::<HarbourEnemyView>() == 8 + 40 * HARBOUR_EN_MAX);

fn level_state(state: *const GameState) -> Option<&'static GameState> {
    unsafe { state.as_ref() }.filter(|s| s.level_id == LEVEL_HARBOUR)
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn harbour_view(state: *const GameState, out: *mut HarbourView) -> i32 {
    let (Some(s), false) = (level_state(state), out.is_null()) else { return 0 };
    let g = game_ref(s);
    let v = HarbourView {
        cam_x: g.cam.x,
        cam_y: g.cam.y,
        sag: g.sag.map(|s| s.y),
        down_y: g.rays.down.pos,
        clock: g.en.clock,
        ride_speed: g.cam.auto_mult,
        coins: g.coins,
        coin_events: g.coin_events,
        exit_state: g.exit_state,
        coin_count: COINS.len() as u8,
        ride: (super::enemies::rider_on(g) as u8 * RIDE_ON) | (g.en.octopus.struck() as u8 * RIDE_STRUCK),
        pad: [0; 3],
    };
    unsafe { out.write(v) };
    1
}

/// Objeto por dibujar: transform, escala, giro en grados, vida (-1 = no recibe dano), Animator y centro del collider.
struct Item {
    pos: (f32, f32),
    scale: (f32, f32),
    rot: f32,
    hp: f32,
    anim: u8,
    t: f32,
    center: Option<Shape>,
}

impl Item {
    fn at(pos: (f32, f32), scale: f32, anim: u8, t: f32) -> Item {
        Item { pos, scale: (scale, scale), rot: 0.0, hp: -1.0, anim, t, center: None }
    }
    fn hp(self, hp: f32) -> Item {
        Item { hp, ..self }
    }
    /// Escala x negativa.
    fn flip(mut self, on: bool) -> Item {
        if on {
            self.scale.0 = -self.scale.0;
        }
        self
    }
    fn center(self, s: Shape) -> Item {
        Item { center: Some(s), ..self }
    }
}

impl HarbourEnemyView {
    fn push(&mut self, kind: u8, slot: usize, i: Item) {
        let n = self.count as usize;
        if n >= HARBOUR_EN_MAX {
            return;
        }
        let c = i.center.map_or(i.pos, |s| (s.bounds().0, s.bounds().1));
        self.items[n] = ForestEnemySprite {
            x: i.pos.0,
            y: i.pos.1,
            cx: c.0,
            cy: c.1,
            t: i.t,
            sx: i.scale.0,
            sy: i.scale.1,
            rot: i.rot,
            hp: i.hp,
            kind,
            anim: i.anim,
            id: ((kind as u16) << 8) | slot as u16,
        };
        self.count += 1;
    }
}

fn enemies(g: &ForestGame, v: &mut HarbourEnemyView) {
    let en = &g.en;
    let clock = en.clock;
    for (i, ice) in ICEBERGS.iter().enumerate().filter(|(i, _)| en.icebergs & (1 << i) == 0) {
        v.push(HK_ICEBERG, i, Item::at((ice.x, ice.y), 1.0, ICEBERG_ART[i], clock));
    }
    for (i, &p) in BUOYS.iter().enumerate() {
        v.push(HK_BUOY, i, Item::at(p, 0.93, 0, clock));
    }
    for (i, t) in en.tentacles.iter().enumerate().filter(|(_, t)| !t.gone) {
        let (x, y, kind) = TENTACLES[i];
        v.push(HK_TENTACLE, i, Item::at((x, y + t.dy), 0.92, kind, clock));
    }
    let o = &en.octopus;
    if o.phase != rides::O_GONE {
        let bits = [
            (o.gem, OCTOPUS_GEM),
            (o.tuck != 0, OCTOPUS_HIT),
            (o.phase == rides::O_RIDE, OCTOPUS_RIDE),
            (o.phase == rides::O_END, OCTOPUS_END),
        ];
        let anim = bits.iter().filter(|b| b.0).fold(o.anim.state, |a, b| a | b.1);
        v.push(HK_OCTOPUS, 0, Item::at((o.x, o.y), 0.92, anim, o.anim.t));
    }
    for (i, b) in en.barnacles.iter().enumerate().filter(|(_, b)| b.alive) {
        let item = Item::at(BARNACLES[i], 0.85, b.anim.state, b.anim.t);
        v.push(HK_BARNACLE, i, item.hp(b.hp).center(barnacle::shape(BARNACLES[i])));
    }
    for (i, w) in en.urchins.iter().enumerate().filter(|(_, w)| w.alive) {
        // CalculateDirection: escala x -+1 (la y conserva 0.9)
        let mut item = Item::at((w.x, w.y), 0.9, w.anim.state | URCHINS[i].2 << 4, w.anim.t);
        item.scale.0 = if w.right { -1.0 } else { 1.0 };
        v.push(HK_URCHIN, i, item.hp(w.hp).center(walker::shape(w)));
    }
    for (i, w) in en.crabs.iter().enumerate().filter(|(_, w)| w.alive) {
        v.push(HK_CRAB, i, Item::at((w.x, w.y), 0.79, w.anim.state, w.anim.t).center(walker::shape(w)));
    }
    for (i, f) in en.fish.iter().enumerate().filter(|(_, f)| f.active) {
        let item = Item::at((f.x, f.y), 0.93, f.color | (f.one as u8) << 4, f.t).flip(f.right);
        v.push(HK_FISH, i, item.hp(f.hp).center(f.shape()));
    }
    for (i, k) in en.krill.iter().enumerate().filter(|(_, k)| k.active) {
        v.push(HK_KRILL, i, Item::at((k.x, k.y), 0.85, k.color | k.anim << 4, k.t).hp(k.hp));
    }
    for (i, s) in en.stars.iter().enumerate().filter(|(_, s)| s.active) {
        v.push(HK_STAR, i, Item::at((s.x, s.y), 0.93, s.color, s.t).hp(s.hp()).center(s.shape()));
    }
    let l = &en.lobster;
    if l.visible() {
        let item = Item::at((l.x, l.y), 0.97, l.anim.state, l.anim.t).flip(!l.right);
        v.push(HK_LOBSTER, 0, item.hp(l.hp).center(l.shape()));
    }
    let c = &en.clam;
    if c.visible() {
        let mut item = Item::at((c.x, c.y), 0.9, c.anim.state, c.anim.t);
        item.rot = -0.65;
        v.push(HK_CLAM, 0, item.hp(c.hp).center(c.shape()));
    }
    for (i, s) in en.shots.iter().enumerate().filter(|(_, s)| s.active) {
        let mut item = Item::at((s.x, s.y), shots::scale(s), s.kind, s.life);
        item.rot = s.rot;
        v.push(HK_SHOT, i, item.center(shots::shape(s)));
    }
    if en.octo_shot.active {
        v.push(HK_OCTO_SHOT, 0, Item::at((en.octo_shot.x, en.octo_shot.y), 1.0, 0, en.octo_shot.life));
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn harbour_enemy_view(state: *const GameState, out: *mut HarbourEnemyView) -> i32 {
    let (Some(s), Some(v)) = (level_state(state), unsafe { out.as_mut() }) else { return 0 };
    let g = game_ref(s);
    v.count = 0;
    v.sfx = g.en.sfx;
    enemies(g, v);
    1
}

/// Colliders cerca de la camara como `[tipo, x, y, hw, hh, angulo en radianes]` (F1): 5 suelo o plataforma, 11 pared o
/// techo, 12 dano.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn harbour_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    let (Some(s), false) = (level_state(state), out.is_null()) else { return 0 };
    let g = game_ref(s);
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let near = |s: &[f32; 6]| {
        let r = s[3].max(s[4]);
        (s[1] - g.cam.x).abs() < 1400.0 + r && (s[2] - g.cam.y).abs() < 900.0 + r
    };
    let mut hurt = [[0.0f32; 6]; 96];
    let n_hurt = super::enemies::debug_shapes(s, &mut hurt);
    let solid = (0..COL_CAM_LEFT + 2).filter(|&i| g.col_enabled(i)).map(|i| {
        let (c, dx, dy) = motor::collider(g, i);
        [if c.kind == GROUND { 5.0 } else { 11.0 }, c.cx + dx, c.cy + dy, c.hw, c.hh, c.rot.to_radians()]
    });
    let mut n = 0;
    for (slot, shape) in buf.iter_mut().zip(solid.chain(hurt[..n_hurt].iter().copied()).filter(near)) {
        *slot = shape;
        n += 1;
    }
    n
}
