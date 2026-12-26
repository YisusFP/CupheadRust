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
const SPRING_COOLDOWN: u16 = 24;

/// `kind` de un `Cherry`.
pub const BOMB: u8 = 1;
pub const BURST: u8 = 2;
pub const CHILD: u8 = 3;
/// La bomba revienta al bajar de `Ground + 60`; los hijos nacen en el cuadro 5 y desaparece en el 15.
const BURST_Y: f32 = FLOOR + 60.0;
const BURST_SPAWN: u16 = 5;
const BURST_END: u16 = 15;
/// Hijos: 40 px bajo la bomba; caja de 176.9x55 a escala 0.6, desplazada 84x0.6 hacia atras (f1458).
pub const CHILD_DROP: f32 = 40.0;
/// Hacia la derecha va girado 180 grados (escala -0.6 en los dos ejes), asi que tambien se invierte `dy`.
pub const CHILD_BOX: Rel = (50.4, 2.9, 53.07, 16.5);
pub const BOMB_RADIUS: f32 = 37.89;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Cherry {
    pub kind: u8,
    /// Cuadros en esta forma.
    pub clock: u16,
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

/// Clip del Animator de un resorte.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum SpringClip {
    #[default]
    Off,
    /// Dando vueltas en el aire.
    Flip,
    Land,
    Boil,
    /// Acaba de lanzar al jugador.
    Launch,
    /// Lo aplasto la lata.
    Death,
}

/// Cuadros de los clips que solo se ven una vez.
const LAND: u16 = 28;
const LAUNCH: u16 = 18;
const DEATH: u16 = 37;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Spring {
    pub clip: SpringClip,
    /// Cuadros en el clip.
    pub t: u16,
    /// Cuadros de `coolDown` tras un parry.
    pub cool: u16,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
}

impl Spring {
    pub fn launch(&mut self, x: f32, y: f32, vx: f32, vy: f32) {
        *self = Spring { clip: SpringClip::Flip, x, y, vx, vy, ..Spring::default() };
    }

    pub fn clear(&mut self) {
        *self = Spring::default();
    }

    pub fn on(&self) -> bool {
        self.clip != SpringClip::Off
    }

    fn play(&mut self, clip: SpringClip) {
        (self.clip, self.t) = (clip, 0);
    }

    pub fn parryable(&self) -> bool {
        self.on() && self.cool == 0 && self.clip != SpringClip::Death
    }

    /// `OnParryPostPause`: en el aire no cambia de clip.
    pub fn parried(&mut self) {
        self.cool = SPRING_COOLDOWN;
        if self.clip != SpringClip::Flip {
            self.play(SpringClip::Launch);
        }
    }

    /// La lata que embiste aplasta el resorte ya posado. Devuelve si acaba de hacerlo.
    pub fn run_over(&mut self, body: Rel, x: f32, y: f32) -> bool {
        if !matches!(self.clip, SpringClip::Land | SpringClip::Boil | SpringClip::Launch) {
            return false;
        }
        let (sx, sy) = (self.x + SPRING_BOX.0, self.y + SPRING_BOX.1);
        let hit = box_box(sx, sy, SPRING_BOX.2, SPRING_BOX.3, x + body.0, y + body.1, body.2, body.3);
        if hit {
            self.play(SpringClip::Death);
        }
        hit
    }

    fn step(&mut self) {
        self.cool = self.cool.saturating_sub(1);
        self.t = self.t.wrapping_add(1);
        match self.clip {
            SpringClip::Off | SpringClip::Boil => {}
            SpringClip::Flip => {
                self.x += self.vx * DT;
                self.y += self.vy * DT;
                self.vy -= SPRING_GRAVITY * DT;
                if self.y <= SPRING_FLOOR {
                    self.y = SPRING_FLOOR;
                    self.play(SpringClip::Land);
                }
            }
            SpringClip::Land if self.t >= LAND => self.play(SpringClip::Boil),
            SpringClip::Launch if self.t >= LAUNCH => self.play(SpringClip::Boil),
            SpringClip::Death if self.t >= DEATH => self.clear(),
            _ => {}
        }
    }
}

fn step_cherries(cherries: &mut Pool<Cherry, N_CHERRIES>, fx: &mut Effects, p: &Props) {
    let mut born: [Option<(f32, f32)>; 4] = [None; 4];
    let mut n = 0;
    for c in cherries.active_mut() {
        c.clock = c.clock.wrapping_add(1);
        match c.kind {
            BOMB if c.y < BURST_Y => (c.kind, c.clock) = (BURST, 0),
            BOMB => {
                c.x += c.vx * DT;
                c.y += c.vy * DT;
                c.vy -= p.cherry_gravity * DT;
            }
            BURST => {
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
        fx.add(FxKind::Cloud, 0, x + 20.0, y + 200.0);
        for vx in [-p.cherry_child_speed, p.cherry_child_speed] {
            cherries.add(Cherry { kind: CHILD, clock: 0, x, y: y - CHILD_DROP, vx, vy: 0.0 });
        }
    }
}

/// `MouseLevelGhostMouseBall`: al tocar el suelo se parte en dos que corren a los lados.
fn step_balls(shots: &mut Pool<Proj, N_SHOTS>, fx: &mut Effects, p: &Props) {
    let mut split: [Option<Proj>; 4] = [None; 4];
    let mut n = 0;
    for s in shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
        s.x += s.vx * DT;
        s.y += s.vy * DT;
        s.t += DT;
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
        fx.add(FxKind::BallDeath, ball.kind, ball.x, ball.y);
        for vx in [-p.ghost_split, p.ghost_split] {
            // solo un lado de la bola rosa se parrea
            let kind = if ball.kind == 2 && vx > 0.0 { 2 } else { 1 };
            let bounces = (ball.kind == 2) as u8;
            shots.add(Proj { kind, tag: BALL_HALF, vx, vy: 0.0, r: 20.0, t: 0.0, bounces, ..ball });
        }
    }
}

pub fn step(g: &mut MouseState, p: &Props) {
    step_balls(&mut g.shots, &mut g.fx, p);
    step_cherries(&mut g.cherries, &mut g.fx, p);
    for s in g.springs.iter_mut().filter(|s| s.on()) {
        s.step();
    }
}
