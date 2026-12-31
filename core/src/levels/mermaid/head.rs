//! Fase 3: la cabeza en la cueva (`FlyingMermaidLevelMerdusaHead.cs`), el cuerpo que se hunde
//! (`FlyingMermaidLevelMerdusaBodyPart.cs`) y el coral (`FlyingMermaidLevelBackgroundChange.cs`), del que salen los
//! pilares (`YellowDot`) y por cuyos puntos sube y baja la cabeza.
use super::props::DOTS;
use super::util::num;
use super::*;
use crate::math::{atan2f, cosf, floorf};

pub const OFF: u8 = 0;
/// Esperando a que el cuerpo empiece a hundirse.
pub const INTRO: u8 = 1;
pub const IDLE: u8 = 2;
pub const ATTACK: u8 = 3;
pub const REST: u8 = 4;
pub const DEAD: u8 = 5;

/// Dibujo de cada bloque de una columna: 0 y 1 son las dos puntas de arriba.
const PILLAR_BOTTOM: u8 = 2;
const PILLAR_PLAIN: u8 = 3;
const PILLAR_SINGLE: u8 = 4;

const IDLE_LOOP: f32 = 2.0 / 3.0;
/// `BodyRoot` - `Merdusa` y `HeadRoot` - `Merdusa`.
const BODY_ROOT: (f32, f32) = (24.0, -236.0);
const HEAD_ROOT: (f32, f32) = (15.0, 160.0);
/// `waitTime` del cuerpo y de los brazos.
const PART_WAIT: f32 = 1.75;
/// `xPosition` y `headBackMoveTime` de la escena.
const HEAD_X: f32 = 500.0;
const BACK_TIME: f32 = 2.0;
/// Puntos del coral (`PointA..D`) y ancho del tramo que se repite (`BoxCollider2D` de `ScrollingCoral`).
const POINTS: [(f32, f32); 4] = [(841.2, 138.0), (1510.2, -14.3), (2065.2, 76.0), (2666.2, -41.0)];
pub(super) const PERIOD: f32 = 2850.6;
/// `SnakeRoot` y `EyewaveRoot` respecto de la cabeza.
const SNAKE_ROOT: (f32, f32) = (-286.0, 16.0);
const EYE_ROOT: (f32, f32) = (-145.0, -88.0);

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Head {
    pub x: f32,
    pub y: f32,
    pub act: u8,
    /// Ataque en curso: 0 craneo, 1 rayo del ojo, 2 los dos.
    pub attack: u8,
    pub want: u8,
    pub dot_list: u8,
    /// Eventos ya lanzados del clip en curso (bit 0 craneo, bit 1 rayo).
    pub fired: u8,
    pub t: f32,
    pub clock: f32,
    /// Distancia que ha corrido el coral.
    pub scroll: f32,
    /// Tramo `EaseInOutSine` hacia el siguiente punto.
    pub y0: f32,
    pub y1: f32,
    pub seg_t: f32,
    pub seg_len: f32,
    pub x_step: f32,
    pub dot_wait: f32,
    /// El cuerpo sin cabeza que cae (lastima).
    pub body_x: f32,
    pub body_y: f32,
    pub body_t: f32,
}

impl MermaidState {
    /// `FlyingMermaidLevelMerdusa.StartTransform`: rayo fuera, anguilas muertas, cuerpo y cabeza.
    pub(super) fn start_head(&mut self, state: &mut GameState) {
        let (x, y) = (self.med.x, self.med.y);
        self.med.act = merdusa::OFF;
        for e in &mut self.eels {
            e.st = merdusa::E_WAIT;
        }
        let (hx, hy) = (x + HEAD_ROOT.0, y + HEAD_ROOT.1);
        self.head = Head {
            x: hx,
            y: hy,
            act: INTRO,
            x_step: HEAD_X - hx,
            body_x: x + BODY_ROOT.0,
            body_y: y + BODY_ROOT.1,
            dot_list: rand_int(&mut state.rng, 0, DOTS.len() as i32) as u8,
            clock: self.head.clock,
            ..Head::default()
        };
        self.seq.wait = 0.0;
        crate::vfx::trigger_shake(state, 20.0, 0.7);
    }

    /// Caja del cuerpo que cae, mientras siga en pantalla.
    pub(super) fn body_box(&self) -> Option<(f32, f32, f32, f32)> {
        let h = &self.head;
        (!self.life.dead && h.act != OFF && h.body_t < PART_WAIT + 5.0).then_some((
            h.body_x + 20.0,
            h.body_y - 20.0,
            75.0,
            200.0,
        ))
    }

    pub(super) fn step_head(&mut self, state: &mut GameState, dt: f32) {
        if self.head.act == OFF {
            // su Animator late desde el cuadro 0: por eso el primer ataque cae 124, 136 o 146 cuadros despues de partirse
            self.head.clock += dt;
            return;
        }
        if self.head.act == DEAD {
            return;
        }
        let p = self.props();
        let h = &mut self.head;
        h.body_t += dt;
        if h.body_t > PART_WAIT {
            h.body_x -= 300.0 * dt;
            h.body_y -= 100.0 * dt;
        }
        if h.act == INTRO {
            h.clock += dt;
            if h.body_t > PART_WAIT {
                h.act = IDLE;
                h.dot_wait = rand_range(&mut state.rng, p.dot_wait.0, p.dot_wait.1);
                self.next_segment();
            }
            return;
        }
        h.scroll += p.coral_speed * dt;
        h.x = if h.x < HEAD_X { h.x + h.x_step * dt / BACK_TIME } else { HEAD_X };
        h.seg_t += dt;
        let k = (h.seg_t / h.seg_len).clamp(0.0, 1.0);
        h.y = h.y0 + (h.y1 - h.y0) * 0.5 * (1.0 - cosf(core::f32::consts::PI * k));
        if h.seg_t >= h.seg_len {
            self.next_segment();
        }
        self.spawn_dots(state, dt);
        self.head_attack(state, dt);
    }

    /// `move_head_cr`: apunta al punto del coral mas cercano por delante.
    fn next_segment(&mut self) {
        let speed = self.props().coral_speed;
        let h = &mut self.head;
        let mut best = (f32::MAX, h.y);
        for (x, y) in POINTS {
            let ahead = x - h.scroll - h.x;
            // primera repeticion del punto que queda por delante
            let dx = ahead - PERIOD * floorf(ahead / PERIOD);
            if dx > 1.0 && dx < best.0 {
                best = (dx, y);
            }
        }
        (h.y0, h.y1, h.seg_t, h.seg_len) = (h.y, best.1, 0.0, best.0 / speed);
    }

    /// `spawn_yellow_dots_cr`: una columna de pilares en x = 690.
    fn spawn_dots(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        if !expired(&mut self.head.dot_wait, dt) {
            return;
        }
        let list = DOTS[self.head.dot_list as usize % DOTS.len()];
        self.head.dot_list = (self.head.dot_list + 1) % DOTS.len() as u8;
        self.head.dot_wait = rand_range(&mut state.rng, p.dot_wait.0, p.dot_wait.1);
        let (lo, hi) = list.split(',').map(num).fold((f32::MAX, f32::MIN), |(lo, hi), v| (lo.min(v), hi.max(v)));
        for item in list.split(',') {
            let offset = num(item);
            // `PillarType` de Unity; la punta de arriba alterna sus dos dibujos para no gastar otro sorteo
            let kind = if lo == hi {
                PILLAR_SINGLE
            } else if offset == lo {
                PILLAR_BOTTOM
            } else if offset == hi {
                self.head.dot_list % 2
            } else {
                PILLAR_PLAIN
            };
            let y = self.head.y - 20.0 + offset;
            self.shoot(Kind::Dot, false, (690.0, y), (-p.coral_speed, 0.0), f32::from(kind));
        }
    }

    fn head_attack(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        let h = &mut self.head;
        h.clock += dt;
        match h.act {
            IDLE => {
                let turn = floorf(h.clock / IDLE_LOOP + 0.01) != floorf((h.clock - dt) / IDLE_LOOP + 0.01);
                if h.want != 0 && turn {
                    (h.attack, h.want, h.act, h.clock, h.fired) = (h.want - 1, 0, ATTACK, 0.0, 0);
                }
            }
            ATTACK => {
                // (duracion del clip, evento del craneo, evento del rayo)
                let (len, skull, blast) =
                    [(1.333, 0.5, 9.0), (1.417, 9.0, 0.667), (0.625, 0.292, 0.417)][h.attack as usize];
                let (skull, blast) = (h.fired & 1 == 0 && h.clock >= skull, h.fired & 2 == 0 && h.clock >= blast);
                let done = h.clock >= len;
                let (x, y) = (h.x, h.y);
                h.fired |= (skull as u8) | ((blast as u8) << 1);
                if skull {
                    let at = (x + SNAKE_ROOT.0, y + SNAKE_ROOT.1);
                    // apunta al `transform` del avion, no al centro de su caja
                    let to = self.rig.plane.motor;
                    let deg = atan2f(to.y - y, to.x - x) * (180.0 / core::f32::consts::PI);
                    // `BasicSineProjectile.CalculateSin` con direccion (0,0): perpendicular al vector al origen
                    let slope = if at.1.abs() < 1e-3 { 0.0 } else { -at.0 / at.1 };
                    let dir = rotate(1.0, 0.0, deg);
                    self.shoot(Kind::Skull, false, at, dir, slope);
                }
                if blast {
                    let at = (x + EYE_ROOT.0, y + EYE_ROOT.1);
                    self.shoot(Kind::Blast, false, at, (-p.blast_speed, 0.0), 0.0);
                }
                if done {
                    let range = [p.bubble_wait, p.blast_wait, p.both_wait][self.head.attack as usize];
                    self.head.t = rand_range(&mut state.rng, range.0, range.1);
                    (self.head.act, self.head.clock) = (REST, 0.0);
                }
            }
            // vuelve a `Idle`; el clip de reposo sigue desde donde quedo el anterior
            REST if expired(&mut h.t, dt) => h.act = IDLE,
            _ => {}
        }
    }
}
