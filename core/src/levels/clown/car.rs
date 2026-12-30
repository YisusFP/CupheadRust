//! Fase 1 (`ClownLevelClown`, `ClownLevelDucks`): el coche chocon va y viene hasta que embiste, y del riel cuelgan patos.
use super::super::seq::{UNITY_DT, uwait};
use super::boxes::{BACK, BRAKE, BULB as BULB_AT, BULB_R, DASH, FORWARD, WARN};
use super::*;

/// Clips del coche (24 fps), en el orden de `boxes::FORWARD..=BRAKE`.
const CLIPS: [AnimClip; 5] = [
    AnimClip::hold(24.0, 17),
    AnimClip::hold(24.0, 16),
    AnimClip::hold(24.0, 24),
    AnimClip::looped(24.0, 4),
    AnimClip::hold(24.0, 34),
];
/// Cuadro donde se detiene cada paso (`MoveAStop`, `MoveBStop`) y donde se voltea al frenar (`FlipSprite`).
const STOP_FRAME: [u16; 2] = [7, 9];
const FLIP_FRAME: u16 = 17;
/// `movementDelay` (0.3 s) y los dos `yield return null` que siguen a cada paso. Con cuadros de 1/60 exactos serian 18,
/// justo en el borde; en Steam son 19 en 8 de cada 10 pasos.
const STEP_WAIT: u16 = 19;
const STEP_YIELDS: u16 = 2;
/// Cuadros de `WaitForAnimationToEnd("Dash_End")` y del que sigue, hasta el proximo paso.
const BRAKE_TICKS: u16 = 87;
/// Lo que le falta a la intro cuando empieza la pelea.
const INTRO_LEFT: f32 = 20.0 / 60.0;
/// Altura al embestir (y despues, hasta que otro paso la baja) y al dar los pasos.
const HIGH_Y: f32 = -167.0;
const LOW_Y: f32 = -181.0;
/// La embestida termina a 250 px de la pared; de reversa no pasa de 150.
const DASH_END: f32 = 680.0 - 250.0;
const BACK_END: f32 = 680.0 - 150.0;

pub(super) const RAIL_Y: f32 = 360.0;
const DUCK_START_X: f32 = 740.0;
const DUCK_SPEED: f32 = 210.0;
pub(super) const DUCK_LIFT_SPEED: f32 = 420.0;
/// `bombSpeed`, y 5 px/s mas en cada cuadro.
const BULB_SPEED: f32 = 350.0;
pub(super) const BULB_FALL: Motion = Motion::Gravity { gravity: 300.0, restitution: 0.0, bounces: 0 };

/// En que va `bumper_car_cr`. Un cuadro del juego es una vuelta de la corrutina.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
enum Step {
    /// Da un paso, para adelante o para atras.
    #[default]
    Walk,
    /// Entre un paso y otro; al acabar decide si embiste.
    Rest,
    Warn,
    Dash,
    Brake,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Car {
    pub anim: AnimState,
    /// Clip en curso (`boxes::FORWARD..=BRAKE`): dice como se ve, no hacia donde va.
    pub clip: u8,
    step: Step,
    /// Direccion del paso que da (`movementStrings`).
    ahead: bool,
    /// El Animator ya paso por el evento que detiene el paso.
    stopped: bool,
    /// `dash_timer_cr`: ya toca embestir; se atiende al terminar el paso o la espera.
    due: bool,
    /// El clip empezo en este cuadro: el Animator lo avanza desde el siguiente.
    fresh: bool,
    /// Cuadros que lleva el paso, o que le faltan a la espera.
    tick: u16,
    pub(super) dash_in: u16,
    /// Cuadros que un super lo deja quieto (`hitPauseCoefficient`).
    pub held: u8,
    pub(super) steps: Cue,
    pub(super) delays: Cue,
}

impl Default for Car {
    fn default() -> Self {
        Car {
            anim: AnimState::new(CLIPS[0]),
            clip: FORWARD,
            step: Step::Walk,
            ahead: true,
            stopped: false,
            due: false,
            fresh: false,
            tick: 0,
            dash_in: 0,
            held: 0,
            steps: Cue::default(),
            delays: Cue::default(),
        }
    }
}

impl Car {
    fn play(&mut self, clip: u8) {
        (self.clip, self.fresh) = (clip, true);
        self.anim.play(CLIPS[clip as usize]);
    }

    /// El disparador `Move` va y viene entre `Move_Forward` y `Move_Back`, sin mirar hacia donde es el paso. Tras la intro
    /// (`First_Forward`) toca `Move_Back`; tras frenar (`Off`), `Move_Forward`.
    pub(super) fn next_step(&mut self) {
        self.ahead = self.steps.next(props::CAR_STEPS) == "F";
        (self.step, self.stopped, self.tick) = (Step::Walk, false, 0);
        self.play(if self.clip == FORWARD { BACK } else { FORWARD });
    }

    pub(super) fn arm_dash(&mut self, delays: &[&'static str]) {
        (self.due, self.dash_in) = (false, ticks(uwait(self.delays.next_num(delays))));
    }

    /// Hay que embestir en cuanto acabe lo que esta haciendo.
    fn rest(&mut self) {
        self.step = Step::Rest;
        self.tick = STEP_YIELDS + if self.due { 0 } else { STEP_WAIT };
    }
}

/// Un pato colgado del riel en (`x`, `y`). `kind` va como en `Proj`: 0 = libre, 1 = normal, 2 = rosa.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Duck {
    pub kind: u8,
    /// Todavia lleva el foco.
    pub bulb: bool,
    going_up: bool,
    pub(super) slowing: bool,
    pub x: f32,
    pub y: f32,
    pub(super) dip: f32,
    pub(super) lift: f32,
    /// Segundos que sigue girando: mientras tanto no se le puede tocar.
    pub spin: f32,
    /// Acaba de llegar a una punta: el cuadro que tarda en dar la vuelta no se mueve.
    turning: bool,
    /// Su foco va cayendo: si le pegan, el pato gira.
    pub dropped: bool,
}

impl Slot for Duck {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Duck {
    /// Donde estan sus cajas; `None` si esta girando.
    pub fn pose(&self) -> Option<HitPose<'static>> {
        let open = if self.bulb { boxes::DUCK_BULB_OPEN } else { 0 };
        let table = if self.kind == 2 { &boxes::PINK_DUCK } else { &boxes::DUCK };
        (self.kind != 0 && self.spin <= 0.0).then(|| table.at(self.x, self.y, 0, 0.0).with_open(open))
    }

    /// Suelta el foco, si lo lleva.
    pub fn drop_bulb(&mut self) -> Option<Proj> {
        core::mem::take(&mut self.bulb).then(|| {
            self.dropped = true;
            let (x, y) = (self.x + BULB_AT.0, self.y + BULB_AT.1);
            Proj { kind: 1, tag: BULB, x, y, vy: -BULB_SPEED, r: BULB_R, ..Proj::default() }
        })
    }

    /// `VaryingSpeed` y `move_cr`: sube y baja entre el riel y su fondo, frenando al acercarse.
    pub(super) fn step(&mut self, dt: f32) {
        let change = 240.0 * dt; // 4 px/s por cuadro
        if !self.slowing {
            self.lift = (self.lift + change).min(DUCK_LIFT_SPEED);
        } else if self.lift <= DUCK_LIFT_SPEED / 3.0 {
            self.slowing = false;
        } else {
            self.lift -= change;
        }
        self.spin = (self.spin - dt).max(0.0);
        if core::mem::take(&mut self.turning) {
            self.going_up = !self.going_up;
            return;
        }
        let end = if self.going_up { RAIL_Y } else { RAIL_Y - self.dip };
        self.slowing |= (self.y - end).abs() < 100.0;
        self.x -= DUCK_SPEED * dt;
        let step = self.lift * dt;
        self.y += (end - self.y).clamp(-step, step);
        self.turning = self.y == end;
    }
}

impl ClownState {
    pub(super) fn enter_car(&mut self, rng: &mut u32) {
        let p = self.props();
        (self.x, self.y, self.scale) = (376.0, HIGH_Y, 1.0);
        self.t = -INTRO_LEFT;
        self.spawn_in = 0.0;
        self.order = Cue::start(p.duck.start, rng);
        self.kinds = Cue::start(p.duck.kinds, rng);
        self.car = Car { steps: Cue::start(props::CAR_STEPS, rng), ..Car::default() };
        self.car.delays = Cue::start(p.car.dash_delay, rng);
        self.car.arm_dash(p.car.dash_delay);
        self.car.dash_in += 1; // el primer cuadro solo la arranca
        self.car.next_step();
    }

    /// Ya acabo el paso y espera (para el sonido).
    pub(super) fn car_rests(&self) -> bool {
        self.stage == CAR && self.car.step == Step::Rest
    }

    /// `ducks_cr`: sigue mientras el coche exista, tambien al irse.
    pub(super) fn send_ducks(&mut self, rng: &mut u32, dt: f32) {
        if self.stage != CAR || self.t < -TICK_EPS || self.car_gone() {
            return;
        }
        self.spawn_in -= dt;
        if self.spawn_in <= TICK_EPS {
            self.spawn_in += uwait(self.props().duck.every) + UNITY_DT;
            self.spawn_duck(rng);
        }
    }

    /// Un cuadro de `bumper_car_cr`: primero la corrutina y despues el Animator, como en Unity.
    pub(super) fn step_car(&mut self, dt: f32) {
        if self.t < -TICK_EPS {
            return;
        }
        let p = &self.props().car;
        let paused = super::super::hit_pause::step(&mut self.car.held);
        if self.car.dash_in > 0 {
            self.car.dash_in -= 1;
            self.car.due |= self.car.dash_in == 0;
        }
        // hacia donde mira
        let ahead = -self.scale;
        if self.car.step == Step::Rest {
            self.car.tick -= 1;
            if self.car.tick == 0 {
                if self.car.due {
                    self.car.step = Step::Warn;
                    self.car.tick = ticks(uwait(p.warning));
                    self.car.play(WARN);
                } else {
                    self.car.next_step();
                }
            }
        } else if self.car.step == Step::Warn {
            self.car.tick -= 1;
            if self.car.tick == 0 {
                self.car.step = Step::Dash;
                self.car.play(DASH);
                self.y = HIGH_Y;
            }
        } else if self.car.step == Step::Brake {
            self.car.tick -= 1;
            if self.car.tick == 1 {
                self.car.arm_dash(p.dash_delay);
            } else if self.car.tick == 0 {
                self.car.next_step();
            }
        }
        match self.car.step {
            Step::Walk => self.walk(ahead, p.speed, dt),
            Step::Dash => {
                let (end, step) = (ahead * DASH_END, p.dash_speed * dt);
                if self.x != end {
                    self.x += if paused { 0.0 } else { (end - self.x).clamp(-step, step) };
                } else if self.leaving {
                    self.start_exit();
                    return;
                } else {
                    (self.car.step, self.car.tick) = (Step::Brake, BRAKE_TICKS);
                    self.car.play(BRAKE);
                    return;
                }
            }
            _ => {}
        }
        if self.car.step == Step::Walk && self.car.clip == BACK {
            self.y = LOW_Y; // AnimationOffsetUp
        }
        if paused || core::mem::take(&mut self.car.fresh) {
            return;
        }
        let prev = self.car.anim.step(dt);
        match self.car.step {
            Step::Walk => {
                if self.car.anim.crossed_frame(prev, STOP_FRAME[(self.car.clip == BACK) as usize]) {
                    (self.car.stopped, self.y) = (true, LOW_Y);
                }
            }
            Step::Brake if self.car.anim.crossed_frame(prev, FLIP_FRAME) => self.scale = -self.scale,
            _ => {}
        }
    }

    /// Un cuadro de un paso. De reversa la corrutina espera dos cuadros por cada avance, y solo entonces ve si ya acabo.
    fn walk(&mut self, ahead: f32, speed: f32, dt: f32) {
        let looks = self.car.ahead || self.car.tick % 2 == 0;
        self.car.tick += 1;
        if !looks {
            return;
        }
        if self.car.stopped || self.car.due {
            self.car.rest();
        } else if self.car.ahead {
            self.x += ahead * speed * dt;
        } else if self.x.abs() <= BACK_END {
            self.x -= ahead * speed * dt;
        }
    }

    /// Solo se ocupa de `spawn_in`: `step_car` lo llama cuando toca.
    pub(super) fn spawn_duck(&mut self, rng: &mut u32) {
        let p = &self.props().duck;
        let start = self.order.next_num(p.start) / 100.0 * p.dip.1;
        let kind = self.kinds.next(p.kinds);
        self.ducks.add(Duck {
            kind: if kind == "P" { 2 } else { 1 },
            bulb: kind == "B",
            slowing: true,
            x: DUCK_START_X,
            y: RAIL_Y - start,
            dip: rand_range(rng, p.dip.0, p.dip.1),
            lift: DUCK_LIFT_SPEED,
            ..Duck::default()
        });
    }

    pub(super) fn step_ducks(&mut self, player: (f32, f32), dt: f32) {
        for d in self.ducks.active_mut().iter_mut().filter(|d| d.kind != 0) {
            d.step(dt);
            if (player.0 - d.x).abs() < 10.0
                && let Some(bulb) = d.drop_bulb()
            {
                self.shots.add(bulb);
            }
            if d.x < -840.0 && d.turning {
                d.kind = 0; // `move_cr` solo mira si ya salio al dar la vuelta
            }
        }
        self.ducks.trim();
    }
}
