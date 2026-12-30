//! Los pinguinos del carrusel (`ClownLevelEnemy` y `animator_level_clown_enemy`). Nacen dentro de la boca, caen, ruedan a su
//! lugar y aplauden una pelota. Las corrutinas solo ponen disparadores; cuando pasa cada cosa lo decide el Animator, que no
//! cambia de estado hasta terminar la vuelta en la que va.
use super::super::common::circle_box;
use super::super::seq::{UNITY_DT, uwait};
use super::*;

/// Estados del Animator, con su duracion.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub(super) enum Clip {
    /// Salta de la boca (`Roll_Start`).
    #[default]
    Start,
    /// Ya en el suelo: a los 0.125 s echa a rodar (`Roll_Ground`).
    Ground,
    Roll,
    End,
    Idle,
    Clap,
}
const SECS: [f32; 6] = [19.0 / 24.0, 11.0 / 24.0, 8.0 / 24.0, 13.0 / 24.0, 16.0 / 24.0, 31.0 / 24.0];
/// `StartMoving`, y `ShootBullet` en el clip de la palmada.
const MOVES_AT: f32 = 0.125;
const SHOOTS_AT: f32 = 18.0 / 24.0;

/// `Phase4_StopPos`: ahi nacen. Su `transform.position.y` no cambia, ni cuando brincan.
pub(super) const ORIGIN_Y: f32 = -73.92;
/// `BulletRoot`, de donde sale la pelota.
const BALL_ROOT: (f32, f32) = (50.0, 41.0);
/// La pelota espera quieta 0.3 s antes de volar (`timer_cr`); con el `Start` de antes y el paso de despues, 20 cuadros.
const BALL_WAIT: f32 = 20.0 * UNITY_DT;
pub(super) const BALL_R: f32 = 26.98;
const BODY_R: f32 = 45.6;
/// `m_Offset` del collider cuando el clip no lo anima.
const REST: (f32, f32) = (42.18, -82.2);

/// Curva de un `AnimationClip`: (segundo, valor, pendiente de entrada, pendiente de salida).
type Curve = [(f32, f32, f32, f32)];
/// Al nacer: el collider aparece a los 0.5 s, chico, y baja con el.
const START_Y: &Curve = &[
    (0.5, 2.2, -141.2, -141.2),
    (0.5833, -33.26, -463.1, -463.1),
    (0.6667, -74.99, -552.2, -552.2),
    (0.75, -125.3, -603.7, 0.0),
];
const START_X: &Curve = &[(0.5, 43.3, 58.8, 58.8), (0.5833, 44.9, 19.2, 0.0)];
const START_R: f32 = 32.1;
/// Rodando es mas chico y va pegado al suelo.
const ROLL: (f32, f32) = (-108.3, 36.0);
/// Parado se mece, y al aplaudir brinca 53 px.
const IDLE_X: &Curve = &[(0.0, 42.18, 0.0, -63.1), (0.25, 26.4, 15.2, 15.2), (0.5417, 53.7, 93.6, 0.0)];
const CLAP_Y: &Curve = &[
    (0.0, -82.2, 0.0, 26.4),
    (0.1667, -77.8, -23.5, -23.5),
    (0.375, -93.1, -96.7, -96.7),
    (0.4583, -103.1, 56.4, 56.4),
    (0.5833, -74.0, 249.1, 249.1),
    (0.75, -29.77, 135.0, 135.0),
    (0.9583, -28.8, -175.3, -175.3),
    (1.125, -88.0, -355.2, 0.0),
];

fn curve(keys: &Curve, t: f32) -> f32 {
    let (first, last) = (keys[0], keys[keys.len() - 1]);
    if t <= first.0 {
        return first.1;
    }
    let Some(i) = keys.iter().position(|k| t < k.0) else { return last.1 };
    let (a, b) = (keys[i - 1], keys[i]);
    let dt = b.0 - a.0;
    let u = (t - a.0) / dt;
    let v = 1.0 - u;
    a.1 + (b.1 - a.1) * u * u * (3.0 - 2.0 * u) + dt * (a.3 * u * v * v - b.2 * u * u * v)
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub(super) struct Penguin {
    pub(super) clip: Clip,
    /// Reloj del clip (vuelve a 0 en cada vuelta).
    pub(super) t: f32,
    pub(super) x: f32,
    /// A donde rueda (`targetPosition`).
    goal: f32,
    rolling: bool,
    /// Ya llego: se le puede danar (`damageReceiver.enabled`).
    pub(super) there: bool,
    /// Disparador `OnAttack`, y segundos para volver a ponerlo.
    ready: bool,
    fuse: f32,
}

impl Penguin {
    pub(super) fn bound_for(goal: f32) -> Self {
        Penguin { goal: goal - 640.0, t: -UNITY_DT, ..Penguin::default() } // el Animator arranca un cuadro despues
    }

    /// Su collider; `None` mientras sigue en la boca.
    pub(super) fn body(&self) -> Option<PlacedBox> {
        let ((x, y), r) = match self.clip {
            Clip::Start if self.t < 0.5 => return None,
            Clip::Start => ((curve(START_X, self.t), curve(START_Y, self.t)), START_R),
            Clip::Roll => ((REST.0, ROLL.0), ROLL.1),
            Clip::Idle => ((curve(IDLE_X, self.t), REST.1), BODY_R),
            Clip::Clap => ((REST.0, curve(CLAP_Y, self.t)), BODY_R),
            Clip::Ground | Clip::End => (REST, BODY_R),
        };
        Some(PlacedBox { x: self.x + x, y: ORIGIN_Y + y, shape: Shape::Circle { r }, role: HitRole::Both })
    }

    /// Un cuadro. `true` = suelta la pelota.
    pub(super) fn step(&mut self, p: &props::SwingProps, rng: &mut u32, dt: f32) -> bool {
        if self.there {
            // `shoot_cr`
            self.fuse -= dt;
            if self.fuse <= TICK_EPS {
                self.ready = true;
                self.fuse += uwait(rand_range(rng, p.attack.0, p.attack.1)) + UNITY_DT;
            }
        } else if self.rolling {
            // `move_cr`: el cuadro despues de llegar da por terminado el viaje
            if self.x == self.goal {
                (self.there, self.ready, self.fuse) = (true, false, uwait(p.first_attack));
                self.ready = self.fuse <= 0.0;
                if self.ready {
                    self.fuse = uwait(rand_range(rng, p.attack.0, p.attack.1)) + UNITY_DT;
                }
            } else {
                self.roll(p.enemy_speed * dt);
            }
        }
        let before = self.t;
        self.t += dt;
        let passes = |at: f32| before < at - TICK_EPS && self.t >= at - TICK_EPS;
        let shoots = self.clip == Clip::Clap && passes(SHOOTS_AT);
        if self.clip == Clip::Ground && passes(MOVES_AT) {
            self.rolling = true;
            self.roll(p.enemy_speed * dt);
        }
        let secs = SECS[self.clip as usize];
        if self.t >= secs - TICK_EPS {
            self.t -= secs;
            self.clip = match self.clip {
                Clip::Start => Clip::Ground,
                Clip::Ground => Clip::Roll,
                Clip::Roll if self.there => Clip::End,
                Clip::Roll => Clip::Roll,
                Clip::Idle if core::mem::take(&mut self.ready) => Clip::Clap,
                Clip::End | Clip::Clap | Clip::Idle => Clip::Idle,
            };
        }
        shoots
    }

    fn roll(&mut self, step: f32) {
        self.x += (self.goal - self.x).clamp(-step, step);
    }

    /// Lo arrolla la locomotora.
    pub(super) fn hit_by(&self, train: &Coaster) -> bool {
        let (Some(me), Some(PlacedBox { x, y, shape: Shape::Box { hw, hh }, .. })) = (self.body(), train.engine())
        else {
            return false;
        };
        matches!(me.shape, Shape::Circle { r } if circle_box(me.x, me.y, r, x, y, hw, hh))
    }

    /// La pelota que suelta: va derecho a los pies del jugador, medidos desde el punto del pinguino.
    pub(super) fn ball(&self, player: (f32, f32)) -> Proj {
        let (ux, uy) = super::super::proj::unit_to(self.x, ORIGIN_Y, player.0, player.1);
        Proj {
            kind: 1,
            tag: BALL,
            x: self.x + BALL_ROOT.0,
            y: ORIGIN_Y + BALL_ROOT.1,
            vx: ux * props::BALL_SPEED,
            vy: uy * props::BALL_SPEED,
            r: BALL_R,
            t: -BALL_WAIT,
            ..Proj::default()
        }
    }

    /// (`act`, reloj) para la vista: 0 salta, 1 rueda, 2 parado, 3 aplaude.
    pub(super) fn act(&self) -> (u8, f32) {
        match self.clip {
            Clip::Start => (0, self.t),
            Clip::Ground => (1, self.t),
            Clip::Roll => (1, SECS[Clip::Ground as usize] + self.t),
            Clip::End => (2, self.t),
            Clip::Idle => (2, SECS[Clip::End as usize] + self.t),
            Clip::Clap => (3, self.t),
        }
    }
}
