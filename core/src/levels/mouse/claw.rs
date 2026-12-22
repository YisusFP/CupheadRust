//! `MouseLevelCatPaw` y `MouseLevelFallingObject`: el zarpazo en tres golpes y las tablas que caen.
use super::boxes::Rel;
use super::*;

/// La raiz de la zarpa izquierda; la derecha es su espejo.
const PAW_HOME: f32 = -1150.0;
/// `totalMoveTime * moveSpeed` (0.584 x 1500).
const PAW_REACH: f32 = 876.0;
/// Tres golpes: (cuadros moviendose, cuadros quieta, fraccion del recorrido al golpear).
const STEPS: [(u16, u16, f32); 3] = [(15, 5, 0.428), (13, 5, 0.714), (13, 5, 1.0)];
const ATTACK_END: u16 = 56;
/// Regreso a `leaveSpeed` 500 (876 px) con `easeInSine`.
const LEAVE: u16 = 105;
/// Caja de la zarpa respecto a su raiz (f3588: centro -835,-270 con la raiz en -775).
const PAW_BOX: Rel = (-60.0, -270.0, 400.0, 50.0);
/// Entre tabla y tabla: 0.65 s y el cuadro de la corrutina (3590, 3630, 3670, 3709...).
const DEBRIS_EVERY: f32 = 39.5;
const DEBRIS_TOP: f32 = 550.0;
const DEBRIS_SPEED: f32 = 30.0;
pub const DEBRIS_RADIUS: f32 = 50.0;
const PER_LIST: u8 = 7;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Paw {
    pub on: bool,
    pub left: bool,
    pub t: u16,
    dropped: u8,
}

impl Paw {
    pub fn attack(&mut self, left: bool) {
        *self = Paw { on: true, left, t: 0, dropped: 0 };
    }

    /// `x` de la raiz mirando como la izquierda.
    fn reach(&self) -> f32 {
        let (mut t, mut from) = (self.t, 0.0);
        for (moving, hold, to) in STEPS {
            if t < moving + hold {
                let k = (t as f32 / moving as f32).min(1.0);
                return PAW_HOME + PAW_REACH * (from + (to - from) * k);
            }
            t -= moving + hold;
            from = to;
        }
        let k = (t as f32 / LEAVE as f32).min(1.0);
        PAW_HOME + PAW_REACH * (1.0 - Ease::InSine.apply(k))
    }

    /// Caja que lastima, ya en el mundo: en pleno golpe viene de mas arriba.
    pub fn hitbox(&self) -> Option<Rel> {
        if !self.on {
            return None;
        }
        let mut t = self.t;
        let mut y = (PAW_BOX.1, PAW_BOX.3);
        for (moving, hold, _) in STEPS {
            if t < moving + hold {
                if t < moving {
                    let k = t as f32 / moving as f32;
                    y = (-70.0 + (PAW_BOX.1 + 70.0) * k, 182.0 + (PAW_BOX.3 - 182.0) * k);
                }
                break;
            }
            t -= moving + hold;
        }
        let x = self.reach() + PAW_BOX.0;
        Some((if self.left { x } else { -x }, y.0, PAW_BOX.2, y.1))
    }

    pub fn step(&mut self, debris: &mut Pool<Debris, N_DEBRIS>, list: u8, gravity: f32) {
        if !self.on {
            return;
        }
        self.t += 1;
        // las tablas empiezan con el primer golpe (3575 -> 3590)
        let first = STEPS[0].0;
        if self.dropped < PER_LIST && self.t == first + (DEBRIS_EVERY * self.dropped as f32 + 0.5) as u16 {
            debris.add(Debris::drop(list, self.dropped, gravity));
            self.dropped += 1;
        }
        self.on = self.t < ATTACK_END + LEAVE || self.dropped < PER_LIST;
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Debris {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    speed: f32,
}

impl Slot for Debris {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Debris {
    /// Columna `n` de la lista: "50,250,...,1250" o su inversa, menos 600.
    pub fn drop(list: u8, n: u8, gravity: f32) -> Self {
        let v = if list == 0 { 50.0 + 200.0 * n as f32 } else { 1200.0 - 200.0 * n as f32 };
        let mut d = Debris { alive: true, x: v - 600.0, y: DEBRIS_TOP, speed: DEBRIS_SPEED };
        d.fall(gravity); // ya cae el cuadro en que nace (3590: y = 549.29)
        d
    }

    fn fall(&mut self, gravity: f32) {
        self.speed += gravity * DT;
        self.y -= self.speed * DT;
        self.alive = self.y > FLOOR;
    }
}

pub fn step_debris(debris: &mut Pool<Debris, N_DEBRIS>, gravity: f32) {
    for d in debris.active_mut().iter_mut().filter(|d| d.alive) {
        d.fall(gravity);
    }
    debris.trim();
}

/// Cuanto dura el zarpazo entero en la capa de la cabeza.
pub fn claw_frames(p: &Props) -> u16 {
    let delay = frames(p.claw_delay);
    // `Continue` a los 155 cuadros del ataque; `Claw` (25) acaba su vuelta y sigue `Claw_End` (25)
    let cont = delay + 45 + 110;
    25 + (cont - 25).div_ceil(25) * 25 + 25
}

/// Cuanto se asoma la cabeza (0..1) a los `a` cuadros del patron.
pub fn head_lean(p: &Props, a: u16) -> f32 {
    let Some(t) = a.checked_sub(frames(p.claw_delay)) else { return 0.0 };
    match t {
        0..45 => Ease::OutSine.apply(t as f32 / 45.0),
        45..180 => 1.0 - Ease::InOutSine.apply((t - 45) as f32 / 135.0),
        _ => 0.0,
    }
}
