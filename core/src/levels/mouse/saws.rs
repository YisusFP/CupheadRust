//! `MouseLevelSawBladeManager` / `Side` / `SawBlade`: seis sierras por lado que entran, atacan de una en una segun la
//! lista y, cada tanto, todo el lado del jugador a la vez.
use super::*;

pub const PER_SIDE: usize = 6;
pub const RADIUS: f32 = 45.0;
pub const ROWS: [f32; PER_SIDE] = [330.0, 210.0, 90.0, -30.0, -150.0, -270.0];
// `scene_level_mouse.unity`: posiciones locales del lado izquierdo (el derecho es su espejo).
const INIT_X: f32 = -1000.0;
const IDLE_X: f32 = -800.0;
const WIND_X: f32 = -900.0;
const REACH_X: f32 = -430.0;
/// `x` del mundo = -25 (raiz) + local + 260 (collider).
const TO_WORLD: f32 = 235.0;
const LEAVE_FRAMES: u16 = 120;
const IDLE: u16 = u16::MAX;

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum SawStage {
    Off,
    Intro,
    Pattern,
    Leave,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Saws {
    pub stage: SawStage,
    t: u16,
    list: u8,
    /// Lugar de la lista de cada lado.
    at: [u8; 2],
    /// `MouseLevelSawBladeSide`: 0 `Pattern`, 1 espera a que las 6 esten quietas para `FullAttack`, 2 `FullAttack`.
    side_mode: [u8; 2],
    next: [u16; 2],
    full: u16,
    /// Cuadros de ataque de cada sierra (`IDLE` = quieta): el suelto y el de todo el lado.
    single: [[u16; PER_SIDE]; 2],
    all: [u16; 2],
    /// Giro de cada tapa (grados); solo se ve.
    spin: [[f32; PER_SIDE]; 2],
}

fn out_sine(a: f32, b: f32, k: f32) -> f32 {
    a + (b - a) * Ease::OutSine.apply(k.clamp(0.0, 1.0))
}

/// `rotateSpeed` (grados por segundo): media mientras avisa, entera al salir y frenando al volver.
const SPIN: f32 = 2048.0;

fn spin_speed(t: u16, p: &Props) -> f32 {
    let secs = t as f32 * DT - p.saw_delay;
    if secs < 0.0 {
        return SPIN / 2.0;
    }
    let u = secs * p.saw_speed / (REACH_X - WIND_X);
    if u <= 1.0 { SPIN } else { SPIN * Ease::InOutSine.apply((2.0 - u).clamp(0.0, 1.0)) }
}

/// `attack_cr`: se echa atras `delayBeforeAttack`, cruza hasta `attackMaxX` y vuelve. `None` al terminar.
fn attack_x(t: u16, p: &Props) -> Option<f32> {
    let secs = t as f32 * DT;
    if secs < p.saw_delay {
        return Some(out_sine(IDLE_X, WIND_X, secs / p.saw_delay));
    }
    let whole = 2.0 * (REACH_X - WIND_X) / p.saw_speed;
    let u = (secs - p.saw_delay) / whole * 2.0;
    match u {
        u if u <= 1.0 => Some(out_sine(WIND_X, REACH_X, u)),
        u if u < 2.0 => Some(out_sine(IDLE_X, REACH_X, 2.0 - u)),
        _ => None,
    }
}

impl Saws {
    pub fn new(p: &Props, rng: &mut u32) -> Self {
        let lists = p.saw_patterns.len().max(1) as i32;
        Saws {
            stage: SawStage::Off,
            t: 0,
            list: rand_int(rng, 0, lists) as u8,
            at: [rand_int(rng, 0, PER_SIDE as i32) as u8, rand_int(rng, 0, PER_SIDE as i32) as u8],
            side_mode: [0; 2],
            next: [0; 2],
            full: 0,
            single: [[IDLE; PER_SIDE]; 2],
            all: [IDLE; 2],
            spin: [[0.0; PER_SIDE]; 2],
        }
    }

    pub fn begin(&mut self) {
        (self.stage, self.t) = (SawStage::Intro, 0);
    }

    pub fn leave(&mut self) {
        if matches!(self.stage, SawStage::Intro | SawStage::Pattern) {
            (self.stage, self.t) = (SawStage::Leave, 0);
        }
    }

    fn intro_frames(p: &Props) -> u16 {
        frames((IDLE_X - INIT_X) / p.saw_entry)
    }

    /// `x` local de una sierra. Fuera de `Off` siempre se ve.
    fn local(&self, p: &Props, side: usize, i: usize) -> Option<f32> {
        match self.stage {
            SawStage::Off => None,
            SawStage::Intro => {
                let k = self.t as f32 / Self::intro_frames(p) as f32;
                Some(INIT_X + (IDLE_X - INIT_X) * k.min(1.0))
            }
            SawStage::Pattern => Some(self.pattern_x(p, side, i)),
            // cada una se va desde donde estaba (los relojes del patron ya no avanzan)
            SawStage::Leave => {
                let from = self.pattern_x(p, side, i);
                Some(from + (INIT_X - from) * (self.t as f32 / self.leave_frames(p, side, i)).min(1.0))
            }
        }
    }

    /// 2 s, o a la velocidad del ataque si estaba atacando.
    fn leave_frames(&self, p: &Props, side: usize, i: usize) -> f32 {
        if self.look(p, side, i).1 {
            (self.pattern_x(p, side, i) - INIT_X) / p.saw_speed * 60.0
        } else {
            LEAVE_FRAMES as f32
        }
    }

    fn pattern_x(&self, p: &Props, side: usize, i: usize) -> f32 {
        let at = |t: u16| if t == IDLE { None } else { attack_x(t, p) };
        match (at(self.single[side][i]), at(self.all[side])) {
            (Some(a), Some(b)) => a.max(b),
            (a, b) => a.or(b).unwrap_or(IDLE_X),
        }
    }

    /// El collider se enciende al 75 % de la entrada y se apaga al 25 % de la salida.
    fn solid(&self, p: &Props, side: usize, i: usize) -> bool {
        match self.stage {
            SawStage::Off => false,
            SawStage::Intro => self.t as f32 >= 0.75 * Self::intro_frames(p) as f32,
            SawStage::Pattern => true,
            SawStage::Leave => (self.t as f32) < 0.25 * self.leave_frames(p, side, i),
        }
    }

    /// Centro en el mundo de la sierra `i` del lado `side` (0 izquierdo), si lastima.
    pub fn center(&self, p: &Props, side: usize, i: usize) -> Option<(f32, f32)> {
        let (x, y) = self.place(p, side, i)?;
        self.solid(p, side, i).then_some((x, y))
    }

    /// Centro de la tapa, lastime o no.
    pub fn place(&self, p: &Props, side: usize, i: usize) -> Option<(f32, f32)> {
        let x = self.local(p, side, i)? + TO_WORLD;
        Some((if side == 0 { x } else { -x }, ROWS[i]))
    }

    /// Giro de la tapa y si corre el clip de ataque (ya paso el aviso).
    pub fn look(&self, p: &Props, side: usize, i: usize) -> (f32, bool) {
        let hot = |t: u16| t != IDLE && t as f32 * DT >= p.saw_delay;
        (self.spin[side][i], hot(self.single[side][i]) || hot(self.all[side]))
    }

    /// Se echa atras antes de salir (`delayBeforeAttack`): ahi suena.
    pub fn warning(&self, side: usize, i: usize) -> bool {
        self.single[side][i] != IDLE || self.all[side] != IDLE
    }

    fn step_pattern(&mut self, p: &Props, player_x: f32, rng: &mut u32) {
        for t in self.single.iter_mut().flatten().chain(self.all.iter_mut()).filter(|t| **t != IDLE) {
            *t = if attack_x(*t, p).is_some() { *t + 1 } else { IDLE };
        }
        for (side, saws) in self.spin.iter_mut().enumerate() {
            for (i, a) in saws.iter_mut().enumerate() {
                for t in [self.single[side][i], self.all[side]].into_iter().filter(|t| *t != IDLE) {
                    *a = (*a + spin_speed(t, p) * DT) % 360.0;
                }
            }
        }
        let Some(list) = p.saw_patterns.get(self.list as usize) else { return };
        for side in 0..2 {
            match self.side_mode[side] {
                0 => {
                    if self.next[side] > 0 {
                        self.next[side] -= 1;
                    } else {
                        let n = list.split(',').nth(self.at[side] as usize % PER_SIDE);
                        let i = n.and_then(|s| s.trim().parse::<usize>().ok()).unwrap_or(1).clamp(1, PER_SIDE) - 1;
                        self.single[side][i] = 0;
                        self.at[side] = (self.at[side] + 1) % PER_SIDE as u8;
                        self.next[side] = frames(p.saw_next) - 1;
                    }
                }
                1 => {
                    if self.single[side].iter().all(|&t| t == IDLE) {
                        self.all[side] = 0;
                        self.side_mode[side] = 2;
                    }
                }
                _ => {
                    if self.all[side] == IDLE {
                        self.side_mode[side] = 0;
                        self.next[side] = frames(p.saw_next) - 1;
                    }
                }
            }
        }
        // `MouseLevelSawBladeManager.fullAttack_cr`: solo avanza cuando ambos lados estan en `Pattern`
        if self.side_mode == [0, 0] {
            if self.full == 0 {
                self.full = frames(rand_range(rng, p.saw_full.0, p.saw_full.1));
            } else if self.full == 1 {
                let side = (player_x > 0.0) as usize;
                self.full = 0;
                if self.single[side].iter().all(|&t| t == IDLE) {
                    self.all[side] = 0;
                    self.side_mode[side] = 2;
                } else {
                    self.side_mode[side] = 1;
                }
            } else {
                self.full -= 1;
            }
        }
    }

    pub fn step(&mut self, p: &Props, player_x: f32, rng: &mut u32) {
        match self.stage {
            SawStage::Off => {}
            SawStage::Intro => {
                self.t += 1;
                if self.t > Self::intro_frames(p) {
                    (self.stage, self.next) = (SawStage::Pattern, [frames(p.saw_next) - 1; 2]);
                }
            }
            SawStage::Pattern => self.step_pattern(p, player_x, rng),
            SawStage::Leave => {
                self.t += 1;
                if self.t >= LEAVE_FRAMES {
                    self.stage = SawStage::Off;
                }
            }
        }
    }
}
