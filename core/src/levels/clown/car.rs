//! Fase 1 (`ClownLevelClown`, `ClownLevelDucks`): el coche chocon va y viene hasta que embiste, y del riel cuelgan patos.
use super::super::seq::uwait;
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
/// Un paso dura al menos esto, y tras detenerse espera `movementDelay`.
const STEP_SECS: f32 = 0.6;
const STEP_WAIT: f32 = 0.3;
/// Lo que le falta a la intro cuando empieza la pelea.
const INTRO_LEFT: f32 = 20.0 / 60.0;
/// Altura al avanzar o embestir y al retroceder.
const HIGH_Y: f32 = -167.0;
const LOW_Y: f32 = -181.0;
/// La embestida termina a 250 px de la pared; de reversa no pasa de 150.
const DASH_END: f32 = 680.0 - 250.0;
const BACK_END: f32 = 680.0 - 150.0;

const RAIL_Y: f32 = 360.0;
const DUCK_START_X: f32 = 740.0;
const DUCK_SPEED: f32 = 210.0;
const DUCK_LIFT_SPEED: f32 = 420.0;
/// `bombSpeed`, y 5 px/s mas en cada cuadro.
const BULB_SPEED: f32 = 350.0;
pub(super) const BULB_FALL: Motion = Motion::Gravity { gravity: 300.0, restitution: 0.0, bounces: 0 };

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Car {
    pub anim: AnimState,
    /// Clip en curso (`boxes::FORWARD..=BRAKE`): dice que esta haciendo.
    pub clip: u8,
    stopped: bool,
    wait: f32,
    dash_in: f32,
    steps: Cue,
    delays: Cue,
}

impl Default for Car {
    fn default() -> Self {
        let anim = AnimState::new(CLIPS[0]);
        Car {
            anim,
            clip: FORWARD,
            stopped: false,
            wait: 0.0,
            dash_in: 0.0,
            steps: Cue::default(),
            delays: Cue::default(),
        }
    }
}

impl Car {
    fn play(&mut self, clip: u8) {
        self.clip = clip;
        self.anim.play(CLIPS[clip as usize]);
    }

    fn next_step(&mut self) {
        let forward = self.steps.next(props::CAR_STEPS) == "F";
        self.stopped = false;
        self.play(if forward { FORWARD } else { BACK });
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
    slowing: bool,
    pub x: f32,
    pub y: f32,
    dip: f32,
    lift: f32,
    /// Segundos que sigue girando: mientras tanto no se le puede tocar.
    pub spin: f32,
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
        (self.kind != 0 && self.spin <= 0.0).then(|| boxes::DUCK.at(self.x, self.y, 0, 0.0).with_open(open))
    }

    /// Suelta el foco, si lo lleva.
    pub fn drop_bulb(&mut self) -> Option<Proj> {
        core::mem::take(&mut self.bulb).then(|| {
            let (x, y) = (self.x + BULB_AT.0, self.y + BULB_AT.1);
            Proj { kind: 1, tag: BULB, x, y, vy: -BULB_SPEED, r: BULB_R, ..Proj::default() }
        })
    }

    /// `move_cr` y `VaryingSpeed`: sube y baja entre el riel y su fondo, frenando al acercarse.
    pub(super) fn step(&mut self, dt: f32) {
        let end = if self.going_up { RAIL_Y } else { RAIL_Y - self.dip };
        self.slowing |= (self.y - end).abs() < 100.0;
        let change = 240.0 * dt; // 4 px/s por cuadro
        if !self.slowing {
            self.lift = (self.lift + change).min(DUCK_LIFT_SPEED);
        } else if self.lift <= DUCK_LIFT_SPEED / 3.0 {
            self.slowing = false;
        } else {
            self.lift -= change;
        }
        self.x -= DUCK_SPEED * dt;
        let step = self.lift * dt;
        self.y += (end - self.y).clamp(-step, step);
        if self.y == end {
            self.going_up = !self.going_up;
        }
        self.spin = (self.spin - dt).max(0.0);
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
        self.car.steps = Cue::start(props::CAR_STEPS, rng);
        self.car.delays = Cue::start(p.car.dash_delay, rng);
        self.car.dash_in = uwait(self.car.delays.next_num(p.car.dash_delay));
        self.car.next_step();
    }

    pub(super) fn step_car(&mut self, state: &mut GameState, dt: f32) {
        if self.t < 0.0 {
            return;
        }
        self.spawn_in -= dt;
        if self.spawn_in <= 0.0 {
            self.spawn_in += self.props().duck.every;
            self.spawn_duck(&mut state.rng);
        }
        let (p, prev) = (&self.props().car, self.car.anim.step(dt));
        // hacia donde mira
        let ahead = -self.scale;
        match self.car.clip {
            FORWARD | BACK => {
                self.car.dash_in -= dt;
                if self.car.dash_in <= 0.0 {
                    self.car.play(WARN);
                    return;
                }
                let back = self.car.clip == BACK;
                if back {
                    self.y = LOW_Y;
                }
                if self.car.stopped {
                    self.car.wait -= dt;
                    if self.car.wait <= 0.0 && self.car.anim.t >= STEP_SECS {
                        self.car.next_step();
                    }
                    return;
                }
                if !back {
                    self.x += ahead * p.speed * dt;
                } else if self.x.abs() <= BACK_END {
                    // la corrutina espera dos cuadros por cada avance de reversa
                    self.x -= ahead * p.speed * 0.5 * dt;
                }
                if self.car.anim.crossed_frame(prev, STOP_FRAME[back as usize]) {
                    (self.car.stopped, self.car.wait, self.y) = (true, uwait(STEP_WAIT), LOW_Y);
                }
            }
            WARN => {
                if self.car.anim.t >= p.warning {
                    self.car.play(DASH);
                    self.y = HIGH_Y;
                }
            }
            DASH => {
                let (end, step) = (ahead * DASH_END, p.dash_speed * dt);
                self.x += (end - self.x).clamp(-step, step);
                if self.x != end {
                    return;
                }
                if self.leaving {
                    self.start_exit();
                } else {
                    self.car.play(BRAKE);
                }
            }
            _ => {
                if self.car.anim.crossed_frame(prev, FLIP_FRAME) {
                    self.scale = -self.scale;
                }
                if self.car.anim.done() {
                    self.car.dash_in = uwait(self.car.delays.next_num(p.dash_delay));
                    self.car.next_step();
                }
            }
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
            if d.x < -840.0 {
                d.kind = 0;
            }
        }
        self.ducks.trim();
    }
}
