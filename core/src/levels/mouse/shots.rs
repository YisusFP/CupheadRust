//! Proyectiles: bombas de la catapulta, cherry bombs con sus hijos, bolas de los fantasmas y los resortes.
use super::boxes::Rel;
use super::*;

/// `Proj::tag`.
pub const CATAPULT: u8 = 0;
pub const GHOST_BALL: u8 = 1;
pub const BALL_HALF: u8 = 2;

const SPRING_GRAVITY: f32 = 900.0;
/// Los resortes caen hasta `Ground + 120` (sprite en -145, f768).
pub const SPRING_FLOOR: f32 = FLOOR + 120.0;
/// Caja de `ParrySwitch` respecto a su transform: (390,-608) -> centro (441.7,-696.2).
pub const SPRING_BOX: Rel = (51.7, -88.2, 56.35, 15.75);
const SPRING_DEATH: u16 = 37;
const SPRING_COOLDOWN: u16 = 24;

/// `kind` de un `Cherry`.
pub const BOMB: u8 = 1;
pub const BURST: u8 = 2;
pub const CHILD: u8 = 3;
/// La bomba revienta al bajar de `Ground + 60`; los hijos nacen en el cuadro 5 y desaparece en el 15.
const BURST_Y: f32 = FLOOR + 60.0;
const BURST_SPAWN: u8 = 5;
const BURST_END: u8 = 15;
/// Hijos: 40 px bajo la bomba; caja de 176.9x55 a escala 0.6, desplazada 84x0.6 hacia atras (f1458).
pub const CHILD_DROP: f32 = 40.0;
pub const CHILD_BOX: Rel = (-50.4, -2.9, 53.07, 16.5);
pub const BOMB_RADIUS: f32 = 37.89;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Cherry {
    pub kind: u8,
    pub clock: u8,
    pub x: f32,
    pub y: f32,
    /// En un hijo, su sentido (+-1) va en el signo.
    pub vx: f32,
    pub vy: f32,
}

impl Slot for Cherry {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

impl Cherry {
    pub fn bomb(x: f32, y: f32, vx: f32, vy: f32) -> Self {
        Cherry { kind: BOMB, clock: 0, x, y, vx, vy }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Spring {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    /// Cuadros de `coolDown` tras un parry, y de la animacion de muerte.
    pub cool: u16,
    pub dying: u16,
}

impl Spring {
    pub fn launch(&mut self, x: f32, y: f32, vx: f32, vy: f32) {
        *self = Spring { on: true, x, y, vx, vy, cool: 0, dying: 0 };
    }

    pub fn clear(&mut self) {
        *self = Spring::default();
    }

    pub fn parryable(&self) -> bool {
        self.on && self.cool == 0 && self.dying == 0
    }

    pub fn parried(&mut self) {
        self.cool = SPRING_COOLDOWN;
    }

    /// `GotRunOver`: la lata que embiste aplasta el resorte ya posado.
    pub fn run_over(&mut self, body: Rel, x: f32, y: f32) {
        if !self.on || self.dying > 0 || self.y > SPRING_FLOOR {
            return;
        }
        let (sx, sy) = (self.x + SPRING_BOX.0, self.y + SPRING_BOX.1);
        if box_box(sx, sy, SPRING_BOX.2, SPRING_BOX.3, x + body.0, y + body.1, body.2, body.3) {
            self.dying = SPRING_DEATH;
        }
    }

    fn step(&mut self) {
        if !self.on {
            return;
        }
        self.cool = self.cool.saturating_sub(1);
        if self.dying > 0 {
            self.dying -= 1;
            self.on = self.dying > 0;
            return;
        }
        if self.y <= SPRING_FLOOR && self.vy <= 0.0 {
            return;
        }
        self.x += self.vx * DT;
        self.y += self.vy * DT;
        self.vy -= SPRING_GRAVITY * DT;
        if self.y <= SPRING_FLOOR {
            (self.y, self.vx, self.vy) = (SPRING_FLOOR, 0.0, 0.0);
        }
    }
}

fn step_cherries(cherries: &mut Pool<Cherry, N_CHERRIES>, p: &Props) {
    let mut born: [Option<(f32, f32)>; 4] = [None; 4];
    let mut n = 0;
    for c in cherries.active_mut() {
        match c.kind {
            BOMB if c.y < BURST_Y => (c.kind, c.clock) = (BURST, 0),
            BOMB => {
                c.x += c.vx * DT;
                c.y += c.vy * DT;
                c.vy -= p.cherry_gravity * DT;
            }
            BURST => {
                c.clock += 1;
                if c.clock == BURST_SPAWN && n < born.len() {
                    born[n] = Some((c.x, c.y));
                    n += 1;
                }
                if c.clock >= BURST_END {
                    c.kind = 0;
                }
            }
            CHILD => {
                c.x += c.vx * DT;
                if c.x.abs() > 900.0 {
                    c.kind = 0;
                }
            }
            _ => {}
        }
    }
    cherries.trim();
    for (x, y) in born.into_iter().flatten() {
        for vx in [-p.cherry_child_speed, p.cherry_child_speed] {
            cherries.add(Cherry { kind: CHILD, clock: 0, x, y: y - CHILD_DROP, vx, vy: 0.0 });
        }
    }
}

/// `MouseLevelGhostMouseBall`: al tocar el suelo se parte en dos que corren a los lados.
fn step_balls(shots: &mut Pool<Proj, N_SHOTS>, p: &Props) {
    let mut split: [Option<Proj>; 4] = [None; 4];
    let mut n = 0;
    for s in shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
        s.x += s.vx * DT;
        s.y += s.vy * DT;
        if s.tag == GHOST_BALL && s.y < FLOOR && n < split.len() {
            split[n] = Some(*s);
            n += 1;
            s.kind = 0;
        } else if s.x.abs() > 800.0 || s.y > 520.0 || s.y < FLOOR - 250.0 {
            s.kind = 0;
        }
    }
    shots.trim();
    for ball in split.into_iter().flatten() {
        for vx in [-p.ghost_split, p.ghost_split] {
            // solo un lado de la bola rosa se parrea
            let kind = if ball.kind == 2 && vx > 0.0 { 2 } else { 1 };
            shots.add(Proj { kind, tag: BALL_HALF, vx, vy: 0.0, r: 20.0, ..ball });
        }
    }
}

pub fn step(g: &mut MouseState, p: &Props) {
    step_balls(&mut g.shots, p);
    step_cherries(&mut g.cherries, p);
    for s in &mut g.springs {
        s.step();
    }
}
