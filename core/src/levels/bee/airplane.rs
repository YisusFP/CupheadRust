//! Fase 3: la transformacion y el avion (`BeeLevelAirplane`): punos-sierra (`Wing`) y turbinas.
//!
//! Calibrado: morph (222556 f3392: la reina baja en f3482, f4055 entra el avion a 400 px/s hasta y = -55.6), sierras
//! (222556 f4911, 221933 f4725/f5583) y balas de turbina (221933 f5082..f5900: sube a 500 px/s y da la vuelta en un
//! ovalo de 500x200).
use super::super::script;
use super::*;

pub const N_BOLTS: usize = 12;
pub const BOLT_R: f32 = 45.0;
/// `Collider` de dano del avion respecto de su transform.
pub const CORE: (f32, f32, f32, f32) = (2.3, -148.3, 117.6, 53.75);
const START_Y: f32 = -949.0;
const IDLE_Y: f32 = -60.0;
const INTRO_SPEED: f32 = 400.0;
/// Cuadros de la transformacion: cuando la reina empieza a bajar y cuando entra el avion.
const DESCEND: u16 = 90;
pub const MORPH: u16 = 663;
pub const SAW_START: u16 = 22;
pub const SAW_CONTINUE: u16 = 30;
pub const SAW_END: u16 = 55;
const PYLON_SHOOT: u16 = 13;
/// Pylons respecto del transform, con el desplazamiento del collider de la bala.
const PYLON: [(f32, f32); 2] = [(-268.4, -151.2), (238.6, -151.2)];
const RISE_Y: f32 = 160.0;
const ARC_END: f32 = 6.108_652;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum Flight {
    Away,
    Intro,
    Idle,
    /// `saw_start`, avanzando a la marca y esperando el aviso.
    SawStart,
    SawMove,
    SawWarn,
    /// Cruzando con las sierras fuera (`saw_continue` y `saw_loop`).
    Swipe,
    SwipeHold,
    SawEnd,
    Hesitate,
    Turbine,
    TurbineRest,
    Dead,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Plane {
    pub x: f32,
    pub y: f32,
    pub flight: Flight,
    /// Las sierras salen por la derecha (`scale.x = 1`).
    pub right: bool,
    moving_right: bool,
    pub t: u16,
    /// Cuadros desde que salieron las sierras.
    pub swipe_t: u16,
    swipes: u8,
    wing_at: u8,
    line: u8,
    token: u8,
    rest: u16,
    /// 0 = puno-sierra, 1 = turbinas.
    pub pattern: u8,
}

impl Plane {
    pub const fn new() -> Self {
        Plane {
            x: 0.0,
            y: START_Y,
            flight: Flight::Away,
            right: true,
            moving_right: false,
            t: 0,
            swipe_t: 0,
            swipes: 0,
            wing_at: 0,
            line: 0,
            token: 0,
            rest: 0,
            pattern: 0,
        }
    }

    fn enter(&mut self, flight: Flight) {
        (self.flight, self.t) = (flight, 0);
    }

    /// Alas que disparan en esta tanda (bit 0 izquierda, bit 1 derecha).
    pub fn pylons(&self, lines: &[&str]) -> u8 {
        if self.flight != Flight::Turbine {
            return 0;
        }
        let line = lines[self.line as usize % lines.len()];
        // solo cuenta la primera letra: `B` dispara por los dos y `D:0.1` solo espera
        match line.split(',').nth(self.token as usize).and_then(|t| t.bytes().next()) {
            Some(b'L') => 1,
            Some(b'R') => 2,
            Some(b'B') => 3,
            _ => 0,
        }
    }

    /// Acerca `x` a `±(640 - offset)` del lado `moving_right`; true al llegar.
    fn cruise(&mut self, offset: f32, speed: f32, dt: f32) -> bool {
        let edge = 640.0 - offset;
        let goal = if self.moving_right { edge } else { -edge };
        let step = speed * dt;
        let done = (goal - self.x).abs() <= step || (self.x > goal) == self.moving_right;
        if !done {
            self.x += if self.moving_right { step } else { -step };
        }
        done
    }
}

/// Bala de turbina: `kind` del recorrido en `stage` (0 sube, 1 ovalo, 2 sale en horizontal).
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Bolt {
    pub alive: bool,
    pub stage: u8,
    pub side: i8,
    /// Cuadros de vida: una bala que da toda la vuelta pasa de 300.
    pub age: u16,
    pub x: f32,
    pub y: f32,
    pub pivot: f32,
    pub angle: f32,
}

impl Slot for Bolt {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

/// Altura del transform de la reina `t` cuadros despues del aviso de transformacion (222556, desde f3392).
fn morph_y(t: u16) -> f32 {
    let t = f32::from(t);
    let ramp = |from: f32, to: f32| ((t - from) / (to - from)).clamp(0.0, 1.0);
    if t < 321.0 {
        // baja en 2.5 s hasta y = 230
        960.0 - 730.0 * ramp(f32::from(DESCEND), 240.0)
    } else if t < 576.0 {
        // el hechizo: la miel la sube 150 px en 3 s
        230.0 + 150.0 * ramp(330.0, 510.0)
    } else if t < 623.0 {
        // sale por arriba: 800 px/s 0.3 s y luego 300 px/s
        380.0 + 253.0 * ramp(576.0, 595.0) + 5.0 * (t - 595.0).max(0.0)
    } else {
        // cae hasta -960 en 0.67 s
        773.0 - 1733.0 * ramp(623.0, 663.0)
    }
}

impl BeeState {
    pub(super) fn start_morph(&mut self) {
        (self.queen.x, self.queen.y) = (0.0, morph_y(0));
        self.queen.enter(Act::Morph);
    }

    pub(super) fn step_morph(&mut self) {
        self.queen.y = morph_y(self.queen.t);
        // Invertir las plataformas al despegar convertida en avion (no antes de bajar con el libro).
        if self.queen.t == 543 {
            self.platforms.target = -self.props().plane_scroll;
        }
        if self.queen.t >= MORPH {
            self.queen.enter(Act::Gone);
            let p = &mut self.plane;
            p.enter(Flight::Intro);
        }
    }

    pub(super) fn step_plane(&mut self, player_x: f32, rng: &mut u32, dt: f32) {
        let props = self.props();
        let (w, tu) = (&props.wing, &props.turbine);
        let p = &mut self.plane;
        if matches!(p.flight, Flight::Away | Flight::Dead) {
            return;
        }
        p.t = p.t.saturating_add(1);
        let counts = w.counts.split(',').count();
        match p.flight {
            Flight::Intro => {
                p.y += INTRO_SPEED * dt;
                if p.y >= IDLE_Y {
                    p.moving_right = false;
                    p.wing_at = rand_int(rng, 0, counts as i32) as u8;
                    p.pattern = rand_int(rng, 0, 2) as u8;
                    // Breve pausa de preparacion antes del primer ataque de la fase 3.
                    p.rest = 90;
                    p.enter(Flight::Hesitate);
                }
            }
            Flight::Idle => {
                p.pattern ^= 1;
                if p.pattern == 0 {
                    p.right = player_x >= 0.0;
                    let at = p.wing_at as usize % counts;
                    p.swipes = script::num(w.counts.split(',').nth(at).unwrap_or("1")) as u8;
                    p.enter(Flight::SawStart);
                } else {
                    p.line = rand_int(rng, 0, tu.lines.len() as i32) as u8;
                    p.token = 0;
                    p.enter(Flight::Turbine);
                }
            }
            Flight::SawStart if p.t >= SAW_START => {
                p.moving_right = p.right;
                p.enter(Flight::SawMove);
            }
            Flight::SawMove => {
                if p.cruise(w.warn_dist, w.warn_speed, dt) {
                    p.enter(Flight::SawWarn);
                }
            }
            Flight::SawWarn if p.t >= w.warn => {
                p.moving_right = !p.moving_right;
                p.swipe_t = 0;
                p.enter(Flight::Swipe);
            }
            Flight::Swipe => {
                p.swipe_t = p.swipe_t.saturating_add(1);
                if p.cruise(w.max_dist, w.speed, dt) {
                    p.enter(Flight::SwipeHold);
                }
            }
            Flight::SwipeHold => {
                p.swipe_t = p.swipe_t.saturating_add(1);
                if p.t >= w.attack.max(SAW_CONTINUE.saturating_sub(p.swipe_t)) {
                    p.enter(Flight::SawEnd);
                }
            }
            Flight::SawEnd if p.t >= SAW_END => {
                p.swipes = p.swipes.saturating_sub(1);
                p.right = !p.right;
                if p.swipes == 0 {
                    p.wing_at = ((p.wing_at as usize + 1) % counts) as u8;
                    p.rest = (rand_range(rng, 1.5, 3.5) * 60.0) as u16;
                    p.enter(Flight::Hesitate);
                } else {
                    p.enter(Flight::SawStart);
                }
            }
            Flight::Hesitate if p.t >= p.rest => p.enter(Flight::Idle),
            Flight::Turbine => {
                let line = tu.lines[p.line as usize % tu.lines.len()];
                let n = line.split(',').count();
                if p.t == PYLON_SHOOT {
                    let pylons = p.pylons(tu.lines);
                    for (k, &(ox, oy)) in PYLON.iter().enumerate() {
                        if pylons & (1 << k) != 0 {
                            let (x, y) = (p.x + ox, p.y + oy);
                            let side = if k == 0 { -1 } else { 1 };
                            self.bolts.add(Bolt { alive: true, stage: 0, side, age: 0, x, y, pivot: 0.0, angle: 0.0 });
                        }
                    }
                }
                if p.t >= tu.every {
                    p.token += 1;
                    if usize::from(p.token) >= n {
                        p.rest = (rand_range(rng, 1.0, 2.0) * 60.0) as u16;
                        p.enter(Flight::TurbineRest);
                    } else {
                        p.enter(Flight::Turbine);
                    }
                }
            }
            Flight::TurbineRest if p.t >= p.rest => p.enter(Flight::Idle),
            _ => {}
        }
        // `move_cr`: fuera del puno va y viene entre ±(640 - movementOffset)
        let free = matches!(p.flight, Flight::Idle | Flight::Hesitate | Flight::Turbine | Flight::TurbineRest);
        let back = matches!(p.flight, Flight::SawEnd | Flight::SawStart);
        if (free || back) && p.cruise(props.plane_offset, props.plane_speed, dt) {
            p.moving_right = !p.moving_right;
        }
    }

    pub(super) fn step_bolts(&mut self, dt: f32) {
        let tu = &self.props().turbine;
        for b in self.bolts.active_mut().iter_mut().filter(|b| b.alive) {
            let side = f32::from(b.side);
            b.age = b.age.saturating_add(1);
            match b.stage {
                0 => {
                    b.y += tu.speed * dt;
                    // RISE_Y es del transform; el collider va 7.8 px arriba
                    if b.y >= RISE_Y + 7.8 {
                        (b.stage, b.pivot, b.angle) = (1, b.x + 500.0 * side, -core::f32::consts::FRAC_PI_2);
                        b.y = RISE_Y + 7.8;
                    }
                }
                1 => {
                    b.angle += tu.circle * dt;
                    b.x = b.pivot + side * 500.0 * sinf(b.angle);
                    b.y = RISE_Y + 7.8 + 200.0 * cosf(b.angle);
                    if b.angle >= ARC_END {
                        b.stage = 2;
                    }
                }
                _ => {
                    b.x -= side * tu.speed * dt;
                    b.alive = b.x.abs() < 1400.0 && b.x * side > -740.0;
                }
            }
        }
        self.bolts.trim();
    }
}
