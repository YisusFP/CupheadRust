//! `MouseLevelCatPaw` y `MouseLevelFallingObject`: el zarpazo en tres golpes, la cabeza que se asoma y las tablas que
//! caen. `moveSpeed`, `holdGroundTime` y `leaveSpeed` son iguales en Regular y Expert.
use super::boxes::Rel;
use super::*;

/// La raiz de la zarpa izquierda; la derecha es su espejo.
const PAW_HOME: f32 = -1150.0;
/// `totalMoveTime * moveSpeed` (0.584 x 1500).
const PAW_REACH: f32 = 876.0;
/// Tres golpes: (cuadros moviendose, cuadros quieta, fraccion del recorrido al golpear).
const STEPS: [(u16, u16, f32); 3] = [(15, 5, 0.428), (10, 6, 0.714), (10, 5, 1.0)];
/// Cuadros en que la zarpa toca el suelo y sacude la camara (15 px, 1 s).
const HITS: [u16; 3] = [15, 30, 46];
const ATTACK_END: u16 = 51;
/// Regreso a `leaveSpeed` 500 (876 px) con `easeInSine`.
const LEAVE: u16 = 105;
/// Caja de la zarpa respecto a su raiz (f3588: centro -835,-270 con la raiz en -775).
const PAW_BOX: Rel = (-60.0, -270.0, 400.0, 50.0);
const DEBRIS_TOP: f32 = 550.0;
const DEBRIS_SPEED: f32 = 30.0;
pub const DEBRIS_RADIUS: f32 = 50.0;
const PER_LIST: u8 = 7;
/// `Claw_*_Start`, una vuelta de `Claw_*` y `Claw_*_End`.
pub const CLAW_CLIP: u16 = 25;
/// La cabeza se asoma `0.584 + 2 * holdGroundTime` s y vuelve en `holdGroundTime + 1.752 + 0.417` s.
const LEAN_OUT: f32 = 45.0;
const LEAN_BACK: f32 = 135.0;

/// Clip del Animator de la zarpa.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PawClip {
    Hidden,
    /// Primer golpe, y los otros dos.
    Raise,
    Slap,
    Hit,
    LeaveStart,
    Leave,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Paw {
    pub on: bool,
    pub left: bool,
    pub t: u16,
    pub(super) dropped: u8,
}

impl Paw {
    pub fn attack(&mut self, left: bool) {
        *self = Paw { on: true, left, t: 0, dropped: 0 };
    }

    /// `x` de la raiz mirando como la izquierda.
    pub fn reach(&self) -> f32 {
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

    /// Clip y cuadros en el.
    pub fn clip(&self) -> (PawClip, u16) {
        if !self.on || self.t >= ATTACK_END + LEAVE {
            return (PawClip::Hidden, 0);
        }
        let mut t = self.t;
        for (i, (moving, hold, _)) in STEPS.into_iter().enumerate() {
            if t < moving {
                return (if i == 0 { PawClip::Raise } else { PawClip::Slap }, t);
            }
            if t < moving + hold {
                return (PawClip::Hit, t - moving);
            }
            t -= moving + hold;
        }
        if t < 5 { (PawClip::LeaveStart, t) } else { (PawClip::Leave, t - 5) }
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

    /// Un cuadro. Devuelve si acaba de golpear el suelo.
    pub fn step(&mut self, p: &Props, debris: &mut Pool<Debris, N_DEBRIS>, list: u8, rng: &mut u32) -> bool {
        if !self.on {
            return false;
        }
        self.t += 1;
        // las tablas empiezan tras el primer golpe (3588 -> 3590) y siguen cada `objectSpawnDelay` y medio cuadro
        let every = p.debris_delay * 60.0 + 0.5;
        if self.dropped < PER_LIST && self.t == HITS[0] + 2 + (every * self.dropped as f32 + 0.5) as u16 {
            debris.add(Debris::drop(list, self.dropped, p.debris_gravity, rand_int(rng, 0, 3) as u8));
            self.dropped += 1;
        }
        self.on = self.t < ATTACK_END + LEAVE || self.dropped < PER_LIST;
        HITS.contains(&self.t)
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Debris {
    pub alive: bool,
    /// Cual de las tres tablas.
    pub variant: u8,
    pub t: u16,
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
    /// Columna `n` de la lista: "50,250,...,1250" o "1200,1000,...,0", menos 600.
    pub fn drop(list: u8, n: u8, gravity: f32, variant: u8) -> Self {
        let v = if list == 0 { 50.0 + 200.0 * n as f32 } else { 1200.0 - 200.0 * n as f32 };
        let mut d = Debris { alive: true, variant, t: 0, x: v - 600.0, y: DEBRIS_TOP, speed: DEBRIS_SPEED };
        d.fall(gravity); // ya cae el cuadro en que nace (3590: y = 549.29)
        d
    }

    fn fall(&mut self, gravity: f32) {
        self.speed += gravity * DT;
        self.y -= self.speed * DT;
    }
}

pub fn step_debris(debris: &mut Pool<Debris, N_DEBRIS>, fx: &mut Effects, gravity: f32) {
    for d in debris.active_mut().iter_mut().filter(|d| d.alive) {
        d.t = d.t.wrapping_add(1);
        d.fall(gravity);
        if d.y <= FLOOR {
            d.alive = false;
            fx.add(FxKind::WoodDeath, d.variant, d.x, d.y);
            fx.add(FxKind::Puff, 0, d.x, d.y);
        }
    }
    debris.trim();
}

/// Cuanto dura el zarpazo entero en la capa de la cabeza.
pub fn claw_frames(p: &Props) -> u16 {
    let delay = frames(p.claw_delay);
    // `Continue` a los 155 cuadros del ataque; `Claw` acaba su vuelta y sigue `Claw_End`
    let cont = delay + 45 + 110;
    CLAW_CLIP + (cont - CLAW_CLIP).div_ceil(CLAW_CLIP) * CLAW_CLIP + CLAW_CLIP
}

/// Cuanto se asoma la cabeza (0..1) a los `a` cuadros del patron.
pub fn head_lean(p: &Props, a: u16) -> f32 {
    let Some(t) = a.checked_sub(frames(p.claw_delay)) else { return 0.0 };
    // `tween_cr` avanza a 24 por segundo, un paso por detras del reloj
    let t = floorf(t as f32 / 2.5) * 2.5;
    if t < LEAN_OUT {
        let k = t / LEAN_OUT;
        k * (2.0 - k)
    } else if t < LEAN_OUT + LEAN_BACK {
        1.0 - Ease::InOutSine.apply((t - LEAN_OUT) / LEAN_BACK)
    } else {
        0.0
    }
}
