//! Fase 1: el policia (`BeeLevelSecurityGuard`), sus bombas de miel (`SecurityGuardBomb`) y las obreras (`Grunt`).
//!
//! Calibrado contra 222556: espera 1 s en x = 942 y avanza 5 px por cuadro, el ataque dura 113 cuadros y la bomba
//! sale en el 63, gira en 18 cuadros en x = ±492.75, y al cambiar de estado se despide 2 s antes de irse volando.
//! La bomba avanza (50, 100) en 0.3 s, espera 1 s, avisa 2 s y revienta. Las obreras nacen en x = ±840 cada 4 s.
use super::platforms::PIT_Y;
use super::*;

pub const N_BOMBS: usize = 3;
pub const N_BITS: usize = 16;
pub const N_GRUNTS: usize = 6;

const START: (f32, f32) = (942.0, -126.0);
const FIRST_MOVE: u16 = 59;
const TURN_AT: f32 = 490.0;
const TURN: u16 = 18;
const ATTACK: u16 = 113;
const THROW: u16 = 63;
const LEAVE: u16 = 120;
const OUT: f32 = 1280.0;
pub const GUARD_R: f32 = 120.0;
/// Su `LevelBossDeathExploder`: `offset` y `radius`.
const BLAST_OFFSET: (f32, f32) = (-45.0, 30.0);
pub const BLAST_R: f32 = 140.0;
pub const BOMB_R: f32 = 37.34;
pub const BIT_R: f32 = 18.0;
pub const GRUNT_R: f32 = 64.0;
pub const BOMB_TWEEN: u16 = 18;
/// Alturas de `gruntRoots`.
const GRUNT_Y: [f32; 4] = [250.0, 100.0, -50.0, -150.0];
const GRUNT_PATH: [u8; 6] = [0, 1, 2, 3, 2, 1];
const FIRST_GRUNT: u16 = 240;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum Step {
    Wait,
    Move,
    Turn,
    Attack,
    Leave,
    Fly,
    Gone,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Guard {
    pub x: f32,
    pub y: f32,
    /// 1 = mira a la izquierda (`scale.x`).
    pub side: f32,
    pub step: Step,
    pub t: u16,
    /// Cuadros que faltan para el proximo ataque.
    pub next: u16,
}

impl Guard {
    pub fn new() -> Self {
        Guard { x: START.0, y: START.1, side: 1.0, step: Step::Wait, t: 0, next: 0 }
    }

    pub fn on_screen(&self) -> bool {
        self.step != Step::Gone
    }

    /// Centro del collider; `None` mientras se va (lo apaga) o ya se fue.
    pub fn circle(&self) -> Option<(f32, f32, f32)> {
        let solid = !matches!(self.step, Step::Leave | Step::Fly | Step::Gone);
        solid.then_some((self.x - 9.0 * self.side, self.y + 30.0, GUARD_R))
    }

    /// Donde estalla mientras se despide.
    pub fn blast_center(&self) -> Option<(f32, f32)> {
        (self.step == Step::Leave).then_some((self.x + BLAST_OFFSET.0, self.y + BLAST_OFFSET.1))
    }

    fn enter(&mut self, step: Step) {
        (self.step, self.t) = (step, 0);
    }
}

/// Bomba de miel hasta que revienta.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Bomb {
    pub alive: bool,
    /// Hacia donde salio (±1).
    pub dir: i8,
    pub t: u16,
    pub x0: f32,
    pub y0: f32,
}

impl Slot for Bomb {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Bomb {
    pub fn pos(&self) -> (f32, f32) {
        let k = Ease::OutSine.apply((f32::from(self.t) / f32::from(BOMB_TWEEN)).min(1.0));
        (self.x0 + 50.0 * f32::from(self.dir) * k, self.y0 + 100.0 * k)
    }

    pub fn circle(&self) -> (f32, f32, f32) {
        let (x, y) = self.pos();
        (x, y - 15.0, BOMB_R)
    }
}

/// Obrera: al morir suelta el maletin (inofensivo, solo se dibuja).
/// Candidato a LevelKit: un `Minion` con direccion y sin gravedad.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Grunt {
    pub alive: bool,
    pub dir: i8,
    pub x: f32,
    /// Altura de la raiz; el collider va 10 px abajo.
    pub y: f32,
    pub hp: f32,
    pub flash: f32,
    /// Cuadros de maletin (0 = todavia viva).
    pub case_t: u16,
}

impl Slot for Grunt {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GruntLine {
    pub wait: u16,
    at: u8,
}

impl GruntLine {
    pub fn new(rng: &mut u32) -> Self {
        GruntLine { wait: FIRST_GRUNT, at: rand_int(rng, 0, GRUNT_PATH.len() as i32) as u8 }
    }
}

impl BeeState {
    pub(super) fn step_guard(&mut self, rng: &mut u32, dt: f32) {
        let p = &self.props().guard;
        let leave = self.life.phase > 0;
        let delay = |rng: &mut u32| (rand_range(rng, p.attack_delay.0, p.attack_delay.1) * 60.0) as u16;
        let g = &mut self.guard;
        if g.step == Step::Gone {
            return;
        }
        if leave && !matches!(g.step, Step::Leave | Step::Fly) {
            g.enter(Step::Leave);
        }
        g.t = g.t.saturating_add(1);
        match g.step {
            Step::Wait => {
                if g.t >= FIRST_MOVE {
                    g.next = delay(rng);
                    g.enter(Step::Move);
                }
            }
            Step::Move => {
                if g.next == 0 {
                    g.enter(Step::Attack);
                    return;
                }
                g.next -= 1;
                g.x -= p.speed * g.side * dt;
                if (g.side > 0.0 && g.x <= -TURN_AT) || (g.side < 0.0 && g.x >= TURN_AT) {
                    g.enter(Step::Turn);
                }
            }
            Step::Turn => {
                g.next = g.next.saturating_sub(1);
                if g.t >= TURN {
                    g.side = -g.side;
                    g.enter(Step::Move);
                }
            }
            Step::Attack => {
                if g.t == THROW {
                    let dir = -g.side as i8;
                    let bomb = Bomb { alive: true, dir, t: 0, x0: g.x - 134.0 * g.side, y0: g.y + 88.0 };
                    self.bombs.add(bomb);
                }
                if g.t >= ATTACK {
                    g.next = delay(rng);
                    g.enter(Step::Move);
                }
            }
            Step::Leave => {
                if g.t >= LEAVE {
                    g.enter(Step::Fly);
                }
            }
            Step::Fly => {
                g.x -= p.speed * g.side * dt;
                if g.x.abs() > OUT {
                    g.enter(Step::Gone);
                }
            }
            Step::Gone => {}
        }
    }

    pub(super) fn step_bombs(&mut self, dt: f32) {
        let p = &self.props().guard;
        for bit in self.bits.active_mut().iter_mut().filter(|b| b.kind != 0) {
            bit.step(&Motion::Linear, (0.0, 0.0), PIT_Y, dt);
            if bit.x.abs() > 900.0 || bit.y.abs() > 650.0 {
                bit.kind = 0;
            }
        }
        for i in 0..self.bombs.used() {
            let mut b = self.bombs[i];
            if !b.alive {
                continue;
            }
            b.t += 1;
            // Steam 222556: lanzada en f238 y estalla en f439 (201 cuadros; `b.t` ya avanza el mismo cuadro de lanzamiento).
            if b.t >= BOMB_TWEEN + p.idle + p.warning + 2 {
                b.alive = false;
                let (x, y) = b.pos();
                self.scenery.add(FxKind::Blast, x, y);
                for k in 0..p.children {
                    let (ux, uy) = rotate(1.0, 0.0, 360.0 * f32::from(k) / f32::from(p.children));
                    let (vx, vy) = (ux * p.child_speed, uy * p.child_speed);
                    let kind = if k % 2 == 1 { 2 } else { 1 };
                    self.bits.add(Proj { kind, x, y, vx, vy, r: BIT_R, ttl: 10.0, ..Proj::default() });
                }
            }
            self.bombs[i] = b;
        }
        self.bombs.trim();
        self.bits.trim();
    }

    pub(super) fn step_grunts(&mut self, player_x: f32, dt: f32) {
        let p = &self.props().grunts;
        for g in self.grunts.active_mut().iter_mut().filter(|g| g.alive) {
            if g.case_t > 0 {
                // maletin (`BeeLevelGruntBriefcase`): sigue a 200 px/s; sube 0.5 s y baja 0.5 s con easeOutSine, luego -1500.
                let secs = f32::from(g.case_t - 1) / 60.0;
                g.case_t += 1;
                g.x += 200.0 * f32::from(g.dir) * dt;
                g.y += if secs < 0.5 {
                    1500.0 * (1.0 - Ease::OutSine.apply(secs * 2.0))
                } else if secs < 1.0 {
                    -1500.0 * Ease::OutSine.apply((secs - 0.5) * 2.0)
                } else {
                    -1500.0
                } * dt;
            } else {
                g.x += p.speed * f32::from(g.dir) * dt;
            }
            g.flash = (g.flash - dt).max(0.0);
            if g.y < -720.0 || g.x.abs() > OUT {
                g.alive = false;
            }
        }
        self.grunts.trim();
        if self.grunt_line.wait == 0 {
            return;
        }
        self.grunt_line.wait -= 1;
        if self.grunt_line.wait > 0 {
            return;
        }
        let dir: i8 = if player_x > 0.0 { 1 } else { -1 };
        let at = self.grunt_line.at as usize % GRUNT_PATH.len();
        let y = GRUNT_Y[GRUNT_PATH[at] as usize];
        self.grunts.add(Grunt { alive: true, dir, x: -840.0 * f32::from(dir), y, hp: p.hp, flash: 0.0, case_t: 0 });
        self.grunt_line.at = ((at + 1) % GRUNT_PATH.len()) as u8;
        // tras el primer cambio de estado el `delay` pasa a ser de horas: no nace ninguna mas
        self.grunt_line.wait = if self.life.phase == 0 { p.every } else { 0 };
    }
}
