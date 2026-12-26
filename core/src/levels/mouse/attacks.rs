//! Las tres acciones de la lata (catapulta, canon de cherry bombs y embestida) y la salida hacia la fase 2.
//! Los cuadros entre eventos salen de `trace_mouse_20261221_222917` (entre parentesis).
use super::boxes;
use super::can::CAN_Y;
use super::*;

// Las pausas de los parries (`tick_paused` de la traza) no cuentan: el juego esta detenido.
/// Catapulta: primera bomba de la palanca (61 -> 270) y cada cuantos cuadros se repite (270 -> 461, 11 en pausa).
pub const CATAPULT_FIRE: u16 = 209;
pub const CATAPULT_PERIOD: u16 = 180;
/// Del ultimo disparo a la siguiente accion: fin del clip, `repeatDelay`, salida y `hesitate` (461 -> 664, 22 en pausa).
const CATAPULT_TAIL: u16 = 181;
const CATAPULT_SHOTS: u8 = 2;
pub const CATAPULT_OVER: u16 = CATAPULT_FIRE + CATAPULT_PERIOD * (CATAPULT_SHOTS as u16 - 1) + CATAPULT_TAIL;
/// Del patron al primer token del canon (`Cannon_Start`).
const CANNON_START: u16 = 43;
/// Del ultimo cherry al fin de `Cannon_End` (1696 -> 1801), sin contar `hesitate`.
const CANNON_END: u16 = 105;
/// `StartDashMove` (cuadro 147.5 de `Dash_Start`; la lata sale 152 cuadros despues: 828 -> 980).
pub const DASH_GO: u16 = 152;
/// `DashFlipX` (117.5) y fin de `Dash_End` (125).
const DASH_FLIP: u16 = 117;
pub const DASH_END: u16 = 125;
/// `OnExplodedAnim` (122.5): aparece la repisa.
pub const SHELF_AT: u16 = 122;

#[repr(C, u8)]
#[derive(Clone, Copy)]
pub enum Action {
    Idle,
    /// `shot` = tiros ya hechos.
    Catapult {
        shot: u8,
    },
    /// `at` = cuadro del siguiente paso; `left` = bombas que quedan del token `P` en curso.
    Cherry {
        list: u8,
        token: u8,
        left: u8,
        at: u16,
    },
    /// Espera a que el ultimo cherry termine.
    CherryEnd,
    DashHome,
    DashStart,
    DashRun,
    DashEnd,
    Leave,
    Center,
    Explode,
}

pub fn cherry(p: &Props, rng: &mut u32) -> Action {
    Action::Cherry { list: rand_int(rng, 0, p.cherry.len() as i32) as u8, token: 0, left: 0, at: CANNON_START }
}

/// `Dash`: los dos resortes saltan desde arriba de la lata en cuanto se elige el patron (664).
pub fn launch_springs(can: &can::Can, p: &Props, springs: &mut [Spring; 2], rng: &mut u32) {
    for (i, s) in springs.iter_mut().enumerate() {
        let (vx, vy) = (p.spring_vx[i], p.spring_vy[i]);
        let vx = rand_range(rng, vx.0, vx.1) * can.scale;
        s.launch(can.x, CAN_Y + 200.0, vx, rand_range(rng, vy.0, vy.1));
    }
}

/// El token `n` de una lista "D:0.4, P:2,..." como (letra, numero).
pub fn token(list: &str, n: usize) -> Option<(u8, f32)> {
    let t = list.split(',').nth(n)?.trim();
    let letter = *t.as_bytes().first()?;
    let value = t.get(1..)?.trim_start_matches(':');
    Some((letter, value.parse().unwrap_or(0.0)))
}

/// `FireCatapult`: abanico de una lista al azar; `g` es la rosa.
fn fire_catapult(can: &can::Can, p: &Props, shots: &mut Pool<Proj, N_SHOTS>, rng: &mut u32) {
    let text = p.catapult[rand_int(rng, 0, p.catapult.len() as i32) as usize].as_bytes();
    let base = if can.scale > 0.0 { 165.0 } else { -45.0 };
    let step = p.catapult_spread / (text.len().max(2) - 1) as f32;
    let (x, y) = (can.x - 33.0 * can.scale, CAN_Y + 306.0);
    for (i, c) in text.iter().enumerate() {
        let a = (base + step * i as f32) * (core::f32::consts::PI / 180.0);
        let (vx, vy) = (cosf(a) * p.catapult_speed, sinf(a) * p.catapult_speed);
        let variant = match c.to_ascii_lowercase() {
            b'n' => 1,
            b'g' => 2,
            b'p' => 3,
            b'c' => 4,
            _ => 0,
        };
        let kind = if variant == 2 { 2 } else { 1 };
        shots.add(Proj { kind, tag: shots::CATAPULT, bounces: variant, x, y, vx, vy, r: 20.0, ..Proj::default() });
    }
}

fn fire_cherry(can: &mut can::Can, p: &Props, cherries: &mut Pool<Cherry, N_CHERRIES>, rng: &mut u32) {
    can.fired = 0;
    let vx = rand_range(rng, p.cherry_vx.0, p.cherry_vx.1) * can.scale;
    let vy = rand_range(rng, p.cherry_vy.0, p.cherry_vy.1);
    cherries.add(Cherry::bomb(can.x - 91.0 * can.scale, CAN_Y + 260.0, vx, vy));
}

/// Un cuadro de la accion (`can.t` ya cuenta este cuadro).
pub fn step(
    can: &mut can::Can,
    p: &Props,
    shots: &mut Pool<Proj, N_SHOTS>,
    cherries: &mut Pool<Cherry, N_CHERRIES>,
    springs: &mut [Spring; 2],
    fx: &mut Effects,
    rng: &mut u32,
) {
    let t = can.t;
    match can.action {
        Action::Idle => {}
        Action::Catapult { shot } => {
            if shot < CATAPULT_SHOTS && t >= CATAPULT_FIRE + CATAPULT_PERIOD * shot as u16 {
                fire_catapult(can, p, shots, rng);
                can.action = Action::Catapult { shot: shot + 1 };
            } else if t >= CATAPULT_OVER {
                can.action = Action::Idle;
            }
        }
        Action::Cherry { list, token: n, left, at } => {
            if t < at {
                return;
            }
            let delay = frames(p.cherry_delay);
            can.action = if left > 0 {
                fire_cherry(can, p, cherries, rng);
                let wait = if left > 1 { delay + 1 } else { 1 };
                Action::Cherry { list, token: n + (left == 1) as u8, left: left - 1, at: t + wait }
            } else {
                match token(p.cherry[list as usize], n as usize) {
                    Some((b'D', secs)) => Action::Cherry { list, token: n + 1, left: 0, at: t + frames(secs) + 1 },
                    Some((_, count)) => Action::Cherry { list, token: n, left: count as u8, at: t + delay },
                    None => {
                        can.t = 1; // el ultimo cherry salio el cuadro anterior
                        Action::CherryEnd
                    }
                }
            };
        }
        Action::CherryEnd => {
            if t >= CANNON_END + frames(p.cherry_hesitate) + 2 {
                can.action = Action::Idle;
            }
        }
        Action::DashHome => {
            if !can.sweep.on {
                (can.action, can.t) = (Action::DashStart, 0);
            }
        }
        Action::DashStart => {
            if t >= DASH_GO {
                (can.action, can.t) = (Action::DashRun, 0);
            }
        }
        Action::DashRun => {
            let from = can::EDGE * can.scale;
            let to = -450.0 * can.scale;
            let k = (t as f32 * DT / p.dash_time).min(1.0);
            can.x = from + (to - from) * Ease::InSine.apply(k);
            for s in springs.iter_mut() {
                if s.run_over(boxes::CAN_BODY_DASH, can.x, CAN_Y) {
                    fx.add(FxKind::Puff, 0, s.x, s.y);
                }
            }
            if k >= 1.0 {
                (can.action, can.t) = (Action::DashEnd, 0);
            }
        }
        Action::DashEnd => {
            if t == DASH_FLIP {
                can.x += 40.0 * can.scale;
                can.scale = -can.scale;
            } else if t >= DASH_END + frames(p.dash_hesitate) + 5 {
                can.action = Action::Idle;
            }
        }
        Action::Leave => {
            if !can.sweep.on {
                can.center(p.can_speed);
                can.action = Action::Center;
            }
        }
        Action::Center => {
            if !can.sweep.on {
                (can.action, can.t) = (Action::Explode, 0);
            }
        }
        Action::Explode => {}
    }
}
