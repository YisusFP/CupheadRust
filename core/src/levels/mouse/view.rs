//! Lo que hace falta para dibujar un cuadro de Werner, sin tocar la simulacion: que clip corre cada Animator y desde
//! cuando. `shared/render_mouse*.h` elige los dibujos y el orden.
//!
//! `MouseView` es `#[repr(C)]`, `Copy` y sin punteros. Los relojes van en cuadros de 60 Hz; `u16::MAX` = no pasa.
use super::boxes::flame_root;
use super::broken::FlameStep;
use super::can::CAN_Y;
use super::claw::PawClip;
use super::clips::{can_clip, intro_clock, rat_clip, top_clip};
use super::sheet::Sheet;
use super::*;

/// Sierras + fantasmas + resortes + cherries + bolas + tablas + efectos.
pub const MAX_SPRITES: usize = 12 + ghosts::MAX_GHOSTS + 2 + N_CHERRIES + N_SHOTS + N_DEBRIS + fx::N_FX;

/// Que es cada dibujo suelto (`MouseSprite::kind`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum SpriteKind {
    #[default]
    None,
    /// `variant` = casilla (0..5 izquierda, 6..11 derecha); `state` 1 atacando, 2 echandose atras.
    Saw,
    /// `state` = `GhostClip`; `variant` 1 en espejo.
    Ghost,
    /// `state` = `SpringClip`.
    Spring,
    /// `state` 1 bomba, 2 revienta, 3 fuego (`variant` 1 hacia la derecha).
    Cherry,
    /// `variant`: 0 tuerca con perno, 1 tuerca, 2 chicle (rosa), 3 tapa, 4 moneda.
    CatapultBall,
    /// `variant` 1 rosa; `state` 1 = mitad.
    GhostBall,
    /// `variant` = cual de las tres.
    Debris,
    /// `state` = `FxKind`.
    Fx,
}

/// Clip del Animator de un fantasma.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum GhostClip {
    Intro,
    IdleA,
    IdleB,
    AttackStart,
    AttackLoop,
    Fire,
    Death,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct MouseSprite {
    /// Transform del objeto.
    pub x: f32,
    pub y: f32,
    /// Giro en grados.
    pub angle: f32,
    /// Cuadros en su clip.
    pub t: u16,
    pub kind: SpriteKind,
    pub state: u8,
    pub variant: u8,
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
    pub(super) _pad: u8,
}

/// Capa `CAN_LAYER` de la lata (con ella van la tapa de atras, la sombra, el puno y la explosion).
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum CanClip {
    /// Con el raton asomado durante la presentacion.
    Up,
    Drop,
    Idle,
    Move,
    Dash,
    DashLoop,
    DashEnd,
    Explode,
}

/// Capa `MOUSE_LAYER`: lo que sale por la boca de la lata.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum TopClip {
    Nothing,
    IntroStart,
    Intro,
    CannonStart,
    CannonIdle,
    CannonShoot,
    CannonEnd,
    CatapultIdle,
    CatapultPump,
    CatapultLoop,
    CatapultShoot,
}

/// El raton de la lata rota.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum RatClip {
    /// Abajo, mirando a camara.
    Down,
    UpStart,
    UpLoop,
    UpEnd,
    Up,
    DownStart,
    DownLoop,
    DownEnd,
    Dying,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct MouseView {
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Fracciones de vida en que cambia de fase (0 = no hay).
    pub thresholds: [f32; 2],
    /// Transform de la lata, su `scale.x` (1 mira a la izquierda) y cuanto baja la catapulta.
    pub can_x: f32,
    pub can_y: f32,
    pub can_scale: f32,
    pub catapult_y: f32,
    /// Lata rota: carrito, `scale.x`, altura del raton, bocas de las llamas y su tamano.
    pub broken_x: f32,
    pub broken_scale: f32,
    pub rat_y: f32,
    pub flame_x: [f32; 2],
    pub flame_y: [f32; 2],
    pub flame_scale: f32,
    /// Cabeza del gato dentro de `HeadRoot` (cuyo `scale.x` es `head_flip`).
    pub head_x: f32,
    pub head_y: f32,
    pub head_angle: f32,
    pub head_flip: f32,
    /// Raiz de la zarpa, mirando como la izquierda.
    pub paw_x: f32,
    pub peek_angle: f32,
    pub can_t: u16,
    pub top_t: u16,
    pub scissor_t: u16,
    pub rat_t: u16,
    pub flame_t: u16,
    /// Desde que empieza el gato, y desde que aparece (`Intro_Start`).
    pub cat_t: u16,
    pub head_t: u16,
    pub paw_t: u16,
    pub tail_t: u16,
    pub hop_t: u16,
    pub shelf_t: u16,
    pub peek_t: u16,
    /// Cuadros desde el K.O.
    pub ko_t: u16,
    /// Reloj corrido de la pelea, para los clips en bucle.
    pub clock: u16,
    pub difficulty: u8,
    /// `Stage`: 0 lata, 1 revienta, 2 lata rota, 3 la van a comer, 4 gato.
    pub stage: u8,
    pub dead: bool,
    pub can_clip: CanClip,
    pub top_clip: TopClip,
    /// Dibujo de las ruedas, o 255 si la lata las trae pintadas.
    pub wheel: u8,
    pub scissor_up: bool,
    /// El carrito ya no se mueve.
    pub parked: bool,
    pub rat_clip: RatClip,
    pub flame_step: FlameStep,
    pub head_clip: cat::HeadClip,
    pub blinking: bool,
    pub paw_clip: PawClip,
    pub paw_left: bool,
    /// 0 derecha, 1 pasa a la izquierda, 2 izquierda, 3 pasa a la derecha.
    pub tail: u8,
    /// Bit 0 por la derecha, bit 1 en la fase 2.
    pub peek_side: u8,
    pub n_sprites: u8,
    pub _pad: [u8; 3],
    pub sprites: [MouseSprite; MAX_SPRITES],
}

const _: () = assert!(core::mem::size_of::<MouseSprite>() == 20);
const _: () = assert!(core::mem::size_of::<MouseView>() == 140 + 20 * MAX_SPRITES);

impl MouseView {
    pub fn of(state: &GameState) -> MouseView {
        let g = game_ref(state);
        let p = g.props();
        let intro = intro_clock(state, g.clock);
        let (can_clip, can_t) = can_clip(g, intro);
        let (top_clip, top_t, catapult_y) = top_clip(g, intro);
        let (rat_clip, rat_t) = rat_clip(g);
        let b = &g.broken;
        let roots = [0, 1].map(|side| flame_root(side, b.scale));
        let rat_y = b.mouse_y();
        // caido el gato la cabeza vuelve a su sitio de golpe
        let rest = cat::HeadPose { clip: cat::HeadClip::Scripted, t: 0, flip: 1.0, x: 14.0, y: 70.0, angle: 0.0 };
        let head = g.cat.head(p).filter(|_| !g.life.dead).unwrap_or(rest);
        let (paw_clip, paw_t) = g.cat.paw.clip();
        let sheet = Sheet::of(g);
        MouseView {
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            thresholds: [g.life.thresholds[0], g.life.thresholds[1]],
            can_x: g.can.x,
            can_y: CAN_Y,
            can_scale: g.can.scale,
            catapult_y,
            broken_x: b.x,
            broken_scale: b.scale,
            rat_y,
            flame_x: roots.map(|r| b.x + r.0),
            flame_y: roots.map(|r| rat_y + r.1),
            flame_scale: b.flame.scale,
            head_x: head.x,
            head_y: head.y,
            head_angle: head.angle,
            head_flip: head.flip,
            paw_x: g.cat.paw.reach(),
            peek_angle: g.scenery.peek_angle,
            can_t,
            top_t,
            scissor_t: b.t.max(0) as u16,
            rat_t,
            flame_t: b.flame.t,
            cat_t: g.cat.t,
            head_t: head.t,
            paw_t,
            tail_t: g.scenery.tail_t,
            hop_t: g.scenery.hop,
            shelf_t: g.scenery.shelf,
            peek_t: g.scenery.peek,
            ko_t: g.ko_t,
            clock: g.clock,
            difficulty: g.difficulty,
            stage: g.stage as u8,
            dead: g.life.dead,
            can_clip,
            top_clip,
            wheel: if can_clip == CanClip::Move { g.can.wheel } else { u8::MAX },
            scissor_up: b.up,
            parked: b.parked,
            rat_clip,
            flame_step: b.flame.step,
            head_clip: head.clip,
            blinking: g.cat.blinking,
            paw_clip,
            paw_left: g.cat.paw.left,
            tail: g.scenery.tail,
            peek_side: g.scenery.peek_side,
            n_sprites: sheet.n as u8,
            _pad: [0; 3],
            sprites: sheet.sprites,
        }
    }
}
