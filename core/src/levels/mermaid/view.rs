//! Lo que hace falta para dibujar un cuadro de Cala Maria, sin tocar la simulacion.
//!
//! `MermaidView` es `#[repr(C)]`, `Copy` y sin punteros (igual en PC y PSP). Las piezas van de atras hacia adelante.
use super::merdusa::EEL_BOX;
use super::shots::{Kind, shape};
use super::*;
use crate::plane::projectiles::{MAX_BEX, MAX_BOMBS, MAX_BOOMS, MAX_EX};

/// Peces globo + anguilas + proyectiles enemigos + proyectiles especiales del avion.
pub const MAX_PIECES: usize = N_PUFFS + 8 + N_SHOTS + MAX_EX + MAX_BOMBS + MAX_BOOMS + MAX_BEX;

/// `MermaidPiece::kind`: 1..=10 son [`Kind`] (proyectiles enemigos).
pub const P_PUFF: u8 = 32;
pub const P_EEL: u8 = 33;
pub const P_EX: u8 = 34;
pub const P_BOMB: u8 = 35;
pub const P_BOOM: u8 = 36;
pub const P_BOMB_EX: u8 = 37;
/// Bit de `variant` de un pez globo reventado; su `t` cuenta desde que revento.
pub const PUFF_DYING: u8 = 8;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct MermaidPiece {
    /// Centro de la caja.
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Velocidad o direccion, para girar el sprite.
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
    pub kind: u8,
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
    /// Dibujo: pez globo A-D (+[`PUFF_DYING`]), anguila `estado | indice << 4`, voz del grito, mitad del abanico,
    /// pez que salta o tipo de pilar.
    pub variant: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct MermaidView {
    /// `transform` de la sirena.
    pub x: f32,
    pub y: f32,
    pub act_t: f32,
    pub merdusa_x: f32,
    pub merdusa_y: f32,
    pub merdusa_t: f32,
    pub head_x: f32,
    pub head_y: f32,
    pub head_t: f32,
    /// Cuerpo sin cabeza que cae.
    pub body_x: f32,
    pub body_y: f32,
    pub seahorse_x: f32,
    pub seahorse_y: f32,
    pub seahorse_t: f32,
    pub turtle_x: f32,
    pub turtle_y: f32,
    pub turtle_t: f32,
    /// Distancia recorrida por el coral de la cueva.
    pub coral_scroll: f32,
    /// Reloj del paso (`queen_act`, `queen_phase`) en curso.
    pub queen_pt: f32,
    /// Cuenta atras del paso de disparo de la tortuga.
    pub turtle_wait: f32,
    /// Segundos desde que la Medusacabeza se partio en cuerpo, brazos y cabeza.
    pub body_t: f32,
    pub plane_x: f32,
    pub plane_y: f32,
    pub plane_rot: f32,
    /// Segundos de piedra que faltan (<= 0 = libre).
    pub stone: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Sonidos del jugador de este cuadro (`PSFX_*`).
    pub psfx: u32,
    pub difficulty: u8,
    /// Indice del estado de `LevelProperties` en esta dificultad.
    pub stage: u8,
    /// `queen::{INTRO..GONE}`.
    pub queen_act: u8,
    /// 1 pez del abanico, 2 pez teledirigido, 0 fuera del ataque.
    pub fish: u8,
    pub merdusa_act: u8,
    pub head_act: u8,
    pub head_attack: u8,
    pub body_on: bool,
    /// `critters::{OFF..DYING}`.
    pub seahorse_st: u8,
    pub spray_on: bool,
    pub turtle_st: u8,
    /// Paso del disparo: 0 andando, 1 esperando el reposo, 2 `Shoot_A`, 3 `Shoot_B`.
    pub turtle_shooting: u8,
    pub zapping: bool,
    pub plane_hidden: bool,
    pub plane_shrunk: bool,
    pub plane_anim: u8,
    pub dead: bool,
    pub n_pieces: u8,
    /// Paso dentro del ataque de la sirena (ver `queen_yell`, `queen_summon` y `queen_fish`).
    pub queen_phase: u8,
    pub _pad: [u8; 1],
    pub pieces: [MermaidPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<MermaidPiece>() == 32);
const _: () = assert!(MAX_PIECES == N_PUFFS + 8 + N_SHOTS + MAX_EX + MAX_BOMBS + MAX_BOOMS + MAX_BEX);
const _: () = assert!(core::mem::size_of::<MermaidView>() == 136 + MAX_PIECES * 32);

impl MermaidView {
    pub fn of(state: &GameState) -> MermaidView {
        let g = game_ref(state);
        let (q, m, h) = (&g.queen, &g.med, &g.head);
        let mut v = MermaidView {
            x: q.x,
            y: q.y,
            act_t: q.clock,
            merdusa_x: m.x,
            merdusa_y: m.y,
            merdusa_t: m.clock,
            head_x: h.x,
            head_y: h.y,
            head_t: h.clock,
            body_x: h.body_x,
            body_y: h.body_y,
            seahorse_x: g.sea.x,
            seahorse_y: g.sea.y,
            seahorse_t: g.sea.t,
            turtle_x: g.turtle.x,
            turtle_y: g.turtle.y,
            turtle_t: g.turtle.t,
            coral_scroll: h.scroll,
            queen_pt: q.pt,
            turtle_wait: g.turtle.wait,
            body_t: h.body_t,
            plane_x: g.rig.plane.motor.x,
            plane_y: g.rig.plane.motor.y,
            plane_rot: g.rig.plane.rotation,
            stone: g.stone.left,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            psfx: g.rig.psfx,
            difficulty: g.difficulty,
            stage: g.stage,
            queen_act: q.act,
            fish: if q.act == queen::FISH { q.fish + 1 } else { 0 },
            merdusa_act: m.act,
            head_act: h.act,
            head_attack: h.attack,
            body_on: g.body_box().is_some(),
            seahorse_st: g.sea.st,
            spray_on: g.sea.spray != 0,
            turtle_st: g.turtle.st,
            turtle_shooting: g.turtle.shooting,
            zapping: g.zapping(),
            plane_hidden: state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played,
            plane_shrunk: g.rig.plane.shrunk(),
            plane_anim: g.rig.plane.anim.state,
            dead: g.life.dead,
            n_pieces: 0,
            queen_phase: q.phase,
            _pad: [0; 1],
            pieces: [MermaidPiece::default(); MAX_PIECES],
        };
        v.fill(g);
        v
    }

    fn push(&mut self, p: MermaidPiece) {
        if (self.n_pieces as usize) < MAX_PIECES {
            self.pieces[self.n_pieces as usize] = p;
            self.n_pieces += 1;
        }
    }

    fn fill(&mut self, g: &MermaidState) {
        let piece = |kind: u8, x: f32, y: f32, hw: f32, hh: f32| MermaidPiece {
            x,
            y,
            half_w: hw,
            half_h: hh,
            kind,
            ..MermaidPiece::default()
        };
        for (i, e) in g.eels.iter().enumerate().filter(|(_, e)| e.up()) {
            let (x, y) = g.eel_at(i);
            let mut p = piece(P_EEL, x + EEL_BOX.0, y + EEL_BOX.1, EEL_BOX.2, EEL_BOX.3);
            (p.t, p.flash, p.variant) = (e.t, e.flash > 0.0, e.st | ((i as u8) << 4));
            self.push(p);
        }
        for m in g.puffs.active().iter().filter(|m| m.alive && m.t > 0.0) {
            let mut p = piece(P_PUFF, m.x + 2.0, m.y - 5.0, critters::PUFF_R, critters::PUFF_R);
            (p.t, p.pink, p.flash, p.variant) = (m.t, m.tag == critters::PINK, m.flash > 0.0, m.tag);
            if m.hp < 0.0 {
                // `y0` acumula 300 por segundo desde que revento
                (p.t, p.variant) = (m.y0 / 300.0, p.variant | PUFF_DYING);
            }
            self.push(p);
        }
        for s in g.shots.active().iter().filter(|s| s.kind != 0) {
            let (x, y, hw, hh) = match shape(s) {
                Probe::Circle(x, y, r) => (x, y, r, r),
                Probe::Box(x, y, w, h) | Probe::Obb(x, y, w, h, _) => (x, y, w, h),
            };
            let mut p = piece(s.tag, x, y, hw, hh);
            (p.vx, p.vy, p.t, p.pink) = (s.vx, s.vy, s.t, s.kind == 2);
            if matches!(Kind::from_tag(s.tag), Kind::Yell | Kind::Spread | Kind::Fish | Kind::Dot) {
                p.variant = s.r as u8;
            }
            // la bala de cañon guarda la altura en vx: su velocidad real es vertical
            if s.tag == Kind::Cannon as u8 {
                (p.vx, p.vy) = (0.0, s.vy - 2000.0 * s.t);
            }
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
