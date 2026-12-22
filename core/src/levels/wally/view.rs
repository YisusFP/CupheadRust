//! Lo que hace falta para dibujar un cuadro de Wally, sin tocar la simulacion.
//!
//! `WallyView` es `#[repr(C)]`, `Copy` y sin punteros (igual en PC y PSP). Las piezas van de atras hacia adelante.
use super::shots::{FEATHER_HALF, Kind, LASER_HALF, center};
use super::*;
use crate::plane::projectiles::{MAX_BEX, MAX_BOMBS, MAX_BOOMS, MAX_EX};

/// Proyectiles enemigos + pajaritos + huevos en orbita + proyectiles especiales del avion.
pub const MAX_PIECES: usize = N_SHOTS + N_FLOCK + 6 + MAX_EX + MAX_BOMBS + MAX_BOOMS + MAX_BEX;

/// `WallyPiece::kind`: 1..=14 son [`Kind`] (proyectiles enemigos).
pub const P_BIRD: u8 = 32;
pub const P_ORBIT_EGG: u8 = 33;
pub const P_EX: u8 = 34;
pub const P_BOMB: u8 = 35;
pub const P_BOOM: u8 = 36;
pub const P_BOMB_EX: u8 = 37;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct WallyPiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Velocidad, para girar el sprite.
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
    pub kind: u8,
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
    pub _pad: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct WallyView {
    /// El cuco (casa o camilla).
    pub x: f32,
    pub y: f32,
    pub son_x: f32,
    pub son_y: f32,
    pub son_t: f32,
    /// Reloj del disparo del hijo (< 0 = no dispara).
    pub son_shoot_t: f32,
    pub heart_x: f32,
    pub heart_y: f32,
    pub heart_scale: f32,
    pub plane_x: f32,
    pub plane_y: f32,
    pub plane_rot: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Reloj del ataque en curso (casa o camilla) y del clip de las enfermeras (< 0 = quietas).
    pub act_t: f32,
    pub nurse_t: f32,
    /// Sonidos del jugador de este cuadro (`PSFX_*`).
    pub psfx: u32,
    pub difficulty: u8,
    /// Indice del estado de `LevelProperties` en esta dificultad.
    pub stage: u8,
    /// 0 casa, 1 cayendo, 2 fuera, 3 volviendo, 4 camilla.
    pub form: u8,
    /// Casa: 0 intro, 1 quieto, 2 huevos, 3 laser, 4 silbato, 5 plumas. Camilla: 0 quieto, 1 basura, 2 corazon.
    pub act: u8,
    /// 0 sin hijo, 1 peleando, 2 muriendo, 3 yendose.
    pub son: u8,
    pub son_faces_right: bool,
    pub heart_on: bool,
    pub heart_faces_right: bool,
    pub nurse_right: bool,
    pub plane_hidden: bool,
    pub plane_shrunk: bool,
    pub plane_anim: u8,
    pub dead: bool,
    pub n_pieces: u8,
    pub _pad: [u8; 2],
    pub pieces: [WallyPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<WallyPiece>() == 32);
const _: () = assert!(MAX_PIECES == 95);
const _: () = assert!(core::mem::size_of::<WallyView>() == 3128);

impl WallyView {
    pub fn of(state: &GameState) -> WallyView {
        let g = game_ref(state);
        let house = g.form <= FALLING;
        let mut v = WallyView {
            x: g.x,
            y: g.y,
            son_x: g.son.x,
            son_y: g.son.y + g.son.bob(),
            son_t: g.son.t,
            son_shoot_t: g.son.shoot_t,
            heart_x: g.heart.x,
            heart_y: g.heart.y,
            heart_scale: g.heart.scale,
            plane_x: g.rig.plane.motor.x,
            plane_y: g.rig.plane.motor.y,
            plane_rot: g.rig.plane.rotation,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            act_t: if house { g.house.t } else { g.bed.t },
            nurse_t: g.bed.nurse_t,
            psfx: g.rig.psfx,
            difficulty: g.difficulty,
            stage: g.stage,
            form: g.form,
            act: if house { g.house.act } else { g.bed.act },
            son: g.son.st,
            son_faces_right: g.son.dir < 0.0,
            heart_on: g.heart.on,
            heart_faces_right: g.heart.face_right,
            // la enfermera que lanza es la contraria a la siguiente
            nurse_right: !g.bed.right_next,
            plane_hidden: state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played,
            plane_shrunk: g.rig.plane.shrunk(),
            plane_anim: g.rig.plane.anim.state,
            dead: g.life.dead,
            n_pieces: 0,
            _pad: [0; 2],
            pieces: [WallyPiece::default(); MAX_PIECES],
        };
        v.fill(g);
        v
    }

    fn push(&mut self, p: WallyPiece) {
        if (self.n_pieces as usize) < MAX_PIECES {
            self.pieces[self.n_pieces as usize] = p;
            self.n_pieces += 1;
        }
    }

    fn fill(&mut self, g: &WallyState) {
        let piece = |kind: u8, x: f32, y: f32, hw: f32, hh: f32| WallyPiece {
            x,
            y,
            half_w: hw,
            half_h: hh,
            kind,
            ..WallyPiece::default()
        };
        for b in g.birds.active().iter().filter(|b| b.alive) {
            let (cx, cy) = flock::center(b);
            let mut p = piece(P_BIRD, cx, cy, flock::R, flock::R);
            (p.t, p.pink, p.flash) = (b.t, b.tag == flock::PINK, b.flash > 0.0);
            self.push(p);
        }
        for (x, y) in g.son_eggs().into_iter().flatten() {
            self.push(piece(P_ORBIT_EGG, x, y, son::EGG_R, son::EGG_R));
        }
        for s in g.shots.active().iter().filter(|s| s.kind != 0) {
            let (hw, hh) = match Kind::from_tag(s.tag) {
                Kind::Laser => LASER_HALF,
                Kind::Feather => FEATHER_HALF,
                _ => (s.r, s.r),
            };
            let (x, y) = center(s);
            let mut p = piece(s.tag, x, y, hw, hh);
            (p.vx, p.vy, p.t, p.pink) = (s.vx, s.vy, s.t, s.kind == 2);
            self.push(p);
        }
        let a = &g.rig.arsenal;
        for e in a.ex.iter().filter(|e| e.active) {
            let (ox, oy, hw, hh) = e.collider();
            let mut p = piece(P_EX, e.x + ox, e.y + oy, hw, hh);
            p.t = e.life;
            self.push(p);
        }
        for b in a.bombs.iter().filter(|b| b.active) {
            let b_box = crate::plane::projectiles::BOMB_BOX;
            self.push(piece(P_BOMB, b.x, b.y, b_box.0, b_box.1));
        }
        for b in a.booms.iter().filter(|b| b.active) {
            let r = crate::plane::projectiles::BOOM_RADIUS;
            let mut p = piece(P_BOOM, b.x, b.y, r, r);
            p.t = b.t;
            self.push(p);
        }
        for b in a.bex.iter().filter(|b| b.active) {
            let (x, y, hw, hh, ang) = b.obb();
            let mut p = piece(P_BOMB_EX, x, y, hw, hh);
            (p.vx, p.vy) = (crate::math::cosf(ang), crate::math::sinf(ang));
            self.push(p);
        }
    }
}
