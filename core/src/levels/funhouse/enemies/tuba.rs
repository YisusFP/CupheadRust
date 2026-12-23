//! FunhousePlatformingLevelTuba: se asoma, suelta la onda "BWAA" hacia la izquierda y vuelve. Las notas son hijas
//! de la tuba (la siguen en y).

use super::*;
use crate::levels::funhouse::game::game;

/// (x, startPos.y, endPos.y, localScale.y < 0) de las 3 tubas.
pub const TUBAS: [(f32, f32, f32, bool); 3] =
    [(16532.8, 32.0, -159.0, false), (18771.8, 295.0, 410.0, true), (20410.8, 31.0, -84.0, false)];
/// BoxCollider2D 200.6x466.7 offset (73.7, -83.2).
pub const BODY_OFF: (f32, f32) = (73.7, -83.2);
pub const BODY_HW: f32 = 100.3;
pub const BODY_HH: f32 = 233.35;
/// root respecto a la tuba.
const ROOT: (f32, f32) = (-99.0, 135.0);
pub const HP: f32 = 100.0;
const INITIAL_DELAY: f32 = 2.0;
/// Tuba_Idle: el ataque solo empieza al cerrar una vuelta (Steam: 8 de 8 ataques).
const IDLE: f32 = 0.5417;
/// Tuba_Anti, y la vuelta de Tuba_Attack; al acabar shoot_cr se cierra la vuelta y sigue Tuba_Finish.
const ANTI: f32 = 0.875;
const ATTACK_LOOP: f32 = 0.1667;
const FINISH: f32 = 0.1667;
const MOVE_TIME: f32 = 1.0;
const SPEED: f32 = 1100.0;
const COUNT: u8 = 5;
/// shoot_cr: BW, cinco A y EXCLAIM con su espera (Steam: Tuba_Attack dura 70 cuadros, 7 vueltas).
const SHOOTING: f32 = BW_DELAY + A_DELAY * (COUNT as f32 + 1.0);
const LOOPS: f32 = 7.0;
/// Ancho del sprite del proyectil (319) / 1.4 y / 2 entre velocidad.
const BW_DELAY: f32 = 319.0 / 1.4 / SPEED;
const A_DELAY: f32 = 319.0 / 2.0 / SPEED;
/// BoxCollider2D de Bwaa_Projectile.
pub const NOTE_HW: f32 = 136.9;
pub const NOTE_HH: f32 = 51.6;
pub const N_NOTES: usize = 16;
const SLIDE_TIME: f32 = 3.0;

pub const TS_WAIT_SCREEN: u8 = 0;
pub const TS_IDLE: u8 = 1;
pub const TS_ANTI: u8 = 2;
pub const TS_ATTACK: u8 = 3;
pub const TS_DYING: u8 = 4;
pub const TS_GONE: u8 = 5;

#[derive(Clone, Copy)]
pub struct Tuba {
    pub st: u8,
    pub t: f32,
    pub y: f32,
    pub hp: f32,
    /// Notas emitidas en este ataque (BW, A x 5, EXCLAIM) y tiempo hasta la siguiente.
    pub n: u8,
    pub next: f32,
    pub die_y: f32,
    /// Reloj de Tuba_Idle.
    pub idle: f32,
    /// Capa FX: Attack_A o Attack_B.
    pub fx_b: bool,
}

/// Estado del Animator que toca dibujar.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Pose {
    Idle,
    Anti,
    Attack,
    Finish,
    Death,
}

impl Tuba {
    pub fn pose(&self) -> (Pose, f32) {
        let end = ATTACK_LOOP * LOOPS;
        match self.st {
            TS_ANTI => (Pose::Anti, self.t),
            TS_ATTACK if self.t < end => (Pose::Attack, self.t),
            TS_ATTACK if self.t < end + FINISH => (Pose::Finish, self.t - end),
            TS_DYING | TS_GONE => (Pose::Death, self.t),
            _ => (Pose::Idle, self.idle),
        }
    }

    /// La capa FX se apaga en cuanto isAttacking pasa a false.
    pub fn blowing(&self) -> bool {
        self.st == TS_ATTACK && self.t < SHOOTING
    }
}

#[derive(Clone, Copy)]
pub struct Note {
    pub on: bool,
    /// 0 BW, 1..3 A1..A3, 4 EXCLAIM.
    pub kind: u8,
    pub tuba: u8,
    pub x: f32,
    /// y de su tuba: la siguen mientras vive.
    pub y: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Tubas {
    pub list: [Tuba; 3],
    pub notes: [Note; N_NOTES],
}

pub fn init() -> Tubas {
    let mut list =
        [Tuba { st: TS_WAIT_SCREEN, t: 0.0, y: 0.0, hp: HP, n: 0, next: 0.0, die_y: 0.0, idle: 0.0, fx_b: false }; 3];
    for (s, d) in list.iter_mut().zip(TUBAS.iter()) {
        s.y = d.1;
    }
    Tubas { list, notes: [Note { on: false, kind: 0, tuba: 0, x: 0.0, y: 0.0, t: 0.0 }; N_NOTES] }
}

pub fn body(s: &Tuba, k: usize) -> Option<(f32, f32, f32, f32)> {
    let d = TUBAS[k];
    let oy = if d.3 { -BODY_OFF.1 } else { BODY_OFF.1 };
    (s.st != TS_GONE).then_some((d.0 + BODY_OFF.0, s.y + oy, BODY_HW, BODY_HH))
}

/// transform de la nota (`root` de su tuba).
pub fn note_pos(n: &Note) -> (f32, f32) {
    (n.x, n.y + if TUBAS[n.tuba as usize].3 { -ROOT.1 } else { ROOT.1 })
}

pub fn note_box(n: &Note) -> (f32, f32, f32, f32) {
    let (x, y) = note_pos(n);
    (x - 2.55, y - 3.5, NOTE_HW, NOTE_HH)
}

/// Lerp(actual, destino, t / time) acumulado, como attack_cr.
fn toward(y: f32, to: f32, t: f32) -> f32 {
    y + (to - y) * (t / MOVE_TIME).clamp(0.0, 1.0)
}

pub fn update(state: &mut GameState, dt: f32) {
    let v = view_of(state);
    let en = &mut game(state).en;
    let Tubas { list, notes } = &mut en.tubas;
    for (k, s) in list.iter_mut().enumerate() {
        let (x, start, end, reversed) = TUBAS[k];
        let on_screen = x <= v.xmax + 50.0 && x >= v.xmin - 50.0;
        s.idle += dt;
        let turned = s.idle >= IDLE;
        if turned {
            s.idle -= IDLE;
        }
        match s.st {
            TS_WAIT_SCREEN => {
                if x <= v.xmax + 50.0 {
                    (s.st, s.t) = (TS_IDLE, INITIAL_DELAY);
                }
            }
            TS_IDLE => {
                s.t -= dt;
                if s.t <= 0.0 && on_screen && turned {
                    (s.st, s.t) = (TS_ANTI, s.idle);
                }
            }
            TS_ANTI => {
                s.t += dt;
                if s.t >= ANTI {
                    (s.st, s.t, s.n, s.next) = (TS_ATTACK, 0.0, 0, 0.0);
                    s.fx_b = coin(&mut en.fx_rng);
                    en.sfx |= SFX_TUBA_ATTACK;
                }
            }
            TS_ATTACK => {
                s.t += dt;
                s.y = if s.t < MOVE_TIME { toward(s.y, end, s.t) } else { toward(s.y, start, s.t - MOVE_TIME) };
                s.next -= dt;
                if s.n < COUNT + 2 && s.next <= 0.0 {
                    let kind = match s.n {
                        0 => 0,
                        n if n <= COUNT => 1 + (next(&mut en.rng) % 3) as u8,
                        _ => 4,
                    };
                    if let Some(n) = notes.iter_mut().find(|n| !n.on) {
                        *n = Note { on: true, kind, tuba: k as u8, x: x + ROOT.0, y: s.y, t: 0.0 };
                    }
                    s.next = if s.n == 0 { BW_DELAY } else { A_DELAY };
                    s.n += 1;
                }
                if s.t >= 2.0 * MOVE_TIME {
                    s.y = start;
                    s.idle = 2.0 * MOVE_TIME - ATTACK_LOOP * LOOPS - FINISH;
                    (s.st, s.t) = (TS_IDLE, range(&mut en.rng, 2.0, 3.0));
                }
            }
            TS_DYING => {
                s.t += dt;
                let to = if reversed { 1220.0 } else { -860.0 };
                s.y = s.die_y + (to - s.die_y) * (s.t / SLIDE_TIME).min(1.0);
                if s.t >= SLIDE_TIME {
                    s.st = TS_GONE;
                }
            }
            _ => {}
        }
    }
    for n in notes.iter_mut().filter(|n| n.on) {
        n.x -= SPEED * dt;
        n.t += dt;
        let s = &list[n.tuba as usize];
        if s.st < TS_DYING {
            n.y = s.y;
        }
        if n.x < v.xmin - 200.0 {
            n.on = false;
        }
    }
}

pub fn die(s: &mut Tuba) {
    (s.st, s.t, s.die_y) = (TS_DYING, 0.0, s.y);
}
