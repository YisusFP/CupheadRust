//! Plataformas de la flor: copia 1:1 de `FlowerLevelPlatform.cs` (coroutines como maquina de estados).
//! - `Start`: state Down -> SetPosition(Up) + StartDown; state Up -> SetPosition(Down) + StartUp.
//! - `down_cr`/`up_cr`: `WaitForSeconds(0)` (un cuadro) y `goTo_cr` de 3 s (easeInOutSine), luego la contraria.
//! - `goTo_cr`: fija `start`; mientras `t < time`: y = Ease(t/time), t += dt, yield; al salir fija `end`.
//! - `AddChild` (aterriza): `fall_cr` = goTo(y, YFall, (1 - y/YDown)*0.13, easeOutSine) + goTo(YFall, YDown, 0.12).
//! - `OnPlayerExit`: StartUp.
//!
//! `start` y `step_one` llevan una sola plataforma con su `YPositionUp`: las usa tambien Hopus Pocus (`dice_palace/rabbit`).
use super::consts::*;
use super::state::*;

const MODE_WAIT: u8 = 0; // WaitForSeconds(0) antes de goTo_cr (next = a donde va)
const MODE_GOTO: u8 = 1;
const MODE_IDLE: u8 = 2;

const NEXT_START_UP: u8 = 0; // al terminar: StartUp
const NEXT_START_DOWN: u8 = 1; // al terminar: StartDown
const NEXT_BOUNCE: u8 = 2; // fall_cr: segunda parte (rebote)
const NEXT_NONE: u8 = 3;

const EASE_IN_OUT_SINE: u8 = 0;
const EASE_OUT_SINE: u8 = 1;

fn ease(kind: u8, a: f32, b: f32, p: f32) -> f32 {
    // EaseUtils.easeInOutSine / easeOutSine
    if kind == EASE_OUT_SINE {
        (b - a) * crate::math::sinf(p * (core::f32::consts::PI / 2.0)) + a
    } else {
        -(b - a) / 2.0 * (crate::math::cosf(core::f32::consts::PI * p) - 1.0) + a
    }
}

/// Inicia goTo_cr en este cuadro: corre hasta el primer yield.
fn enter_goto(pl: &mut Plat, up: f32, (start, end): (f32, f32), time: f32, next: u8, dt: f32) {
    pl.mode = MODE_GOTO;
    pl.from = start;
    pl.to = end;
    pl.time = time;
    pl.next = next;
    pl.t = 0.0;
    pl.y = start;
    goto_body(pl, up, dt);
}

fn ease_kind(pl: &Plat) -> u8 {
    if pl.next == NEXT_BOUNCE { EASE_OUT_SINE } else { EASE_IN_OUT_SINE }
}

/// Cuerpo del while de goTo_cr (o su salida).
fn goto_body(pl: &mut Plat, up: f32, dt: f32) {
    if pl.t < pl.time {
        pl.y = ease(ease_kind(pl), pl.from, pl.to, pl.t / pl.time);
        pl.t += dt;
        return;
    }
    pl.y = pl.to;
    match pl.next {
        NEXT_START_UP => start_wait(pl, up, NEXT_START_DOWN, false),
        NEXT_START_DOWN => start_wait(pl, up, NEXT_START_UP, true),
        NEXT_BOUNCE => enter_goto(pl, up, (up + PLAT_Y_FALL, up + PLAT_Y_DOWN), PLAT_BOUNCE_TIME, NEXT_NONE, dt),
        _ => pl.mode = MODE_IDLE,
    }
}

/// StartUp / StartDown: `WaitForSeconds(0)` cede un cuadro. `down`: va de Up a Down.
fn start_wait(pl: &mut Plat, up: f32, next_after: u8, down: bool) {
    pl.mode = MODE_WAIT;
    pl.next = next_after;
    let (high, low) = (up + PLAT_Y_UP, up + PLAT_Y_DOWN);
    (pl.from, pl.to) = if down { (high, low) } else { (low, high) };
}

/// `Start` de una plataforma que flota entre `up` y `up - 30`. `down`: su `state` es Down (empieza arriba y baja).
pub fn start(up: f32, down: bool) -> Plat {
    let mut pl = PLAT0;
    if down {
        // state == Down: SetPosition(YPositionUp) + StartDown
        pl.y = up + PLAT_Y_UP;
        start_wait(&mut pl, up, NEXT_START_UP, true);
    } else {
        pl.y = up + PLAT_Y_DOWN;
        start_wait(&mut pl, up, NEXT_START_DOWN, false);
    }
    pl
}

pub fn init() -> [Plat; 3] {
    PLAT_START_DOWN.map(|down| start(PLAT_Y_UP, down))
}

/// `landed`: indice de la plataforma donde esta parado el jugador (-1 ninguna).
pub fn step(p: &mut [Plat; 3], landed: i8, dt: f32) {
    for (i, pl) in p.iter_mut().enumerate() {
        step_one(pl, PLAT_Y_UP, landed == i as i8, dt);
    }
}

/// Un cuadro de una plataforma. `on`: el jugador esta parado en ella.
pub fn step_one(pl: &mut Plat, up: f32, on: bool, dt: f32) {
    if on && !pl.on {
        // AddChild -> StopAllCoroutines + fall_cr (corre hasta su primer yield en este cuadro)
        pl.on = true;
        // Las coroutines corren despues de Update: el jugador (que llama a AddChild desde el motor)
        // no ve el primer Ease hasta un cuadro despues, asi que aqui solo se arma goTo_cr.
        let y = pl.y;
        pl.mode = MODE_GOTO;
        pl.from = y;
        pl.to = up + PLAT_Y_FALL;
        pl.time = (1.0 - y / (up + PLAT_Y_DOWN)) * PLAT_FALL_TIME;
        pl.next = NEXT_BOUNCE;
        pl.t = 0.0;
        return;
    }
    if !on && pl.on {
        // OnPlayerExit -> StartUp
        pl.on = false;
        start_wait(pl, up, NEXT_START_DOWN, false);
        return;
    }
    match pl.mode {
        MODE_WAIT => {
            let (path, n) = ((pl.from, pl.to), pl.next);
            enter_goto(pl, up, path, PLAT_TIME, n, dt);
        }
        MODE_GOTO => goto_body(pl, up, dt),
        _ => {}
    }
}

/// Replay asistido: alinea la fase de goTo_cr con la altura real grabada `y` (goTo_cr avanza con el
/// deltaTime de Update, que en la grabacion no es 1/60 exacto). Solo en el vaiven libre (easeInOutSine,
/// lejos de los extremos para que el arco coseno no sea ambiguo).
#[cfg(test)]
pub fn sync_y(pl: &mut Plat, y: f32, dt: f32) {
    if pl.mode != MODE_GOTO || pl.next == NEXT_BOUNCE || pl.next == NEXT_NONE || pl.on {
        return;
    }
    let span = pl.to - pl.from;
    if span.abs() < 1.0 {
        return;
    }
    let u = (y - pl.from) / span; // = (1 - cos(pi p)) / 2
    if !(0.05..=0.95).contains(&u) {
        return;
    }
    let p = (1.0 - 2.0 * u).acos() / core::f32::consts::PI;
    // goTo_cr ya sumo el dt de este cuadro despues de fijar la y
    pl.t = p * pl.time + dt;
    pl.y = y;
}

/// Cara superior de la plataforma i.
pub fn top(p: &[Plat; 3], i: usize) -> f32 {
    p[i].y + PLAT_TOPS[i]
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn platform_falls_on_landing_and_returns_up_after() {
        let mut p = init();
        for _ in 0..30 {
            step(&mut p, 1, 1.0 / 60.0);
        }
        assert_eq!(p[1].mode, MODE_IDLE);
        assert!((p[1].y - PLAT_Y_DOWN).abs() < 0.01);
        step(&mut p, -1, 1.0 / 60.0);
        for _ in 0..185 {
            step(&mut p, -1, 1.0 / 60.0);
        }
        assert!((p[1].y - PLAT_Y_UP).abs() < 0.5);
    }

    #[test]
    fn half_cycle_has_the_two_extra_frames_of_go_to_and_wait_for_seconds() {
        // goTo_cr: ~181 cuadros de while + 1 cuadro de WaitForSeconds(0)
        let mut p = init();
        let mut n = 0;
        step(&mut p, -1, 1.0 / 60.0); // sale del WaitForSeconds inicial
        while p[0].mode == MODE_GOTO {
            step(&mut p, -1, 1.0 / 60.0);
            n += 1;
        }
        assert!(n >= 180 && n <= 181, "{n}");
    }
}
