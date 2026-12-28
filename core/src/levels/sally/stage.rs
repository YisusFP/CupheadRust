//! La iglesia del acto 1 (`SallyStagePlayLevelBackgroundHandler.cs`): los dos querubines que se hunden con el jugador
//! encima, el novio que camina y el candelabro. Si ambos querubines bajan de 400, el candelabro aplasta al novio y la
//! pelea toma la ruta secreta. Ademas, el telon entre el acto 1 y el 2.
use super::*;
use crate::math::cosf;

/// `x` de cada querubin y cuanto queda su tapa bajo el `y` del objeto.
const CUPID_X: [f32; 2] = [-478.35, 488.65];
const CUPID_TOP: [f32; 2] = [323.6, 322.91];
const CUPID_HALF_W: f32 = 70.4;
pub const CUPID_REST: f32 = 477.0;
/// Bajo esta altura el querubin ya no vuelve.
const CUPID_LATCH: f32 = 400.0;
const CUPID_GONE: f32 = 800.0;
/// Duracion de `fiance_yay` y `fiance_ohno`.
const YAY: f32 = 0.5833;
const OH_NO: f32 = 1.0833;
/// Segundos desde que cae el candelabro hasta que golpea (`Shake(10, 0.4)`).
const IMPACT: f32 = 1.05;
/// Cuadros del telon tras salir Sally, segun haya coche de recien casados o sacerdote.
const CURTAIN: [f32; 2] = [419.0, 315.0];

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Act {
    Walk,
    Yay,
    OhNo,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Church {
    pub cupid_y: [f32; 2],
    latched: [bool; 2],
    pub groom_x: f32,
    /// Extremo del que salio (bajo cero = camina a la derecha).
    pub leg_from: f32,
    leg_t: f32,
    /// `Yay` al pegarle al jugador, `OhNo` al pegarle a Sally: mientras dura no camina.
    pub act: Act,
    pub act_t: f32,
    /// Segundos desde que se hundio el primer querubin: tiembla el candelabro (-1 = ninguno).
    pub warn_t: f32,
    /// Segundos desde que aplasto al novio (-1 = no ha caido).
    pub chandelier_t: f32,
    /// Segundos desde que los querubines se retiran (-1 = en su sitio).
    roll_t: f32,
    roll_from: [f32; 2],
    /// Segundos que faltan para que abra el telon (bajo cero = ya esta subiendo).
    pub curtain: f32,
    /// Ya se pidio el telon: Sally salio de la iglesia.
    pub moved: bool,
}

impl Church {
    pub fn new() -> Self {
        Church {
            cupid_y: [CUPID_REST; 2],
            latched: [false; 2],
            groom_x: -247.0,
            leg_from: -247.0,
            leg_t: 0.0,
            act: Act::Walk,
            act_t: 0.0,
            warn_t: -1.0,
            chandelier_t: -1.0,
            roll_t: -1.0,
            roll_from: [CUPID_REST; 2],
            curtain: 0.0,
            moved: false,
        }
    }

    pub fn roll_up(&mut self) {
        if self.roll_t < 0.0 {
            (self.roll_t, self.roll_from) = (0.0, self.cupid_y);
        }
    }

    pub fn close_curtain(&mut self, secret: bool) {
        (self.curtain, self.moved) = (CURTAIN[usize::from(secret)] / 60.0, true);
    }

    /// `Animator.Play`: repetir la que ya suena no la reinicia.
    pub fn react(&mut self, act: Act) {
        if self.act != act {
            (self.act, self.act_t) = (act, 0.0);
        }
    }

    pub fn curtain_open(&self) -> bool {
        self.curtain <= 0.0
    }

    #[cfg(test)]
    pub fn latched(&self, i: usize) -> bool {
        self.latched[i]
    }

    fn surface(&self, i: usize, dy: f32) -> Option<MovingPlatform> {
        (self.roll_t < 0.0)
            .then(|| MovingPlatform::with_delta(CUPID_X[i], self.cupid_y[i] - CUPID_TOP[i], CUPID_HALF_W, 0.0, dy))
    }
}

impl SallyState {
    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let church = self.church;
        self.rider.after_player(state, 2, FLOOR, |i| church.surface(i, 0.0));
    }

    pub(super) fn step_church(&mut self, state: &mut GameState, dt: f32) {
        let speed = self.props().cupid_speed;
        let ridden = self.rider.riding(2);
        let c = &mut self.church;
        if c.moved {
            c.curtain = (c.curtain - dt).max(-9.0);
        }
        if c.chandelier_t >= 0.0 {
            let before = c.chandelier_t;
            c.chandelier_t += dt;
            if before < IMPACT && c.chandelier_t >= IMPACT {
                crate::vfx::trigger_shake(state, 10.0, 0.4);
            }
        }
        if c.roll_t >= 0.0 {
            c.roll_t += dt;
            let k = (c.roll_t / 3.5).min(1.0);
            for i in 0..2 {
                c.cupid_y[i] = c.roll_from[i] + (CUPID_GONE - c.roll_from[i]) * k;
            }
            return;
        }
        for i in 0..2 {
            let before = c.cupid_y[i];
            if !c.latched[i] && speed > 0.0 {
                if ridden == Some(i) && before > CUPID_LATCH {
                    c.cupid_y[i] = before - speed * dt;
                } else if ridden != Some(i) && before >= CUPID_LATCH {
                    c.cupid_y[i] = (before + speed * dt).min(CUPID_REST);
                }
                c.latched[i] = c.cupid_y[i] < CUPID_LATCH;
            }
            let carrier = c.surface(i, c.cupid_y[i] - before).filter(|_| ridden == Some(i));
            if let Some(p) = carrier {
                p.carry_player(state);
            }
        }
        if self.secret {
            return;
        }
        if c.warn_t >= 0.0 {
            c.warn_t += dt;
        } else if c.latched.contains(&true) {
            c.warn_t = 0.0;
        }
        c.act_t += dt;
        let len = if c.act == Act::Yay { YAY } else { OH_NO };
        if c.act != Act::Walk && c.act_t >= len {
            c.act = Act::Walk;
        }
        if state.hp < self.last_hp {
            c.react(Act::Yay);
        }
        self.last_hp = state.hp;
        if c.act == Act::Walk {
            c.leg_t += dt;
            let to = if c.leg_from < 0.0 { 240.0 } else { -240.0 };
            let k = 0.5 - 0.5 * cosf(core::f32::consts::PI * (c.leg_t / 2.0).min(1.0));
            c.groom_x = c.leg_from + (to - c.leg_from) * k;
            if c.leg_t >= 2.0 {
                (c.leg_from, c.leg_t) = (to, 0.0);
            }
        }
        if c.latched == [true; 2] && c.groom_x.abs() <= 20.0 {
            c.chandelier_t = 0.0;
            self.secret = true;
            // `DealDamageToNextNamedState`: la vida salta al umbral de la casa
            let dmg = self.life.hp - self.life.max_hp * self.props().thresholds[0] + 1.0;
            self.life.hit(state, dmg.max(0.0));
        }
    }
}

/// Hook: antes del motor del jugador.
pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    let church = g.church;
    g.rider.before_player(state, 2, FLOOR, |i| church.surface(i, 0.0));
    *game(state) = g;
}

/// Parado sobre un querubin (abajo + salto lo atraviesa).
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, 2, |i| g.church.surface(i, 0.0))
}

pub fn drop_through(state: &mut GameState) {
    let mut g = *game(state);
    g.rider.drop_through(state, 2, FLOOR);
    *game(state) = g;
}
