//! La montana rusa (`ClownLevelCoasterHandler`, `ClownLevelCoaster`): da la vuelta por el fondo sin lastimar y despues
//! cruza la pantalla de derecha a izquierda. La locomotora y los pasajeros lastiman; los vagones se pueden pisar y la
//! nariz se puede parrear una vez por vuelta.
use super::super::platform::Ease;
use super::super::seq::{UNITY_DT, uwait};
use super::*;

/// Piezas con superficie para pisar: el enganche de la locomotora y nueve vagones.
pub(super) const N_CARS: usize = 10;
/// Y una mas, la trompa de la locomotora (`Clown_Coaster_Head`): asoma 120 px por delante de lo que lastima.
pub(super) const N_TOPS: usize = N_CARS + 1;
const HEAD_TOP: (f32, f32, f32) = (-44.2, -166.5, 217.16);
/// Ancho de un vagon (`bounds.size.x`): con el se mide el recorrido.
const CAR_SIZE: f32 = 353.0;
/// Centro de la caja de la locomotora al salir, y cuando ya se fue el ultimo vagon.
pub(super) const FRONT_START_X: f32 = 903.27;
const FRONT_END_X: f32 = -640.0 - 9.0 * CAR_SIZE + 62.27;
/// Por el fondo va inclinado 17.57 grados y a escala 0.44: solo avanza el coseno.
pub(super) const BACK_DISTANCE: f32 = (640.0 + 9.0 * 0.44 * CAR_SIZE + 313.0) / 0.95335;
/// `LoadLights`: se prenden cuando la punta asoma.
const LIGHTS_X: f32 = 640.0 + 0.2 * CAR_SIZE + 62.27;

const ENGINE: PlacedBox =
    PlacedBox { x: 0.0, y: -178.2, shape: Shape::Box { hw: 141.5, hh: 80.9 }, role: HitRole::Hazard };
const NOSE: PlacedBox =
    PlacedBox { x: -73.87, y: -54.0, shape: Shape::Box { hw: 20.1, hh: 33.2 }, role: HitRole::Hazard };
const CAR_HALF_W: f32 = 136.3;
/// Los dos asientos de un vagon ocupado, desde el centro de su tapa.
const RIDERS: [(f32, f32); 2] = [(-59.9, 18.4), (59.5, 18.4)];
const RIDER: Shape = Shape::Box { hw: 46.69, hh: 65.0 };
/// `transform.position.y` de la locomotora: de ahi sale disparado quien la toca (`OnPitKnockUp`).
pub(super) const TRACK_Y: f32 = -156.0;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub(super) enum Leg {
    #[default]
    Off,
    /// Espera y vuelta por el fondo: nada que tocar.
    Away,
    /// Ya con sus cajas, a la derecha de la pantalla; arranca al acabar `wait`.
    Front,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Coaster {
    pub(super) leg: Leg,
    pub nose: bool,
    /// Fase cuyos valores usa, y la que debe usar al terminar esta vuelta (0 = apagado).
    pub(super) stage: u8,
    want: u8,
    pub(super) wait: f32,
    pub x: f32,
    prev_x: f32,
}

impl Coaster {
    /// `coasterHandler.finalRun` y `StartCoaster`: termina la vuelta que lleve y sigue con los valores de `stage`.
    pub fn call(&mut self, stage: u8) {
        self.want = stage;
    }

    pub fn in_front(&self) -> bool {
        self.leg == Leg::Front
    }

    /// Semaforo encendido.
    pub fn lights(&self) -> bool {
        self.in_front() && self.x < LIGHTS_X
    }

    /// Segundos desde que se prendio (negativo si falta).
    pub fn lit_for(&self, speed: f32) -> f32 {
        (LIGHTS_X - self.x) / speed
    }

    fn placed(&self, b: PlacedBox) -> Option<PlacedBox> {
        self.in_front().then_some(PlacedBox { x: b.x + self.x, ..b })
    }

    pub fn engine(&self) -> Option<PlacedBox> {
        self.placed(ENGINE)
    }

    pub fn nose(&self) -> Option<PlacedBox> {
        self.placed(NOSE).filter(|_| self.nose)
    }

    pub fn engine_touches(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        self.engine().is_some_and(|b| b.touches_box(x, y, hw, hh))
    }

    /// Tapa del vagon `i`, desde la locomotora. La via baja un poco: 0.6 px por vagon.
    fn car_offset(i: usize) -> (f32, f32) {
        if i == 0 { (285.2, -174.8) } else { (545.8 + 264.3 * (i - 1) as f32, -174.7 - 0.6 * (i - 1) as f32) }
    }

    /// El vagon `i` como plataforma: arrastra a quien vaya encima lo que avanzo en el ultimo cuadro.
    pub fn car(&self, i: usize) -> Option<MovingPlatform> {
        let (ox, top, half_w) = if i < N_CARS {
            let (ox, top) = Self::car_offset(i);
            (ox, top, CAR_HALF_W)
        } else {
            HEAD_TOP
        };
        self.in_front().then(|| {
            let mut p = MovingPlatform::new(self.prev_x + ox, top, half_w);
            p.move_to(self.x + ox, top, 1.0, Ease::Linear);
            p.step(1.0);
            p
        })
    }

    pub fn riders(&self, cars: &'static str) -> impl Iterator<Item = PlacedBox> {
        let (front, x) = (self.in_front(), self.x);
        let full = cars.split(',').enumerate().filter(move |(_, c)| front && *c == "F").map(|(i, _)| i + 1);
        full.flat_map(move |i| {
            let (ox, top) = Self::car_offset(i);
            RIDERS.map(|(dx, dy)| PlacedBox { x: x + ox + dx, y: top + dy, shape: RIDER, role: HitRole::Hazard })
        })
    }
}

impl ClownState {
    /// Valores de la vuelta que lleva el tren.
    pub(super) fn train_props(&self) -> Option<&'static props::CoasterProps> {
        self.props().coaster.get((self.train.stage as usize).checked_sub(1)?)?.as_ref()
    }

    /// Lo que lleva avanzado por la via del fondo, o -1 si no anda por ahi.
    pub(super) fn far_train(&self) -> f32 {
        match self.train_props() {
            Some(p) if self.train.leg == Leg::Away => {
                let run = BACK_DISTANCE - self.train.wait * p.speed;
                if (0.0..BACK_DISTANCE).contains(&run) { run } else { -1.0 }
            }
            _ => -1.0,
        }
    }

    /// Programa la proxima vuelta: espera `delay`, un cuadro mas para armarlo, y pasa por el fondo.
    fn send_train(&mut self, stage: u8, delay: f32) {
        self.train.stage = stage;
        let Some(p) = self.train_props() else { return };
        self.train.leg = Leg::Away;
        self.train.wait = uwait(delay) + UNITY_DT + BACK_DISTANCE / p.speed;
    }

    pub(super) fn step_coaster(&mut self, rng: &mut u32, dt: f32) {
        self.train.prev_x = self.train.x;
        match self.train.leg {
            Leg::Off => {
                // en el carrusel espera a que se abra
                if self.train.want == 0 || (self.train.want == SWING && !self.swing_open()) {
                    return;
                }
                if let Some(p) = &self.props().coaster[self.train.want as usize - 1] {
                    let delay = rand_range(rng, p.first_delay.0, p.first_delay.1);
                    self.send_train(self.train.want, delay);
                }
            }
            Leg::Away => {
                self.train.wait -= dt;
                let Some(p) = self.train_props() else { return };
                if self.train.wait <= TICK_EPS {
                    (self.train.leg, self.train.nose, self.train.wait) = (Leg::Front, true, uwait(p.gap));
                    (self.train.x, self.train.prev_x) = (FRONT_START_X, FRONT_START_X);
                }
            }
            Leg::Front => {
                let Some(p) = self.train_props() else { return };
                if self.train.wait > 0.0 {
                    self.train.wait -= dt;
                    if self.train.wait > TICK_EPS {
                        return;
                    }
                    self.train.wait = 0.0;
                }
                self.train.x -= p.speed * dt;
                if self.train.x > FRONT_END_X {
                    return;
                }
                self.train.leg = Leg::Off;
                if self.train.want == self.train.stage {
                    let delay = rand_range(rng, p.loop_delay.0, p.loop_delay.1);
                    self.send_train(self.train.stage, delay + UNITY_DT); // y otro `yield return null`
                }
                if self.swing_open() && self.fighting() {
                    self.call_penguins();
                }
            }
        }
    }
}
