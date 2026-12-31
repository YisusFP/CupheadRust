//! Lo que hace falta para dibujar un cuadro (`robot_view`): sin punteros y de tamano fijo.
use super::super::proj::angle_of;
use super::foes::{BOLT, TWISTY_SHOT};
use super::*;
use crate::plane::view::PlaneView;

/// En Expert las gemas viven 7 s: unas 190 a la vez como mucho.
pub const MAX_PIECES: usize = 200;

/// El suceso aun no ha ocurrido.
pub const NEVER: u32 = u32::MAX;
/// `Heart.heartDamageChangePercentage`, igual en las tres dificultades.
const HEART_BROKEN_PCT: f32 = 35.0;

/// Del centro de la caja de una pared a su `transform`, que es donde va el dibujo.
const BLOCK_ART: (f32, f32) = (10.5, 8.0);

/// `RobotPiece::kind`.
#[allow(dead_code)]
pub const PIECE_NONE: u8 = 0;
pub const PIECE_BOLT: u8 = 1;
pub const PIECE_NUT: u8 = 2;
pub const PIECE_TWISTY_SHOT: u8 = 3;
pub const PIECE_BOMB: u8 = 4;
pub const PIECE_BLAST: u8 = 5;
pub const PIECE_SHOTBOT: u8 = 6;
pub const PIECE_ORB: u8 = 7;
pub const PIECE_ORB_LASER: u8 = 8;
pub const PIECE_GEM: u8 = 9;
pub const PIECE_BLOCK: u8 = 10;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct RobotPiece {
    pub kind: u8,
    /// Bit 0: se puede parrear. Bit 1: `HitFlash` encendido (bombas y shotbots).
    pub pink: u8,
    /// Gemas: 0 azul, 1 roja. Paredes: 0 baja, 1 sube. Orbes: cuadros cerrandose tras el parry.
    pub variant: u8,
    /// Orbes: cuadros abriendose. Gemas, tornillos y tuercas: sorteo propio de cada una, para que no vayan a la vez.
    pub extra: u8,
    pub x: f32,
    pub y: f32,
    pub deg: f32,
    /// Cuadros de vida de la pieza, para su animacion (explosion: cuadros desde que estallo).
    pub age: u32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RobotView {
    pub stage: u8,
    /// Antena: 1 entera, 2 rota pero aun puesta, 0 fuera.
    pub head_alive: u8,
    pub chest_alive: u8,
    pub hatch_alive: u8,
    pub heart_out: u8,
    /// 0 sin brazos, 1 retorcidos, 2 iman.
    pub arms: u8,
    pub laser_warn: u8,
    pub laser_on: u8,
    /// Fase 2: la cabeza esta en pantalla. Fase 3: 2 si se zambulle la pequena, la que aun caia con el robot.
    pub heli_on: u8,
    /// Paso del inventor (`inventor::DIVE`..`REST`).
    pub inventor_step: u8,
    pub gem_color: u8,
    pub n_pieces: u8,
    /// Paso de los brazos (`arms.rs`), ultimo blanco tocado (`hits.rs`) y shotbots que faltan.
    pub arms_step: u8,
    pub target: u8,
    pub wave_left: u8,
    /// El corazon ya esta agrietado (`heartDamageChangePercentage`).
    pub heart_broken: u8,
    /// Cuadros dentro de la etapa, desde el inicio y desde la muerte del jefe (0: vivo).
    pub t: u32,
    pub frame: u32,
    pub dead_t: u32,
    /// Cuadros desde que empezo el aviso o el haz del laser.
    pub laser_t: u32,
    /// Cuadros desde la ultima salva del canon y desde que se rompio cada parte (`NEVER`: aun no).
    pub cannon_t: u32,
    pub head_dead_t: u32,
    pub chest_dead_t: u32,
    pub hatch_dead_t: u32,
    /// Cuadros desde que la escotilla empezo a abrirse y a cerrarse (`NEVER`: no).
    pub hatch_open_t: u32,
    pub hatch_close_t: u32,
    /// Cuadros que faltan para el proximo orbe y el proximo evento de la escotilla.
    pub orb_in: u32,
    pub hatch_in: u32,
    /// Cuadros de `heart_intro`, contando el primero (0: el corazon aun no asoma).
    pub heart_t: u32,
    /// Cuadros dentro del paso actual de los brazos y del Dr. Kahl.
    pub arms_t: u32,
    pub inv_t: u32,
    pub root_x: f32,
    pub head_x: f32,
    pub head_y: f32,
    pub heart_x: f32,
    pub heart_y: f32,
    pub laser_deg: f32,
    pub arms_x: f32,
    pub arms_y: f32,
    /// Cabeza voladora (la pequena de la caida o la de la fase 2) o Dr. Kahl (fase 3).
    pub heli_x: f32,
    pub heli_y: f32,
    pub heli_dir: f32,
    /// Altura de la camara, sin temblor.
    pub cam_y: f32,
    pub plane: PlaneView,
    pub pieces: [RobotPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<RobotPiece>() == 20);
const _: () = assert!(core::mem::size_of::<RobotView>() == 124 + core::mem::size_of::<PlaneView>() + 20 * MAX_PIECES);

impl RobotView {
    fn push(&mut self, kind: u8, pink: bool, variant: u8, extra: u8, (x, y): (f32, f32), deg: f32, age: u32) {
        let n = self.n_pieces as usize;
        // lo que ya salio de la pantalla no ocupa sitio
        if n < MAX_PIECES && x.abs() < 760.0 && y.abs() < 820.0 {
            self.pieces[n] = RobotPiece { kind, pink: pink as u8, variant, extra, x, y, deg, age };
            self.n_pieces += 1;
        }
    }

    /// Enciende el destello de la pieza recien puesta (`from`: cuantas habia antes).
    fn light(&mut self, from: u32, flash: f32) {
        if self.n_pieces as u32 > from && crate::levels::boss::flash_lit(flash) {
            self.pieces[from as usize].pink |= 2;
        }
    }
}

pub(super) fn build(state: &GameState) -> RobotView {
    let g = game_ref(state);
    let plane_waits = state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played;
    let (gi, p) = (&g.giant, g.props());
    let (head_x, head_y, ..) = gi.head_box(g.frame);
    let (heart_x, heart_y, ..) = gi.heart_box();
    let inventor = g.stage == INVENTOR;
    let since = |happened: bool, at: u32| if happened { g.frame - at } else { NEVER };
    let (orb_in, hatch_in) = gi.countdowns();
    let mut v = RobotView {
        stage: g.stage,
        head_alive: gi.antenna_on(g.frame) as u8 * if gi.head_hp > 0.0 { 1 } else { 2 },
        chest_alive: (gi.chest_hp > 0.0) as u8,
        hatch_alive: (gi.hatch_hp > 0.0) as u8,
        heart_out: gi.heart_out() as u8,
        arms: g.arms.kind * (g.arms.step > 0) as u8,
        laser_warn: gi.head.laser_warn as u8,
        laser_on: gi.head.laser_on as u8,
        heli_on: if inventor { 2 * g.heli.small as u8 } else { (g.stage == HELI && g.heli.on()) as u8 },
        inventor_step: g.inv.step,
        gem_color: g.inv.color,
        n_pieces: 0,
        arms_step: g.arms.step,
        target: g.target,
        wave_left: gi.wave_left(),
        heart_broken: (gi.heart_hp * 100.0 <= p.heart_hp * HEART_BROKEN_PCT) as u8,
        t: g.t,
        frame: g.frame,
        dead_t: g.dead_t,
        laser_t: gi.head.laser_age(p),
        cannon_t: since(gi.head.cannon_at > 0, gi.head.cannon_at),
        head_dead_t: since(!gi.antenna_on(g.frame), gi.head.off_at),
        chest_dead_t: since(gi.chest_hp <= 0.0, gi.chest_dead_at),
        hatch_dead_t: since(gi.hatch_hp <= 0.0, gi.hatch_dead_at),
        hatch_open_t: since(gi.hatch_opened_at > 0, gi.hatch_opened_at),
        hatch_close_t: since(gi.hatch_closed_at > 0 && gi.hatch_closed_at <= g.frame, gi.hatch_closed_at.min(g.frame)),
        orb_in,
        hatch_in,
        heart_t: gi.heart_age().map_or(0, |n| n + 1),
        arms_t: g.arms.t,
        inv_t: g.inv.clip_t(),
        root_x: ROOT_X + gi.dx,
        head_x,
        head_y,
        heart_x,
        heart_y,
        laser_deg: gi.head.laser_deg,
        arms_x: g.arms.x,
        arms_y: g.arms.y,
        heli_x: if inventor { g.inv.x } else { g.heli.x },
        heli_y: if inventor { g.inv.y } else { g.heli.y },
        heli_dir: g.heli.dir,
        cam_y: g.cam_y,
        plane: PlaneView::of(&g.rig, plane_waits),
        pieces: [RobotPiece::default(); MAX_PIECES],
    };
    for s in g.shots.active().iter().filter(|s| s.kind != 0) {
        let kind = match s.tag {
            BOLT => PIECE_BOLT,
            TWISTY_SHOT => PIECE_TWISTY_SHOT,
            _ => PIECE_NUT,
        };
        let deg = angle_of(s.vx, s.vy);
        // tornillos y tuercas arrancan en uno de sus cuadros al azar (`bolt_1..5`, `nut_1..4`); las de los brazos, juntas
        let seed = if s.tag == TWISTY_SHOT { 0 } else { (deg as u32 * 37 % 16) as u8 };
        v.push(kind, false, 0, seed, (s.x, s.y), deg, g.t);
    }
    for b in g.bombs.iter().filter(|b| b.age != 0) {
        let (kind, age) = if b.blast > 0 { (PIECE_BLAST, b.blast_age()) } else { (PIECE_BOMB, b.age) };
        let n = v.n_pieces as u32;
        v.push(kind, false, 0, 0, (b.x, b.y), angle_of(b.vx, b.vy), age as u32);
        v.light(n, b.flash);
    }
    for b in g.bots.iter() {
        if let Some(pos) = b.root() {
            let n = v.n_pieces as u32;
            v.push(PIECE_SHOTBOT, false, 0, 0, pos, b.heading(), b.age as u32);
            v.light(n, b.flash);
        }
    }
    for o in g.orbs.iter().filter(|o| o.age != 0) {
        let (opening, closing) = o.slide(p);
        let byte = |n: u32| n.min(255) as u8;
        v.push(PIECE_ORB, o.pink(), byte(closing), byte(opening), (o.x, o.y), 0.0, o.age as u32);
        for l in o.lasers(p).into_iter().flatten() {
            let up = (l.1 < o.y) as u8;
            v.push(PIECE_ORB_LASER, false, up, 0, (l.0, l.1), 0.0, o.laser_age(p));
        }
    }
    for b in g.inv.blocks.iter().filter(|b| b.age != 0) {
        let (x, y) = b.pos(p);
        v.push(PIECE_BLOCK, false, (b.dir < 0) as u8, 0, (x + BLOCK_ART.0, y + BLOCK_ART.1), 0.0, b.age as u32);
    }
    for w in g.inv.waves.iter().filter(|w| w.age != 0) {
        for i in (0..w.count(p)).filter(|i| w.gone & (1 << i) == 0) {
            let (x, y, deg) = w.bullet(p, i);
            let seed = (w.pink as u32 * 7 + i as u32 * 53 + w.deg as u32) as u8;
            v.push(PIECE_GEM, w.pink(i), w.color, seed, (x, y), deg, w.age as u32);
        }
    }
    v
}
