//! Fase 2: Grim a la izquierda. Aliento (`fire_cr`) y desfile de fuegos que saltan al jugador
//! (`DragonLevelFireMarcher`).
use super::*;
use crate::math::{cosf, sinf};

/// `FireMarcherRoot` con el dragon ya en su sitio (x = -350).
pub const MARCH_ROOT: (f32, f32) = (-390.0, -203.0);
/// Collider del fuego: circulo de radio 38.55 en (0, -20).
pub const MARCH_R: f32 = 38.55;
pub const MARCH_DY: f32 = -20.0;
/// `squeezeDistance`: nacen creciendo.
const SQUEEZE: f32 = 50.0;
pub const N_MARCHERS: usize = 12;
/// Ciclo `fire_marcher_B_idle`: el salto se avisa al terminar la vuelta.
const IDLE_CYCLE: f32 = 0.667;
/// Frenada (0.25 s) antes de agacharse y clip `jump_start`.
const SLOW: f32 = 0.25;
const JUMP_START: f32 = 0.083;
/// Al saltar el collider se corre 20 px hacia donde va (215844: f2286, f2388, f2514).
const JUMP_DX: f32 = 20.0;
/// El lider es una caja: medio ancho, medio alto y altura sobre su `transform`.
const LEADER_HALF: (f32, f32) = (34.5, 78.38);
const LEADER_DY: f32 = 23.4;
/// 215844: el lider nace 22 cuadros despues de `dragon_main` y el primer fuego 31 despues.
const LEADER_WAIT: f32 = 22.0 / 60.0;

pub const LEADER: u8 = 1;
pub const PLAIN: u8 = 2;
pub const JUMPER: u8 = 3;

pub const WALK: u8 = 0;
/// Quiso saltar: camina hasta acabar su vuelta.
pub const READY: u8 = 1;
/// Aviso del salto: frena y se agacha.
pub const CROUCH: u8 = 2;
pub const JUMP: u8 = 3;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Marcher {
    /// 0 = libre.
    pub kind: u8,
    pub mode: u8,
    /// Segundos en el modo actual; desde que nacio mientras camina.
    pub t: f32,
    age: f32,
    /// x local respecto de `MARCH_ROOT`.
    local: f32,
    /// En el salto, el vuelo; si no, solo la posicion.
    pub body: Proj,
    /// Velocidad elegida al agacharse.
    launch: (f32, f32),
}

impl Slot for Marcher {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Marcher {
    fn place(&mut self) {
        let wave = |x: f32| sinf((70.0 + x) * core::f32::consts::TAU / 450.0) * 5.0;
        let slope = (self.local / 300.0).min(1.0) * -23.0;
        self.body.x = MARCH_ROOT.0 + self.local;
        self.body.y = MARCH_ROOT.1 + wave(self.local) - sinf(0.977_384_4) * 5.0 + slope;
    }

    /// Escala de `squeezeDistance` (solo el dibujo y el ancho del lider).
    pub fn scale(&self) -> f32 {
        if self.mode == JUMP { 1.0 } else { (self.local / SQUEEZE).clamp(0.0, 1.0) }
    }

    /// Altura del collider: `m_Offset.y` de los clips de caminar, `jump_start` (20 -> 0) y `jump_loop` (15).
    fn offset_y(&self) -> f32 {
        if self.mode != JUMP {
            MARCH_DY
        } else if self.t < JUMP_START {
            (20.0 * (1.0 - self.t * 24.0)).max(0.0)
        } else {
            15.0
        }
    }

    /// Centro y radio de su collider.
    pub fn circle(&self) -> (f32, f32, f32) {
        (self.body.x, self.body.y + self.offset_y(), MARCH_R)
    }

    /// Centro y semiejes del collider del lider.
    pub fn leader_box(&self) -> (f32, f32, f32, f32) {
        (self.body.x, self.body.y + LEADER_DY, LEADER_HALF.0 * self.scale(), LEADER_HALF.1)
    }
}

/// `jump_cr`: de 100 angulos y rapideces, la que pasa mas cerca del jugador.
fn best_launch(p: &props::Marchers, dx: f32, dy: f32) -> (f32, f32) {
    let (mut best, mut vel) = (f32::MAX, (0.0, 0.0));
    for i in 0..100 {
        let k = i as f32 * 0.01;
        let angle = p.jump_angle.0 + (p.jump_angle.1 - p.jump_angle.0) * k;
        let speed = p.jump_speed.0 + (p.jump_speed.1 - p.jump_speed.0) * k;
        let rad = angle * (core::f32::consts::PI / 180.0);
        let v = (cosf(rad) * speed, sinf(rad) * speed);
        if v.0 <= 0.0 {
            continue;
        }
        let t = dx.abs() / v.0;
        let miss = (dy - (v.1 * t - 0.5 * p.gravity * t * t)).abs();
        if miss < best {
            (best, vel) = (miss, v);
        }
    }
    vel
}

impl GrimState {
    /// `StartFireMarchers` + `fire_cr`.
    pub(super) fn enter_marchers(&mut self, rng: &mut u32) {
        let p = self.props().marchers;
        self.leader_in = LEADER_WAIT;
        self.spawn_in = uwait(p.spawn_delay);
        self.jump_in = uwait(rand_range(rng, p.jump_delay.0, p.jump_delay.1));
        self.breath = Breath::default();
    }

    pub(super) fn spawn_marcher(&mut self, kind: u8) {
        let mut m = Marcher { kind, ..Marcher::default() };
        m.place();
        self.marchers.add(m);
    }

    /// Nacen y piden saltar (solo mientras la fase 2 esta en marcha).
    pub(super) fn drive_marchers(&mut self, rng: &mut u32, dt: f32) {
        let p = self.props().marchers;
        if self.leader_in > 0.0 {
            self.leader_in -= dt;
            if self.leader_in <= 0.0 {
                self.spawn_marcher(LEADER);
            }
        }
        self.spawn_in -= dt;
        if self.spawn_in <= 0.0 {
            // tres prefabs al azar: solo el B salta
            let kind = if rand_int(rng, 0, 3) == 1 { JUMPER } else { PLAIN };
            self.spawn_marcher(kind);
            self.spawn_in += uwait(p.spawn_delay);
        }
        self.jump_in -= dt;
        if self.jump_in <= 0.0 {
            let can = |m: &Marcher| {
                let ahead = m.local + (IDLE_CYCLE - m.age % IDLE_CYCLE) * p.speed;
                m.kind == JUMPER && m.mode == WALK && ahead > p.jump_x.0 && ahead < p.jump_x.1
            };
            let n = self.marchers.active().iter().filter(|m| can(m)).count();
            if n > 0 {
                let pick = rand_int(rng, 0, n as i32) as usize;
                if let Some(m) = self.marchers.active_mut().iter_mut().filter(|m| can(m)).nth(pick) {
                    (m.mode, m.t) = (READY, 0.0);
                }
                self.jump_in = uwait(rand_range(rng, p.jump_delay.0, p.jump_delay.1));
            }
        }
    }

    pub(super) fn step_marchers(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props().marchers;
        for m in self.marchers.active_mut().iter_mut().filter(|m| m.kind != 0) {
            m.t += dt;
            m.age += dt;
            match m.mode {
                WALK => m.local += p.speed * dt,
                READY => {
                    m.local += p.speed * dt;
                    if m.age % IDLE_CYCLE < dt {
                        (m.mode, m.t) = (CROUCH, 0.0);
                    }
                }
                CROUCH => {
                    let before = m.t - dt;
                    if m.t <= SLOW {
                        m.local += p.speed * dt * Ease::InOutSine.apply(1.0 - m.t / SLOW);
                    } else if before <= SLOW {
                        m.launch = best_launch(&p, player.0 - m.body.x, player.1 - m.body.y);
                        if player.0 < m.body.x {
                            m.launch.0 = -m.launch.0;
                        }
                    }
                    if m.t >= SLOW + uwait(p.crouch) + JUMP_START {
                        (m.mode, m.t) = (JUMP, 0.0);
                        (m.body.vx, m.body.vy) = m.launch;
                        m.body.x += if m.body.vx < 0.0 { -JUMP_DX } else { JUMP_DX };
                    }
                }
                _ => {
                    let fall = Motion::Gravity { gravity: p.gravity, restitution: 0.0, bounces: 0 };
                    m.body.step(&fall, player, -2000.0, dt);
                    if m.body.y <= -400.0 {
                        m.kind = 0;
                    }
                    continue;
                }
            }
            m.place();
            if m.body.x >= 740.0 {
                m.kind = 0;
            }
        }
    }

    /// `fire_cr`: `F` suelta fuego tras el aviso, `S` solo humo.
    pub(super) fn step_breath(&mut self, rng: &mut u32, dt: f32) {
        const PATTERN: &str = "F,S,F,F,S,F,S,F,F,F,S,F,S,F,S,F,F,S";
        let b = &mut self.breath;
        b.t -= dt;
        if b.t > 0.0 {
            return;
        }
        let n = PATTERN.split(',').count();
        let fire = PATTERN.split(',').nth(b.at as usize % n) == Some("F");
        (b.stage, b.t) = match b.stage {
            BREATH_IDLE => (BREATH_WARN, BREATH_WARN_SECS),
            BREATH_WARN if fire => (BREATH_FIRE, uwait(rand_range(rng, 0.25, 1.75))),
            BREATH_WARN => (BREATH_SMOKE, uwait(rand_range(rng, 0.66, 1.32))),
            _ => {
                b.at = (b.at + 1) % n as u8;
                (BREATH_IDLE, BREATH_REST)
            }
        };
    }
}

pub const BREATH_IDLE: u8 = 0;
pub const BREATH_WARN: u8 = 1;
pub const BREATH_FIRE: u8 = 2;
pub const BREATH_SMOKE: u8 = 3;
const BREATH_WARN_SECS: f32 = 16.0 / 60.0;
/// De que se apaga al siguiente aviso (215844: 33-48 cuadros, lo comun 41).
const BREATH_REST: f32 = 41.0 / 60.0;
/// Collider de `Fire`: centro y semiejes en el mundo.
pub const BREATH_BOX: (f32, f32, f32, f32) = (-382.0, 107.0, 17.0, 195.0);

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Breath {
    pub stage: u8,
    at: u8,
    /// Segundos que le quedan a la etapa.
    pub t: f32,
}
