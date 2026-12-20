//! PlatformingLevelMovingPlatform.pingpong_cr y PlatformingLevelPlatformSag (fall_cr / go_up_cr).
//! Corren en Update (corrutinas), despues del FixedUpdate del jugador.
use super::geom::{Col, Mover};
use super::scene_gen::{COLLIDERS, MOSQS, MOVERS};
use crate::levels::frogs::ease::ease_out_bounce;

/// Movers de pingpong_cr y detras los de las LevelPlatform de los mosquitos (los mueve levels/tree).
pub const N_MOVERS: usize = MOVERS.len() + MOSQS.len();
pub const N_PINGPONG: usize = MOVERS.len();
pub const N_COLS: usize = COLLIDERS.len();
/// PlatformingLevelPlatformSag.FALL_TIME / RISE_TIME.
pub const SAG_FALL_TIME: f32 = 0.4;
pub const SAG_RISE_TIME: f32 = 0.6;

/// Fases de pingpong_cr.
pub const MV_TWEEN: u8 = 0;
/// tweenValue_cr: updateCallback(end) + yield null.
pub const MV_END: u8 = 1;
/// CupheadTime.WaitForSeconds(loopRepeatDelay).
pub const MV_DELAY: u8 = 2;
/// goingUp = !goingUp; yield return null.
pub const MV_FLIP: u8 = 3;
/// pingpong_cr reanuda el cuadro siguiente al fin del tween hijo y arranca WaitForSeconds.
pub const MV_RESUME: u8 = 4;

#[derive(Clone, Copy)]
pub struct MoverState {
    pub x: f32,
    pub y: f32,
    pub going_up: bool,
    pub phase: u8,
    pub t: f32,
}

/// Una corrutina goTo_cr de PlatformingLevelPlatformSag (StartCoroutine no cancela las previas).
#[derive(Clone, Copy)]
pub struct SagTween {
    pub from: f32,
    pub to: f32,
    pub t: f32,
    pub time: f32,
}

pub const MAX_SAG_TWEENS: usize = 4;

/// goTo_cr concurrentes de una plataforma que se hunde (y local relativa a su reposo).
/// `tw[0..n]` guarda las corrutinas en orden de arranque (0 = mas antigua). En Unity la mas
/// antigua sobrescribe a las mas nuevas en el mismo cuadro (LIFO: Steam forest 170820 f2965-f2995).
#[derive(Clone, Copy)]
pub struct SagState {
    pub y: f32,
    pub tw: [SagTween; MAX_SAG_TWEENS],
    pub n: u8,
}

impl SagState {
    pub const fn rest() -> Self {
        SagState {
            y: 0.0,
            tw: [SagTween { from: 0.0, to: 0.0, t: 0.0, time: 0.0 }; MAX_SAG_TWEENS],
            n: 0,
        }
    }
}

pub fn path_distance(m: &Mover) -> f32 {
    let (dx, dy) = (m.p1.0 - m.p0.0, m.p1.1 - m.p0.1);
    crate::math::sqrtf(dx * dx + dy * dy)
}

fn place(m: &Mover, s: &mut MoverState, v: f32) {
    // MoveCallback: position = _offset + path.Lerp(value) (path de dos puntos = Vector3.Lerp)
    s.x = m.ox + m.p0.0 + (m.p1.0 - m.p0.0) * v;
    s.y = m.oy + m.p0.1 + (m.p1.1 - m.p0.1) * v;
}

pub fn init_movers() -> [MoverState; N_MOVERS] {
    let mut out = [MoverState { x: 0.0, y: 0.0, going_up: false, phase: MV_TWEEN, t: 0.0 }; N_MOVERS];
    for (i, m) in MOVERS.iter().enumerate() {
        // Start(): _offset = posicion de la escena; el primer callback del tween la mueve al path.
        out[i] = MoverState { x: m.ox, y: m.oy, going_up: m.going_up, phase: MV_TWEEN, t: 0.0 };
    }
    for (k, q) in MOSQS.iter().enumerate() {
        out[MOVERS.len() + k] =
            MoverState { x: q.x + q.plat.0, y: q.y + q.plat.1, going_up: false, phase: MV_TWEEN, t: 0.0 };
    }
    out
}

/// Un cuadro de pingpong_cr.
pub fn step_mover(m: &Mover, s: &mut MoverState, dt: f32) {
    let time = path_distance(m) / m.speed;
    let (a, b) = if s.going_up { (0.0, 1.0) } else { (1.0, 0.0) };
    match s.phase {
        MV_TWEEN => {
            if s.t < time {
                place(m, s, a + (b - a) * (s.t / time));
                s.t += dt;
            } else {
                place(m, s, b);
                s.phase = MV_END;
            }
        }
        MV_END => {
            // tweenValue_cr hizo su ultimo yield null y termina: pingpong_cr reanuda un cuadro despues.
            s.phase = MV_RESUME;
        }
        MV_RESUME => {
            // yield return WaitForSeconds(...): aun con loopRepeatDelay = 0 (waitForSeconds_cr, CupheadTime.cs:
            // 141-148, termina sin yield) ceder la Coroutine cuesta un cuadro. Con MV_END y el primer cuadro del
            // tween (t = 0, mismo extremo) la plataforma queda quieta 4 cuadros (Steam 135212 f913-916).
            s.phase = MV_DELAY;
            s.t = 0.0;
        }
        MV_DELAY => {
            s.t += dt;
            if s.t >= m.delay {
                s.going_up = !s.going_up;
                s.phase = MV_FLIP;
            }
        }
        _ => {
            s.phase = MV_TWEEN;
            s.t = 0.0;
            // el tween arranca en este mismo cuadro
            step_mover(m, s, dt);
        }
    }
}

pub fn start_sag(s: &mut SagState, to: f32, time: f32) {
    // PlatformingLevelPlatformSag.cs no llama StopAllCoroutines: se apila junto a las activas.
    if s.n as usize == MAX_SAG_TWEENS {
        s.tw.copy_within(1..MAX_SAG_TWEENS, 0);
        s.n -= 1;
    }
    s.tw[s.n as usize] = SagTween { from: s.y, to, t: 0.0, time };
    s.n += 1;
}

/// Cuando OnPlayerExit se detecta al inicio del cuadro siguiente (golpe en el cuadro previo),
/// la corrutina go_up_cr ya avanzo 1 cuadro en Unity (Steam forest 170820 f2965->f3003).
pub fn advance_last_sag(s: &mut SagState, dt: f32) {
    if s.n > 0 {
        s.tw[s.n as usize - 1].t += dt;
    }
}

pub fn step_sag(s: &mut SagState, dt: f32) {
    let n = s.n as usize;
    if n == 0 {
        return;
    }
    let mut alive = [true; MAX_SAG_TWEENS];
    // Se ejecuta de la mas nueva a la mas antigua: la mas antigua escribe `s.y` al final.
    for i in (0..n).rev() {
        let tw = &mut s.tw[i];
        if tw.t < tw.time {
            s.y = ease_out_bounce(tw.from, tw.to, tw.t / tw.time);
            tw.t += dt;
        } else {
            s.y = tw.to;
            alive[i] = false;
        }
    }
    let mut w = 0usize;
    for i in 0..n {
        if alive[i] {
            s.tw[w] = s.tw[i];
            w += 1;
        }
    }
    s.n = w as u8;
}

/// Golden Master: goTo_cr avanza con Time.deltaTime (render), que la traza no graba. Busca el tiempo del tween
/// mas cercano al actual (+-0.02 s) que deja el hundimiento `dy` mas arriba o abajo, lo aplica y devuelve lo que
/// no explica. `None` (sin tocar nada) si no hay tween o el resto pasa de `max`.
pub fn sync_sag(s: &mut SagState, dy: f32, max: f32) -> Option<f32> {
    if s.n == 0 {
        return None;
    }
    let tw = &mut s.tw[0];
    let want = s.y + dy;
    // step_sag coloca con `t` y luego suma dt: la colocacion de este cuadro fue con t - 1/60
    let cur = tw.t - 1.0 / 60.0;
    let mut best = (f32::MAX, cur, s.y);
    for k in -400..=400 {
        let t = (cur + k as f32 * 0.00005).clamp(0.0, tw.time);
        let y = ease_out_bounce(tw.from, tw.to, t / tw.time);
        // la solucion mas cercana al tiempo actual entre las que caen a menos de 0.005 px
        let err = (y - want).abs().max(0.005) + (t - cur).abs() * 1e-3;
        if err < best.0 {
            best = (err, t, y);
        }
    }
    let rest = want - best.2;
    if rest.abs() > max {
        return None;
    }
    s.y = best.2;
    tw.t = best.1 + 1.0 / 60.0;
    Some(rest)
}

/// Desplazamiento en mundo del collider `i` (mover + hundimiento).
#[inline]
pub fn col_offset(c: &Col, movers: &[MoverState; N_MOVERS], sag_y: f32) -> (f32, f32) {
    if c.mover >= 0 {
        let m = &movers[c.mover as usize];
        (m.x, m.y + sag_y)
    } else {
        (0.0, sag_y)
    }
}
