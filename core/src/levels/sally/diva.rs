//! Sally en las fases 1 y 2 (`SallyStagePlayLevelSally.cs`): saltos, patada, rodada con abanico, beso, paraguas y
//! teletransporte, mas la salida y la vuelta entre actos.
//!
//! Los tiempos van en cuadros de 60 Hz medidos en las trazas. Todo ataque arranca en un limite de la animacion de
//! reposo (cada 30 cuadros), estrictamente despues de que venza la pausa anterior.
use super::anim::*;
use super::props::Props;
use super::*;

pub(super) const IDLE: u8 = 0;
pub(super) const TAKEOFF: u8 = 1;
pub(super) const RISE: u8 = 2;
pub(super) const DIVE: u8 = 3;
pub(super) const PREROLL: u8 = 4;
pub(super) const TRANS: u8 = 5;
pub(super) const ROLL: u8 = 6;
pub(super) const FALL: u8 = 7;
pub(super) const LAND: u8 = 8;
pub(super) const KISS: u8 = 9;
pub(super) const UMB_INTRO: u8 = 10;
pub(super) const UMB_START: u8 = 11;
pub(super) const UMB_SPIN: u8 = 12;
pub(super) const UMB_END: u8 = 13;
pub(super) const TP_UMB: u8 = 14;
pub(super) const TP_OUT: u8 = 15;
pub(super) const TP_IN: u8 = 16;
pub(super) const TP_LOOP: u8 = 17;
pub(super) const TP_FALL: u8 = 18;
pub(super) const TP_END: u8 = 19;
pub(super) const EXIT: u8 = 20;
pub(super) const GONE: u8 = 21;
pub(super) const INTRO2: u8 = 22;
pub(super) const DEATH: u8 = 23;
pub(super) const ASCEND: u8 = 24;
pub(super) const DEAD: u8 = 25;

/// Suelo de Sally (`ground.y`) y altura a la que cae tras teletransportarse.
pub const SALLY_FLOOR: f32 = 53.0;
pub(super) const TP_Y: f32 = 180.0;
pub(super) const HIGH: f32 = 860.0;
/// Primer despegue en el cuadro 69 de las trazas (la animacion de reposo ya llevaba 21 cuadros).
const START_IDLE: u16 = 21;
const START_WAIT: u16 = 75;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Sally {
    pub x: f32,
    pub y: f32,
    /// +1 mira a la derecha, -1 a la izquierda.
    pub face: f32,
    pub(super) t: f32,
    pub(super) vx: f32,
    pub(super) vy: f32,
    /// Salto: altura inicial y total; rodada: origen; caida: rapidez en `vy`.
    pub(super) from: (f32, f32),
    pub(super) to: (f32, f32),
    pub(super) shot_at: f32,
    pub(super) frame: u16,
    /// Cuadros que hay que superar en reposo antes del siguiente ataque.
    pub(super) wait: u16,
    pub(super) act: u8,
    pub(super) pattern: u8,
    pub(super) count_i: u8,
    pub(super) type_i: u8,
    pub(super) done: u8,
    pub(super) jump: u8,
    pub(super) offset_i: u8,
    pub(super) fall_i: u8,
    /// Sigue la cadena de saltos en el proximo limite.
    pub(super) chain: bool,
    /// La vida cruzo el umbral: termina lo que hace y sale de escena.
    pub leaving: bool,
    pub invincible: bool,
    pub(super) fired: bool,
    pub(super) tp: bool,
}

impl Sally {
    pub fn new(props: &Props, rng: &mut u32) -> Self {
        let pick = |rng: &mut u32, n: usize| rand_int(rng, 0, n as i32) as u8;
        Sally {
            x: 340.0,
            y: SALLY_FLOOR,
            face: -1.0,
            t: START_IDLE as f32 / 60.0,
            vx: 0.0,
            vy: 0.0,
            from: (0.0, 0.0),
            to: (0.0, 0.0),
            shot_at: 0.0,
            frame: START_IDLE,
            wait: START_WAIT,
            act: IDLE,
            pattern: pick(rng, props.main.len()),
            count_i: pick(rng, props.jumps_main.1.len()),
            type_i: pick(rng, props.jumps_main.0.len()),
            done: 0,
            jump: b'1',
            offset_i: 0,
            fall_i: 0,
            chain: false,
            leaving: false,
            invincible: false,
            fired: false,
            tp: false,
        }
    }

    /// En pantalla (cuenta para la vista).
    pub fn visible(&self) -> bool {
        !matches!(self.act, GONE | DEAD)
    }

    pub(super) fn enter(&mut self, act: u8) {
        self.act = act;
        self.t = 0.0;
        self.frame = 0;
        self.fired = false;
    }

    pub(super) fn idle(&mut self, wait: u16, chain: bool) {
        self.enter(IDLE);
        self.wait = wait;
        self.chain = chain;
    }

    pub fn leave_church(&mut self) {
        self.leaving = true;
        self.invincible = true;
        self.chain = false;
    }

    pub fn die(&mut self) {
        self.invincible = true;
        self.leaving = true;
        self.enter(DEATH);
    }

    pub(super) fn face_to(&mut self, x: f32) {
        self.face = if x > self.x { 1.0 } else { -1.0 };
    }

    /// `(indice en CLIPS, segundos dentro del clip)`.
    pub fn clip(&self) -> (u8, f32) {
        let clip = match self.act {
            IDLE => C_IDLE,
            TAKEOFF => C_TAKEOFF,
            RISE | PREROLL => C_UP,
            DIVE => C_DIVE,
            TRANS => C_ROLL_TRANS,
            ROLL => C_ROLL,
            FALL => C_FALL,
            LAND if self.from.0 > 0.0 => C_LAND_TURN,
            LAND => C_LAND,
            KISS => C_KISS,
            UMB_INTRO | TP_UMB | EXIT => C_UMB_INTRO,
            UMB_START => C_UMB_START,
            UMB_SPIN => C_UMB_SPIN,
            UMB_END => C_UMB_END,
            TP_OUT => C_TP_OUT,
            TP_IN => C_TP_IN,
            TP_LOOP | TP_FALL => C_TP_LOOP,
            TP_END => C_TP_END,
            INTRO2 => C_INTRO2,
            _ => C_GONE,
        };
        (clip, self.t)
    }

    /// Los colliders de este cuadro: cuerpo y, en la patada o girando el paraguas, el hijo `CollsionChild`.
    pub fn boxes(&self) -> [Option<Part>; 2] {
        let hidden = matches!(self.act, GONE | DEATH | ASCEND | DEAD)
            || (self.act == TP_OUT && self.frame >= 22)
            || (self.act == TP_IN && self.frame < 5)
            || (self.act == INTRO2 && self.frame < 3);
        if hidden {
            return [None, None];
        }
        // los colliders se escriben mirando a la izquierda
        let m = -self.face;
        if self.act == DIVE && self.frame >= 6 {
            // la transicion lleva el hijo un poco mas arriba que el bucle
            let (ox, oy) = if self.frame < 8 { (5.2, -73.5) } else { (19.8, -84.2) };
            return [Some(Part::tilted(self.x + ox * m, self.y + oy, -33.7 * m, 40.0, 165.0)), None];
        }
        let (clip, t) = self.clip();
        let body = CLIPS[clip as usize]
            .body(t)
            .map(|(ox, oy, hw, hh)| Part::boxed(HitRole::Both, self.x + ox * m, self.y + oy, hw, hh));
        let brolly =
            (self.act == UMB_SPIN).then(|| Part::boxed(HitRole::Both, self.x - 13.0 * m, self.y + 75.0, 173.33, 21.3));
        [body, brolly]
    }
}
