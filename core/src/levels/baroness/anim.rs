//! Los `Animator` de la Baronesa: que clip corre en cada parte y cuanto lleva. El dibujo solo los lee.
//!
//! El orden de cada enum es el de `ffi_core.h`. Las duraciones salen de los clips (24 por segundo) y los cortes, de
//! las trazas de Steam (`_boss.csv`, filas `A`).
use super::head::Pose;
use super::*;

/// Un cuadro de clip y uno de juego, en segundos.
pub const CLIP_FRAME: f32 = 1.0 / 24.0;
const F: f32 = 1.0 / 60.0;

/// Un clip y los segundos que lleva. `out`, solo del minijefe en turno: chicles, 1 mientras escupe; waffle, cuadros que
/// llevan fuera los trozos en diagonal y los rectos (0 = dentro); la Baronesa, 1 mientras esta asomada.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Track {
    pub t: f32,
    pub clip: u8,
    pub out: [u8; 2],
}

fn track<C: Into<u8>>(clip: C, t: f32) -> Track {
    Track { t, clip: clip.into(), out: [0; 2] }
}

macro_rules! clips {
    ($(#[$doc:meta])* $name:ident { $($v:ident),+ }) => {
        $(#[$doc])*
        #[repr(u8)]
        #[derive(Clone, Copy, Debug, PartialEq, Eq)]
        pub enum $name { $($v),+ }
        impl From<$name> for u8 {
            fn from(c: $name) -> u8 {
                c as u8
            }
        }
    };
}

clips!(
    /// Capa base de `animator_level_baroness_castle`.
    CastleClip { Idle, Open, OpenLoop, Close, Tr4, Tr5, Tr6, Tr7, Tr8, Tr9, Tr10, Tr11, Chase, Toss, Death, EasyDeath }
);
clips!(
    /// `BaronessPhase1`: la Baronesa en la torre.
    LadyClip {
        Hidden,
        IntroStart,
        Intro,
        PopUp,
        Idle,
        Shoot,
        Leave,
        MadStart,
        MadLoop,
        MadEnd,
        ToIdle1,
        ToIdle2,
        Grab,
        Pull,
        Break,
        Dead
    }
);
clips!(
    /// Capa de la boca al perseguir; `None` deja la dentadura del clip base.
    MouthClip { None, Open, Close }
);
clips!(
    /// `anim_level_baroness_gumball`: cuerpo y tapa.
    GumClip { RunStart, RunMid, Run, RunEnd, Turn, OpenTrans, OpenStart, Open, OpenEnd, CloseTrans, TurnOpen }
);
clips!(
    /// El waffle: aletea, se da la vuelta, se encoge, sale en trozos y se recompone.
    WaffleClip { Flap, Turn, Tuck, Apart, Return }
);

/// `baroness_intro` empieza 2.88 s antes de que corra la pelea (Steam: en el cuadro 0 va al 99 %).
const INTRO_LEAD: f32 = 173.0 * F;
/// `intro_cr`: el castillo se abre 2 s despues de empezar la presentacion.
const INTRO_OPEN: f32 = 2.0;
const INTRO_LEN: f32 = 70.0 * CLIP_FRAME;
const OPEN_LEN: f32 = 10.0 * CLIP_FRAME;
/// Rabieta: `mad_start` (13 cuadros), bucle hasta 4 `PopUpCounter` y `mad_end`. 141 cuadros en Steam.
const MAD_LOOP_AT: f32 = 33.0 * F;
const MAD_END_AT: f32 = 109.0 * F;
const MAD_LEN: f32 = 141.0 * F;
/// La rabieta empieza cuando acaba `Castle_Open` (212544 f1275 -> f1302).
const MAD_AT: f32 = 27.0 * F;

/// Transformacion, en cuadros de juego desde `baroness_to_idle_1` (212544, 212818 y 213136 coinciden, sin contar los 11
/// cuadros de la pausa del parry que hay en las tres).
const TO_IDLE_2: f32 = 35.0 * F;
const GRAB_AT: f32 = 125.0 * F;
const PULL_AT: f32 = 140.0 * F;
const BREAK_AT: f32 = 155.0 * F;
const BREAK_END: f32 = 175.0 * F;
/// El baston sale con `OnCandyCaneExit`, al acabar `transition_2`: `transition_3_top`, 12 cuadros.
const CANE_END: f32 = BREAK_AT + 12.0 * CLIP_FRAME;
/// Donde empieza cada clip del castillo, de `Tr4` a `Tr11`, y donde empieza la persecucion.
const CASTLE_AT: [f32; 9] =
    [176.0 * F, 179.0 * F, 197.0 * F, 255.0 * F, 258.0 * F, 291.0 * F, 293.0 * F, 346.0 * F, 358.0 * F];
/// Lo que dura `chase_intro_cr`.
pub const CHASE_INTRO_SECS: f32 = CASTLE_AT[8];

/// `castle_head_toss`: dos vueltas del bucle.
pub const TOSS_LEN: f32 = 42.0 * CLIP_FRAME;
/// `castle_phase_2_arms`: 23 cuadros; `PauseScroll` en el 7 y en el 11. Steam lo aplica un cuadro antes que nuestro reloj
/// (212544 f4255 -> f4264 y 213136 f5185, 270 cuadros quieto en el suelo).
const ARMS_LOOP: f32 = 23.0 * CLIP_FRAME;
const PAUSE_AT: f32 = 7.0 * CLIP_FRAME - F;
const PAUSE_LEN: f32 = 4.0 * CLIP_FRAME;

/// Segundos que el escenario lleva corriendo: se detiene un momento en cada paso de los brazos.
pub fn scroll_secs(t: f32) -> f32 {
    let laps = floorf(t / ARMS_LOOP);
    t - laps * PAUSE_LEN - (t - laps * ARMS_LOOP - PAUSE_AT).clamp(0.0, PAUSE_LEN)
}

/// Entre los dos `PauseScroll` de cada paso: ni el escenario ni el suelo arrastran.
pub fn scroll_paused(t: f32) -> bool {
    (PAUSE_AT..PAUSE_AT + PAUSE_LEN).contains(&(t - floorf(t / ARMS_LOOP) * ARMS_LOOP))
}

/// Un `Animator` que mira a un lado: repite su bucle y, al terminar una vuelta, se da la vuelta si hace falta.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Facing {
    pub t: f32,
    /// 1 como el sprite (mira a la izquierda), -1 espejado.
    pub face: f32,
    pub turning: bool,
    flipped: bool,
}

impl Default for Facing {
    fn default() -> Self {
        Facing { t: 0.0, face: 1.0, turning: false, flipped: false }
    }
}

impl Facing {
    /// `lap`, `turn` y `flip_at`: segundos del bucle, del giro y del evento que espeja el sprite.
    pub fn step(&mut self, want: f32, (lap, turn, flip_at): (f32, f32, f32), dt: f32) {
        let before = self.t;
        self.t += dt;
        if self.turning {
            if !self.flipped && self.t >= flip_at {
                (self.face, self.flipped) = (-self.face, true);
            }
            if self.t >= turn {
                (self.turning, self.t) = (false, 0.0);
            }
        } else if want != self.face && floorf(self.t / lap) > floorf(before / lap) {
            (self.turning, self.flipped, self.t) = (true, false, 0.0);
        }
    }
}

/// Segundos de cada clip del gumball, en el orden de [`GumClip`].
const GUM_SECS: [f32; 11] = [
    CLIP_FRAME,
    3.0 * CLIP_FRAME,
    2.0 * CLIP_FRAME,
    5.0 * CLIP_FRAME,
    10.0 * CLIP_FRAME,
    3.0 * CLIP_FRAME,
    4.0 * CLIP_FRAME,
    2.0 * CLIP_FRAME,
    5.0 * CLIP_FRAME,
    9.0 * CLIP_FRAME,
    10.0 * CLIP_FRAME,
];
/// Evento `Switch` de `turn_body`.
const GUM_SWITCH: f32 = 9.0 * CLIP_FRAME;

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct GumAnim {
    pub clip: GumClip,
    pub t: f32,
    pub face: f32,
    /// 0 sin pedir, 1 pedido, 2 ya hecho en este cruce.
    turn: u8,
    switched: bool,
}

impl Default for GumAnim {
    fn default() -> Self {
        GumAnim { clip: GumClip::RunStart, t: 0.0, face: 1.0, turn: 0, switched: true }
    }
}

impl GumAnim {
    /// `open`: el bool `Open`; `far`: ya paso el 80 % del cruce (`Turn`).
    pub fn step(&mut self, open: bool, far: bool, dt: f32) {
        use GumClip as G;
        self.turn = match (far, self.turn) {
            (false, _) => 0,
            (true, 0) => 1,
            (true, t) => t,
        };
        self.t += dt;
        if matches!(self.clip, G::Turn | G::TurnOpen) && !self.switched && self.t >= GUM_SWITCH {
            (self.face, self.switched) = (-self.face, true);
        }
        // `Run_Body_Start` pasa a `Run_Open_Trans` sin esperar a que acabe (212544 f2967 -> f2968)
        let cut = open && self.clip == G::RunStart;
        let len = if cut { self.t } else { GUM_SECS[self.clip as usize] };
        if self.t < len - 1e-4 {
            return;
        }
        self.t = (self.t - len).max(0.0);
        let turn = self.turn == 1;
        self.clip = match self.clip {
            G::RunStart if open => G::OpenTrans,
            G::RunStart => G::RunMid,
            G::RunMid | G::Turn => G::Run,
            G::Run if turn => G::Turn,
            G::Run => G::RunEnd,
            G::RunEnd | G::CloseTrans => G::RunStart,
            G::OpenTrans => G::OpenStart,
            G::OpenStart | G::TurnOpen => G::Open,
            G::Open if turn => G::TurnOpen,
            G::Open => G::OpenEnd,
            G::OpenEnd if open => G::OpenStart,
            G::OpenEnd => G::CloseTrans,
        };
        if matches!(self.clip, G::Turn | G::TurnOpen) {
            (self.turn, self.switched) = (2, false);
        }
    }
}

impl BaronessState {
    /// Segundos desde que empezo `baroness_intro`.
    fn intro_t(&self, clock: f32) -> f32 {
        clock + INTRO_LEAD
    }

    /// El clip del castillo. `clock`: segundos de pelea (negativo en las tarjetas).
    pub(super) fn castle_track(&self, clock: f32) -> Track {
        use CastleClip as C;
        if self.life.dead {
            let clip = if self.props().chase { C::Death } else { C::EasyDeath };
            return track(clip, self.ko_t);
        }
        match self.stage {
            Stage::Castle => self.gate_track(clock),
            Stage::LastStand => track(C::Idle, clock.max(0.0)),
            Stage::ChaseIntro => {
                let u = self.chase.t;
                if u < CASTLE_AT[0] {
                    return track(C::Idle, clock.max(0.0));
                }
                const CLIPS: [C; 8] = [C::Tr4, C::Tr5, C::Tr6, C::Tr7, C::Tr8, C::Tr9, C::Tr10, C::Tr11];
                let i = (0..8).rev().find(|&i| u >= CASTLE_AT[i]).unwrap_or(0);
                track(CLIPS[i], u - CASTLE_AT[i])
            }
            Stage::Chase => match self.chase.tossing() {
                Some(t) => track(C::Toss, t),
                None => track(C::Chase, self.chase.t),
            },
        }
    }

    /// La puerta mientras salen los minijefes.
    fn gate_track(&self, clock: f32) -> Track {
        use CastleClip as C;
        let c = &self.castle;
        let opening = |t: f32| {
            if t < OPEN_LEN { track(C::Open, t) } else { track(C::OpenLoop, t - OPEN_LEN) }
        };
        match c.gate {
            castle::Gate::Out => track(C::OpenLoop, c.t),
            castle::Gate::Closing => track(C::Close, c.t),
            // la primera vez la abre `intro_cr` y se queda abierta
            _ if c.released == 0 => match self.intro_t(clock) - INTRO_OPEN {
                t if t < 0.0 => track(C::Idle, clock.max(0.0)),
                t => opening(t),
            },
            castle::Gate::Opening => opening(c.t),
            _ => track(C::Idle, c.t),
        }
    }

    /// La Baronesa de la torre.
    pub(super) fn lady_track(&self, clock: f32) -> Track {
        use LadyClip as L;
        let hidden = track(L::Hidden, 0.0);
        if self.life.dead {
            return if self.props().chase { hidden } else { track(L::Dead, self.ko_t) };
        }
        let b = &self.baroness;
        let popped = match b.pose {
            Pose::Popping => Some(track(L::PopUp, b.t)),
            Pose::Ready if b.shooting => Some(track(L::Shoot, b.t)),
            Pose::Ready => Some(track(L::Idle, b.t)),
            Pose::Leaving => Some(track(L::Leave, b.t)),
            _ => None,
        };
        if let Some(t) = popped {
            return t;
        }
        match self.stage {
            Stage::Castle => self.tower_track(clock),
            Stage::ChaseIntro => match self.chase.t {
                u if !(0.0..BREAK_END).contains(&u) => hidden,
                u if u < TO_IDLE_2 => track(L::ToIdle1, u),
                u if u < GRAB_AT => track(L::ToIdle2, u - TO_IDLE_2),
                u if u < PULL_AT => track(L::Grab, u - GRAB_AT),
                u if u < BREAK_AT => track(L::Pull, u - PULL_AT),
                u => track(L::Break, u - BREAK_AT),
            },
            _ => hidden,
        }
    }

    /// Escondida entre minijefes: la presentacion y la rabieta al abrir la puerta.
    fn tower_track(&self, clock: f32) -> Track {
        use LadyClip as L;
        let c = &self.castle;
        if c.released == 0 {
            return match self.intro_t(clock) {
                t if t < 0.0 => track(L::IntroStart, 0.0),
                t if t < INTRO_LEN => track(L::Intro, t),
                _ => track(L::Hidden, 0.0),
            };
        }
        let u = match c.gate {
            castle::Gate::Opening => c.t - MAD_AT,
            _ => -1.0,
        };
        match u {
            u if !(0.0..MAD_LEN).contains(&u) => track(L::Hidden, 0.0),
            u if u < MAD_LOOP_AT => track(L::MadStart, u),
            u if u < MAD_END_AT => track(L::MadLoop, u - MAD_LOOP_AT),
            u => track(L::MadEnd, u - MAD_END_AT),
        }
    }

    /// Segundos del baston que sale volando en la transformacion, o -1.
    pub(super) fn cane(&self) -> f32 {
        let u = self.chase.t - BREAK_AT;
        let on = self.stage == Stage::ChaseIntro && (0.0..CANE_END - BREAK_AT).contains(&u);
        if on { u } else { -1.0 }
    }

    /// Clip y reloj del minijefe en turno. El significado del numero depende de cual sea.
    pub(super) fn boss_track(&self) -> Track {
        match &self.boss {
            Mini::None => Track::default(),
            Mini::Gumball(m) => Track { out: [m.on as u8, 0], ..track(m.anim.clip, m.anim.t) },
            Mini::Waffle(m) => {
                let p = &self.props().waffle;
                let (clip, t) = m.anim(p);
                Track { out: m.away(p), ..track(clip, t) }
            }
            Mini::Candy(m) => track(0u8, m.t),
            Mini::Cupcake(m) => track(m.mode as u8, m.t),
            Mini::Jaw(m) => track(m.body.turning as u8, m.body.t),
        }
    }

    /// 1 como el sprite, -1 espejado.
    pub(super) fn boss_face(&self) -> f32 {
        match &self.boss {
            Mini::Gumball(m) => m.anim.face,
            Mini::Waffle(m) => m.face,
            Mini::Cupcake(m) => m.scale(),
            Mini::Jaw(m) => m.body.face,
            _ => 1.0,
        }
    }
}
