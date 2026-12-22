//! Lo que hace falta para dibujar un cuadro de Wally, sin tocar la simulacion.
//!
//! `WallyView` es `#[repr(C)]`, `Copy` y sin punteros (igual en PC y PSP). Las posiciones son las del `transform` de
//! Unity, que es el pivote de cada sprite.
use super::fx::N_FX;
use super::*;
use crate::plane::view::PlaneView;

/// Proyectiles enemigos + pajaritos + huevos en orbita + efectos.
pub const MAX_PIECES: usize = N_SHOTS + N_FLOCK + 6 + N_FX;

/// `WallyPiece::kind`: 1..=14 son `shots::Kind`, 40.. son `fx::FxKind` y estos.
pub const P_BIRD: u8 = 32;
pub const P_ORBIT_EGG: u8 = 33;
/// Huevo de la orbita rompiendose al morir el hijo.
pub const P_ORBIT_POP: u8 = 34;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct WallyPiece {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    /// Segundos desde que aparecio.
    pub t: f32,
    pub kind: u8,
    /// Numero fijo de la pieza, para elegir dibujo o giro (`Variant` y `Rand.Bool` de Unity).
    pub look: u8,
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct WallyView {
    /// El cuco (casa o camilla) y el reloj de su clip.
    pub x: f32,
    pub y: f32,
    pub clip_t: f32,
    /// Enfermeras (izquierda, derecha): reloj de su clip y cuanto suben con la camilla.
    pub nurse_t: [f32; 2],
    pub nurse_lift: f32,
    /// Sprite del hijo, ya con su balanceo.
    pub son_x: f32,
    pub son_y: f32,
    pub son_clip_t: f32,
    pub heart_x: f32,
    pub heart_y: f32,
    pub heart_scale: f32,
    /// Segundos que lleva fuera el corazon y desde que abrio la boca (< 0 = cerrada).
    pub heart_t: f32,
    pub mouth_t: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    pub difficulty: u8,
    /// Indice del estado de `LevelProperties` en esta dificultad.
    pub stage: u8,
    /// 0 casa, 1 muriendo, 2 fuera, 3 volviendo, 4 camilla.
    pub form: u8,
    /// `anim::Clip`.
    pub clip: u8,
    /// Bit 0 y 1: la enfermera izquierda y la derecha estan lanzando.
    pub nurse_throws: u8,
    /// 0 sin hijo, 1 peleando, 2 muriendo, 3 yendose.
    pub son: u8,
    /// `son::FLY`, `TURN`, `SHOOT` o `DIE`.
    pub son_clip: u8,
    pub son_faces_right: bool,
    pub heart_on: bool,
    pub heart_faces_right: bool,
    pub dead: bool,
    pub n_pieces: u8,
    pub plane: PlaneView,
    pub pieces: [WallyPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<WallyPiece>() == 24);
const _: () = assert!(core::mem::size_of::<WallyView>() == 80 + core::mem::size_of::<PlaneView>() + 24 * MAX_PIECES);

impl WallyView {
    pub fn of(state: &GameState) -> WallyView {
        let g = game_ref(state);
        let plane_waits = state.intro_state == INTRO_STATE_BATTLE && !g.rig.intro_played;
        let [left, right] = g.bed.nurses;
        let mut v = WallyView {
            x: g.x,
            y: g.y,
            clip_t: g.anim.t,
            nurse_t: [left.t, right.t],
            nurse_lift: g.anim.nurse_lift(),
            son_x: g.son.x,
            son_y: g.son.y + g.son.bob(),
            son_clip_t: g.son.clip_t,
            heart_x: g.heart.x,
            heart_y: g.heart.y,
            heart_scale: g.heart.scale,
            heart_t: g.heart.t,
            mouth_t: g.heart.mouth_t,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            difficulty: g.difficulty,
            stage: g.stage,
            form: g.form,
            clip: g.anim.clip as u8,
            nurse_throws: u8::from(left.attacking) | u8::from(right.attacking) << 1,
            son: g.son.st,
            son_clip: g.son.clip,
            son_faces_right: g.son.dir < 0.0,
            heart_on: g.heart.on,
            heart_faces_right: g.heart.face_right,
            dead: g.life.dead,
            n_pieces: 0,
            plane: PlaneView::of(&g.rig, plane_waits),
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
        let still = |kind: u8, x: f32, y: f32, t: f32| WallyPiece { x, y, t, kind, ..WallyPiece::default() };
        for b in g.birds.active().iter().filter(|b| b.alive) {
            let pink = b.tag == flock::PINK;
            self.push(WallyPiece { pink, flash: b.flash > 0.0, ..still(P_BIRD, b.x, b.y, b.t) });
        }
        let (kind, t) = if g.son.fighting() { (P_ORBIT_EGG, g.son.t) } else { (P_ORBIT_POP, g.son.t) };
        for (i, (x, y)) in g.son_eggs().into_iter().flatten().enumerate() {
            self.push(WallyPiece { look: i as u8, ..still(kind, x, y, t) });
        }
        for s in g.shots.active().iter().filter(|s| s.kind != 0) {
            let (vx, vy, look, pink) = (s.vx, s.vy, s.bounces, s.kind == 2);
            self.push(WallyPiece { vx, vy, look, pink, ..still(s.tag, s.x, s.y, s.t) });
        }
        for f in g.fx.active() {
            self.push(still(f.kind as u8, f.x, f.y, f.t));
        }
    }
}
