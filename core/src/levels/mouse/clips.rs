//! Que clip corre cada Animator de la lata y del raton, y desde cuando: se deduce de los relojes de la pelea.
use super::attacks::{Action, CATAPULT_FIRE, CATAPULT_OVER, CATAPULT_PERIOD, DASH_END, DASH_GO};
use super::can::NOT_FIRED;
use super::view::{CanClip, RatClip, TopClip};
use super::*;

/// `OnIntroEvent` llega a los 0.9 s, uno antes de las tarjetas: ahi empieza `Intro`.
const INTRO_AT: f32 = 0.9;
/// `Intro` (125) e `Intro_Down` (7.5).
const INTRO: i16 = 125;
const INTRO_DROP: i16 = 132;

/// Cuadros desde que empezo `Intro` (negativo = aun no).
pub(super) fn intro_clock(state: &GameState, clock: u16) -> i16 {
    let secs = if state.intro_state == INTRO_STATE_BATTLE {
        state.intro_timer
    } else {
        INTRO_CARD_START + INTRO_READY_LEN + clock as f32 * DT
    };
    (((secs - INTRO_AT) * 60.0) as i16).max(if secs < INTRO_AT { -1 } else { 0 })
}

pub(super) fn can_clip(g: &MouseState, intro: i16) -> (CanClip, u16) {
    let c = &g.can;
    match c.action {
        Action::DashStart => (CanClip::Dash, c.t),
        Action::DashRun if c.t < 158 - DASH_GO => (CanClip::Dash, DASH_GO + c.t),
        Action::DashRun => (CanClip::DashLoop, c.t + DASH_GO - 158),
        Action::DashEnd if c.t < DASH_END => (CanClip::DashEnd, c.t),
        Action::Explode => (CanClip::Explode, c.t),
        _ if c.sweep.on => (CanClip::Move, c.sweep.frames),
        _ if intro < INTRO => (CanClip::Up, g.clock),
        _ if intro < INTRO_DROP => (CanClip::Drop, (intro - INTRO) as u16),
        _ => (CanClip::Idle, g.clock),
    }
}

/// `catapult_cr`: 42 cuadros para salir, palanca, disparo (la bomba sale en el 12.5 de `Shoot`) y 42 para guardarse.
fn catapult(t: u16) -> (TopClip, u16, f32) {
    const SLIDE: u16 = 42;
    const DEPTH: f32 = -280.0;
    /// Del disparo hacia atras: `Pump` (22.5) empieza 105 cuadros antes, y sigue `Loop`.
    const PUMP_BEFORE: u16 = 105;
    const PUMP: u16 = 23;
    const SHOOT_BEFORE: u16 = 12;
    const SHOOT: u16 = 25;
    let out = CATAPULT_OVER - 60 - SLIDE;
    if t >= out + SLIDE {
        return (TopClip::Nothing, 0, DEPTH);
    }
    let y = if t < SLIDE {
        DEPTH * (1.0 - Ease::OutSine.apply(t as f32 / SLIDE as f32))
    } else if t >= out {
        DEPTH * Ease::OutSine.apply((t - out) as f32 / SLIDE as f32)
    } else {
        0.0
    };
    for fire in [CATAPULT_FIRE, CATAPULT_FIRE + CATAPULT_PERIOD] {
        let (pump, shoot) = (fire - PUMP_BEFORE, fire - SHOOT_BEFORE);
        if t >= pump && t < shoot + SHOOT {
            return match t {
                t if t < pump + PUMP => (TopClip::CatapultPump, t - pump, y),
                t if t < shoot => (TopClip::CatapultLoop, t - pump - PUMP, y),
                t => (TopClip::CatapultShoot, t - shoot, y),
            };
        }
    }
    (TopClip::CatapultIdle, t, y)
}

pub(super) fn top_clip(g: &MouseState, intro: i16) -> (TopClip, u16, f32) {
    /// `Cannon_Start`, `Cannon_Shoot` y las dos partes que siguen al ultimo cherry.
    const START: u16 = 40;
    const SHOOT: u16 = 15;
    const END_AT: u16 = 65;
    const END: u16 = 40;
    let c = &g.can;
    let (clip, t) = match c.action {
        Action::Catapult { .. } => return catapult(c.t),
        Action::Cherry { .. } if c.fired == NOT_FIRED => {
            if c.t < START {
                (TopClip::CannonStart, c.t)
            } else {
                (TopClip::CannonIdle, c.t - START)
            }
        }
        Action::Cherry { .. } | Action::CherryEnd => match c.fired {
            f if f < SHOOT => (TopClip::CannonShoot, f),
            f if f < END_AT || matches!(c.action, Action::Cherry { .. }) => (TopClip::CannonIdle, f - SHOOT),
            f if f < END_AT + END => (TopClip::CannonEnd, f - END_AT),
            _ => (TopClip::Nothing, 0),
        },
        _ if g.stage != Stage::Can => (TopClip::Nothing, 0),
        _ if intro < 0 => (TopClip::IntroStart, 0),
        _ if intro < INTRO => (TopClip::Intro, intro as u16),
        _ => (TopClip::Nothing, 0),
    };
    (clip, t, 0.0)
}

/// El raton gira la manivela mientras la tijera se mueve y se vuelve a la camara al llegar.
pub(super) fn rat_clip(g: &MouseState) -> (RatClip, u16) {
    let b = &g.broken;
    if g.life.dead || g.stage != Stage::Broken {
        return (RatClip::Dying, g.clock);
    }
    if !b.started {
        return (RatClip::Down, g.clock);
    }
    let t = b.t.max(0) as u16;
    let rest = b.move_frames() as u16;
    let (start, clips) = if b.up {
        (13, [RatClip::UpStart, RatClip::UpLoop, RatClip::UpEnd, RatClip::Up])
    } else {
        (10, [RatClip::DownStart, RatClip::DownLoop, RatClip::DownEnd, RatClip::Down])
    };
    match t {
        t if t < start => (clips[0], t),
        t if t < rest => (clips[1], t - start),
        t if t < rest + 8 => (clips[2], t - rest),
        t => (clips[3], t - rest - 8),
    }
}
