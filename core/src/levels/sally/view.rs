//! `SallyView`: lo que la plataforma necesita para dibujar un cuadro (sin punteros).
use super::house::{CLOSED, WINDOWS};
use super::shots;
use super::stage::Act;
use super::*;

/// `Intro_Ph1`: `Idle` lleva 0.335 s cuando empieza la pelea en las trazas; el telon sube 0.2 s despues que el.
const INTRO_LEN: f32 = 1.1667;
const INTRO_AT: f32 = INTRO_CARD_START + INTRO_READY_LEN - 0.335 - INTRO_LEN;
const CLIP_WAIT: u8 = 20;
const CLIP_INTRO: u8 = 21;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None,
    Fan,
    Heart,
    Mouse,
    Bottle,
    Ruler,
    Bolt,
    Rose,
    Meteor,
    Star,
    Wave,
    Cherub,
    FireWheel,
    Umbrella,
    /// Ventana abierta: `state` = 1 bebe, 2 bebe nina, 3 monja, 4 monja con regla rosa; `warning` = muriendo.
    Window,
    /// Algo que se rompio: `state` = 0 biberon, 1 regla, 2 regla rosa, 3 raton.
    Burst,
    /// Pieza del raton: `state` = 0 resorte, 1 manivela, 2 engrane.
    Debris,
}

const KINDS: [PieceKind; 16] = [
    PieceKind::None,
    PieceKind::Fan,
    PieceKind::Heart,
    PieceKind::Mouse,
    PieceKind::Bottle,
    PieceKind::Ruler,
    PieceKind::Bolt,
    PieceKind::Rose,
    PieceKind::Meteor,
    PieceKind::Star,
    PieceKind::Wave,
    PieceKind::Cherub,
    PieceKind::FireWheel,
    PieceKind::Umbrella,
    PieceKind::Burst,
    PieceKind::Debris,
];

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct SallyPiece {
    /// Posicion del objeto (no del collider) y medio tamano de su caja (0 = sin collider ahora).
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    pub vx: f32,
    pub vy: f32,
    /// Segundos desde que salio (o en el paso actual).
    pub t: f32,
    pub kind: PieceKind,
    pub state: u8,
    pub pink: bool,
    pub warning: bool,
}

const _: () = assert!(core::mem::size_of::<SallyPiece>() == 32);
const MAX: usize = shots::N_SHOTS + 9;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct SallyView {
    /// Sally (actos 1 y 2), mirando a `face` (+1 derecha).
    pub x: f32,
    pub y: f32,
    pub face: f32,
    pub clip_t: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    pub angel_x: f32,
    pub angel_y: f32,
    pub angel_t: f32,
    /// Novio titere (ruta secreta, acto 3).
    pub husband_x: f32,
    pub husband_y: f32,
    /// Novio en la iglesia, querubines, candelabro (-1 = colgado) y telon (segundos que faltan).
    pub groom_x: f32,
    pub cupid_y: [f32; 2],
    pub chandelier_t: f32,
    pub curtain: f32,
    /// Segundos en la fase actual, en el ataque de la diosa y lo que falta al titere (bajo cero = atacando).
    pub stage_t: f32,
    pub attack_t: f32,
    pub husband_wait: f32,
    /// Cuanto ha bajado el letrero del ataque (0 = escondido).
    pub sign_drop: f32,
    /// Segundos desde que sube el telon del acto 1 (bajo cero = cerrado).
    pub opening: f32,
    /// Segundos que lleva el novio en lo que hace y desde que tiembla el candelabro (-1 = quieto).
    pub groom_t: f32,
    pub warn_t: f32,
    /// Vida (0 a 1) en que cambia de fase; 0 = no hay.
    pub thresholds: [f32; 3],
    pub difficulty: u8,
    /// 0 iglesia, 1 casa, 2 diosa, 3 angel final.
    pub stage: u8,
    pub secret: bool,
    pub vulnerable: bool,
    pub dead: bool,
    pub sally_visible: bool,
    /// Indice de animacion de Sally (`sally::anim::CLIPS`).
    pub clip: u8,
    /// 0 sin angel, 1 entrando, 2 peleando, 3 acto final.
    pub angel_phase: u8,
    /// `L`, `M`, `T` o 0.
    pub angel_attack: u8,
    pub husband_on: bool,
    /// Novio de la iglesia: 0 camina a la izquierda, 1 a la derecha, 2 celebra, 3 aplastado, 4 se asusta.
    pub groom: u8,
    /// Sally ya salio de la iglesia (empieza el cambio a la casa o el convento).
    pub moved: bool,
    /// Letra del letrero: `L`, `M` o `T`.
    pub sign: u8,
    pub n_pieces: u16,
    pub pieces: [SallyPiece; MAX],
}

const _: () = assert!(core::mem::size_of::<SallyView>() == 124 + 32 * MAX);

impl SallyView {
    pub fn pieces(&self) -> &[SallyPiece] {
        &self.pieces[..self.n_pieces as usize]
    }

    fn put(&mut self, piece: SallyPiece) {
        if (self.n_pieces as usize) < MAX {
            self.pieces[self.n_pieces as usize] = piece;
            self.n_pieces += 1;
        }
    }

    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let (mut clip, mut clip_t) = g.sally.clip();
        // la entrada corre mientras salen las tarjetas; la pelea empieza con `Idle` ya andando
        let battle = state.intro_state == INTRO_STATE_BATTLE;
        let scene = if battle { state.intro_timer } else { INTRO_CARD_START + INTRO_READY_LEN + g.t };
        if battle && scene < INTRO_AT + INTRO_LEN {
            (clip, clip_t) = if scene < INTRO_AT { (CLIP_WAIT, scene) } else { (CLIP_INTRO, scene - INTRO_AT) };
        }
        let mut v = SallyView {
            x: g.sally.x,
            y: g.sally.y,
            face: g.sally.face,
            clip_t,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            angel_x: g.angel.x,
            angel_y: g.angel.y,
            angel_t: g.angel.t,
            husband_x: g.angel.husband_x,
            husband_y: super::angel::HUSBAND.1,
            groom_x: g.church.groom_x,
            cupid_y: g.church.cupid_y,
            chandelier_t: g.church.chandelier_t,
            curtain: g.church.curtain,
            stage_t: g.stage_t,
            attack_t: g.angel.attack_t,
            husband_wait: g.angel.husband_wait,
            sign_drop: g.angel.sign_drop,
            opening: scene - INTRO_AT - 0.2,
            groom_t: g.church.act_t,
            warn_t: g.church.warn_t,
            thresholds: core::array::from_fn(|i| g.props().thresholds.get(i).copied().unwrap_or(0.0)),
            difficulty: g.difficulty,
            stage: g.stage,
            secret: g.secret,
            vulnerable: !g.life.dead && (g.angel.present() || !g.sally.invincible),
            dead: g.life.dead,
            sally_visible: g.sally.visible(),
            clip,
            angel_phase: g.angel.phase,
            angel_attack: g.angel.attack,
            husband_on: g.angel.husband,
            groom: match () {
                _ if g.church.chandelier_t >= 0.0 => 3,
                _ if g.church.act == Act::Yay => 2,
                _ if g.church.act == Act::OhNo => 4,
                _ => u8::from(g.church.leg_from < 0.0),
            },
            moved: g.church.moved,
            sign: g.angel.sign,
            n_pieces: 0,
            pieces: [SallyPiece::default(); MAX],
        };
        for o in g.shots.active().iter().filter(|o| o.kind != 0) {
            let (half_w, half_h) = shots::part(o).map_or((0.0, 0.0), |b| (b.hw, b.hh));
            let landed = matches!(o.tag, shots::FAN | shots::ROSE) && o.bounces == 1;
            v.put(SallyPiece {
                x: o.x,
                y: o.y,
                half_w,
                half_h,
                // el raton no usa `vx`: ahi va hacia donde salio andando (el dibujo no se voltea al cruzar)
                vx: match o.tag {
                    shots::MOUSE if o.bounces >= 3 => -o.r,
                    shots::MOUSE => o.r,
                    _ => o.vx,
                },
                // en el suelo, abanico y rosa: segundos que les quedan
                vy: if landed { o.ttl } else { o.vy },
                t: o.t,
                kind: KINDS[o.tag as usize],
                state: o.bounces,
                pink: o.kind == 2,
                warning: false,
            });
        }
        for (w, at) in g.house.windows.iter().zip(WINDOWS).filter(|(w, _)| w.kind != CLOSED) {
            v.put(SallyPiece {
                x: at.0,
                y: at.1,
                half_w: if w.open() { 42.95 } else { 0.0 },
                half_h: if w.open() { 37.65 } else { 0.0 },
                t: w.t,
                kind: PieceKind::Window,
                state: w.kind,
                pink: w.kind == super::house::NUN_PINK_RULER,
                warning: w.dead,
                ..SallyPiece::default()
            });
        }
        v
    }
}
