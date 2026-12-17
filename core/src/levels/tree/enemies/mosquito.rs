//! TreePlatformingLevelMosquito: la LevelPlatform hija es el mover `N_PINGPONG + k` (y del mosquito mas `plat`); las
//! corrutinas del Update dejan la y en `MosqState.y` y `place` la pasa al mover al empezar el tick siguiente, antes
//! del arrastre del jugador (motor::before_player). Corrutinas como maquina de estados, en el orden de Unity dentro del cuadro:
//! - Start: delay_start_cr(Random.Range(0, 3)) -> activate_cr: y = 1200 y Lerp(y, startPos, easeInOutSine(t / returnTime))
//!   con CupheadTime.Delta; al terminar isActive, StartDown y check_platform_cr.
//! - down_cr / up_cr: WaitForSeconds(0) (un cuadro) y goTo_cr de 1.5 s (easeInOutSine, Time.deltaTime) entre
//!   YPositionUp (0) y YPositionDown (-30), luego la contraria.
//! - check_platform_cr (corre despues de las corrutinas de movimiento): con un hijo en la plataforma (jugador o
//!   mariquita) StopMoveCoroutines + fall_cr (goTo a YFall -35 easeOutSine en (1 - y / YFall) * 0.13 s y goTo a
//!   YPositionDown en 0.12 s); al quedar sin hijos StartUp (goTo desde YPositionDown).
//! - KillPlatform (bala de la libelula): plataforma y collider apagados, die_cr cae con gravedad 2250 hasta
//!   -Height - 200, WaitForSeconds(reappearDelay) y activate_cr otra vez.
//! En la pausa del parry goTo_cr espera (WaitForPause_CR) y las demas corrutinas corren con Delta 0.

use super::super::game::ForestGame;
use super::super::geom::Mosq;
use super::super::movers::N_PINGPONG;
use super::super::scene_gen::{COLLIDERS, MOSQS};
#[path = "mosq_ext.rs"]
mod ext;
pub use self::ext::*;

pub const P_START: u8 = 0;
pub const P_RISE: u8 = 1;
const P_W0_DOWN: u8 = 2;
const P_DOWN: u8 = 3;
const P_W0_UP: u8 = 4;
const P_UP: u8 = 5;
const P_FALL: u8 = 6;
const P_BOUNCE: u8 = 7;
const P_HOLD: u8 = 8;
const P_DIE: u8 = 9;
const P_REAPPEAR: u8 = 10;
/// Golden Master: la plataforma sigue las filas de Steam hasta que el arnes alinea el mosquito.
pub const P_SYNC: u8 = 11;

/// isActive.
pub const F_ACTIVE: u8 = 1;
/// check_platform_cr esta en su `while (childCount > 0)`.
const F_ON: u8 = 2;
/// La plataforma (y el collider del mosquito) estan encendidos.
pub const F_PLATFORM: u8 = 4;
/// projectileShooting: shoot_up_cr espera su WaitForSeconds(0).
const F_SHOOTING: u8 = 8;
/// shoot_up_cr arranco en este cuadro (aun no esperó).
const F_SHOOT_NEW: u8 = 16;
/// Solo dibujo: SetLetters ya corrio (activate_cr termino una vez); el Animator deja Pick_Type por el Idle del tipo.
pub const F_LETTERS: u8 = 64;

const Y_DOWN: f32 = -30.0;
const Y_FALL: f32 = -35.0;
const TIME: f32 = 1.5;
const FALL_TIME: f32 = 0.13;
const BOUNCE_TIME: f32 = 0.12;
const RISE_Y: f32 = 1200.0;
const DIE_GRAVITY: f32 = 2250.0;
/// CupheadLevelCamera.Height = OrthographicSize (360) * zoom.
const CAM_HEIGHT: f32 = 360.0 * super::super::scene_gen::CAMERA_ZOOM;

/// Estado de un mosquito; el tiempo de su corrutina va en el `t` de su mover (sin uso en los mosquitos).
#[derive(Clone, Copy, Default)]
pub struct MosqState {
    /// y del transform del mosquito.
    pub y: f32,
    /// Fase de las corrutinas (P_*).
    pub phase: u8,
    pub flags: u8,
    /// Espera: duracion; fall_cr: y local al empezar; die_cr: velocidad.
    pub aux: f32,
}

pub fn init(rng: &mut u32) -> [MosqState; MOSQS.len()] {
    core::array::from_fn(|k| MosqState {
        y: MOSQS[k].y,
        phase: P_START,
        flags: 0,
        aux: super::util::rnd(rng, (0.0, 3.0)),
    })
}

fn ease_in_out_sine(a: f32, b: f32, v: f32) -> f32 {
    -(b - a) / 2.0 * (crate::math::cosf(core::f32::consts::PI * v) - 1.0) + a
}

fn ease_out_sine(a: f32, b: f32, v: f32) -> f32 {
    (b - a) * crate::math::sinf(v * (core::f32::consts::PI / 2.0)) + a
}

fn y_of(g: &ForestGame, k: usize) -> f32 {
    g.en.mosq[k].y
}

fn set_y(g: &mut ForestGame, k: usize, y: f32) {
    g.en.mosq[k].y = y;
}

/// Al empezar el tick: la LevelPlatform de cada mosquito va donde la dejaron las corrutinas del cuadro anterior.
pub fn place(g: &mut ForestGame) {
    for k in 0..MOSQS.len() {
        if g.en.mosq[k].phase != P_SYNC {
            g.movers[N_PINGPONG + k].y = g.en.mosq[k].y + MOSQS[k].plat.1;
        }
    }
}

fn set_platform(g: &mut ForestGame, k: usize, on: bool) {
    for (c, col) in COLLIDERS.iter().enumerate() {
        if col.mover >= 0 && col.mover as usize == N_PINGPONG + k {
            g.set_col_enabled(c as i16, on);
        }
    }
}

/// platform.transform.childCount > 0: el jugador o una mariquita van parados en ella.
fn has_child(g: &ForestGame, k: usize) -> bool {
    let i = (N_PINGPONG + k) as i16;
    (g.parent >= 0 && COLLIDERS[g.parent as usize].mover as i16 == i)
        || g.en.ladybugs.iter().any(|b| b.active && b.parent as i16 == i)
}

/// goTo_cr: fija `start` y corre el cuerpo hasta su primer yield.
fn enter_goto(g: &mut ForestGame, k: usize, phase: u8, dt: f32) {
    g.en.mosq[k].phase = phase;
    g.movers[N_PINGPONG + k].t = 0.0;
    goto_body(g, k, dt);
}

/// (inicio, fin, duracion, easeOutSine) del goTo de la fase.
fn leg(s: &MosqState) -> (f32, f32, f32, bool) {
    match s.phase {
        P_DOWN => (0.0, Y_DOWN, TIME, false),
        P_UP => (Y_DOWN, 0.0, TIME, false),
        P_FALL => (s.aux, Y_FALL, (1.0 - s.aux / Y_FALL) * FALL_TIME, true),
        _ => (Y_FALL, Y_DOWN, BOUNCE_TIME, false),
    }
}

/// Cuerpo del while de goTo_cr; a la salida, lo que sigue en la corrutina padre (en el mismo cuadro).
fn goto_body(g: &mut ForestGame, k: usize, dt: f32) {
    let s = g.en.mosq[k];
    let sy = MOSQS[k].y;
    let (a, b, time, out) = leg(&s);
    let t = g.movers[N_PINGPONG + k].t;
    if t < time {
        let v = t / time;
        set_y(g, k, sy + if out { ease_out_sine(a, b, v) } else { ease_in_out_sine(a, b, v) });
        g.movers[N_PINGPONG + k].t = t + dt;
        return;
    }
    set_y(g, k, sy + b);
    g.en.mosq[k].phase = match s.phase {
        P_DOWN => P_W0_UP,
        P_UP => P_W0_DOWN,
        P_FALL => {
            enter_goto(g, k, P_BOUNCE, dt);
            return;
        }
        _ => P_HOLD,
    };
}

/// activate_cr: hasta su primer yield.
fn activate(g: &mut ForestGame, k: usize, dt: f32) {
    let s = &mut g.en.mosq[k];
    s.phase = P_RISE;
    s.flags |= F_PLATFORM;
    g.movers[N_PINGPONG + k].t = 0.0;
    set_y(g, k, RISE_Y);
    set_platform(g, k, true);
    rise_body(g, k, dt);
}

/// Cuerpo del while de activate_cr (y su salida).
fn rise_body(g: &mut ForestGame, k: usize, dt: f32) {
    let q: &Mosq = &MOSQS[k];
    let t = g.movers[N_PINGPONG + k].t;
    if t < q.return_time {
        let val = ease_in_out_sine(0.0, 1.0, t / q.return_time);
        let y = y_of(g, k);
        set_y(g, k, y + (q.y - y) * val);
        g.movers[N_PINGPONG + k].t = t + dt;
        return;
    }
    // isActive, posicion de escena, StartDown (down_cr hasta su WaitForSeconds(0)) y check_platform_cr
    set_y(g, k, q.y);
    let s = &mut g.en.mosq[k];
    s.flags |= F_ACTIVE | F_LETTERS;
    s.phase = P_W0_DOWN;
    check(g, k, dt);
}

/// KillPlatform: DetachChildren (lo hace el motor), plataforma y collider apagados, die_cr hasta su primer yield.
pub fn kill(g: &mut ForestGame, k: usize, dt: f32) {
    let s = &mut g.en.mosq[k];
    s.flags &= F_LETTERS;
    s.phase = P_DIE;
    s.aux = 0.0;
    set_platform(g, k, false);
    die_body(g, k, dt);
}

fn die_body(g: &mut ForestGame, k: usize, dt: f32) {
    let y = y_of(g, k);
    if y > -CAM_HEIGHT - 200.0 {
        let v = g.en.mosq[k].aux;
        set_y(g, k, y + v * dt);
        g.en.mosq[k].aux = v - DIE_GRAVITY * dt;
        return;
    }
    // CupheadTime.WaitForSeconds(reappearDelay): cuenta ya el dt de este cuadro
    let s = &mut g.en.mosq[k];
    s.phase = P_REAPPEAR;
    g.movers[N_PINGPONG + k].t = dt;
}

/// shoot_up_cr al volver de su WaitForSeconds(0): Create(x, y - 500) a 90 grados y projectileShooting = false.
fn shoot_up(g: &mut ForestGame, k: usize) {
    let f = g.en.mosq[k].flags;
    if f & F_SHOOT_NEW != 0 {
        g.en.mosq[k].flags &= !F_SHOOT_NEW;
    } else if f & F_SHOOTING != 0 {
        g.en.mosq[k].flags &= !F_SHOOTING;
        let (q, y) = (&MOSQS[k], g.en.mosq[k].y);
        super::df_shot::spawn(&mut g.en.df_shots, q.x, y - 500.0, 90.0, q.speed);
    }
}

/// Una vuelta de check_platform_cr. true si cambio las corrutinas de movimiento en este cuadro.
fn check(g: &mut ForestGame, k: usize, dt: f32) -> bool {
    let s = g.en.mosq[k];
    let child = has_child(g, k);
    if s.flags & F_ON == 0 && child {
        // StopMoveCoroutines + fall_cr (corre hasta su primer yield)
        let y = y_of(g, k) - MOSQS[k].y;
        let st = &mut g.en.mosq[k];
        st.flags |= F_ON;
        st.aux = y;
        enter_goto(g, k, P_FALL, dt);
        // shoot_up_cr: yield return WaitForSeconds(projectileShootUpTime = 0) cede un cuadro; luego la bala sale
        // 500 px por debajo, hacia arriba (shoot_pending)
        if MOSQS[k].shoots_up && g.en.mosq[k].flags & F_SHOOTING == 0 {
            g.en.mosq[k].flags |= F_SHOOTING | F_SHOOT_NEW;
        }
        return true;
    }
    if s.flags & F_ON != 0 && !child {
        // StopMoveCoroutines + StartUp: up_cr hasta su WaitForSeconds(0)
        let st = &mut g.en.mosq[k];
        st.flags &= !F_ON;
        st.phase = P_W0_UP;
        return true;
    }
    false
}

/// Un Update (corrutinas del mosquito `k`) con el CupheadTime.Delta del cuadro; goTo_cr y WaitForSeconds de Unity
/// van con Time.deltaTime, que no para en el cuadro en que empieza la pausa del parry (145127 f1185: Delta 0 pero
/// el mosquito aun baja).
fn step_one(g: &mut ForestGame, k: usize, dt: f32) {
    let udt = if dt > 0.0 { dt } else { 1.0 / 60.0 };
    step_coroutines(g, k, dt, udt);
    // shoot_up_cr se creo despues de fall_cr: corre detras de las demas
    shoot_up(g, k);
}

fn step_coroutines(g: &mut ForestGame, k: usize, dt: f32, udt: f32) {
    let s = g.en.mosq[k];
    match s.phase {
        P_START => {
            // delay_start_cr: WaitForSeconds de Unity (empieza a contar en Start, con el dt de ese cuadro)
            let t = g.movers[N_PINGPONG + k].t + udt;
            g.movers[N_PINGPONG + k].t = t;
            if t >= s.aux {
                activate(g, k, dt);
            }
        }
        P_RISE => rise_body(g, k, dt),
        P_DIE => die_body(g, k, dt),
        P_REAPPEAR => {
            let t = g.movers[N_PINGPONG + k].t;
            if t >= MOSQS[k].reappear {
                activate(g, k, dt);
            } else {
                g.movers[N_PINGPONG + k].t = t + dt;
            }
        }
        P_SYNC => {}
        _ => {
            // las corrutinas de movimiento van antes que check_platform_cr (145127 f3296: el mosquito sube una vez
            // mas en el cuadro en que el jugador aterriza y fall_cr arranca desde ahi)
            match s.phase {
                P_W0_DOWN => enter_goto(g, k, P_DOWN, udt),
                P_W0_UP => enter_goto(g, k, P_UP, udt),
                P_HOLD => {}
                _ => goto_body(g, k, udt),
            }
            check(g, k, udt);
        }
    }
}

/// Corrutinas de todos los mosquitos en un Update.
pub fn update(g: &mut ForestGame, dt: f32) {
    #[cfg_attr(not(test), allow(unused_mut))] // las pruebas marcan los eventos del arnes
    let mut skip = core::mem::take(&mut g.en.mosq_hit);
    #[cfg(test)]
    for (k, ev) in super::MOSQ_EVENTS.with(|c| core::mem::take(&mut *c.borrow_mut())) {
        let k = k as usize;
        match ev {
            EV_ACTIVATE => activate(g, k, dt),
            EV_ACTIVE => {
                let s = &mut g.en.mosq[k];
                s.flags = F_PLATFORM | (s.flags & F_LETTERS);
                s.phase = P_RISE;
                g.movers[N_PINGPONG + k].t = MOSQS[k].return_time;
                rise_body(g, k, dt);
            }
            _ => kill(g, k, dt),
        }
        skip |= 1 << k;
    }
    for k in 0..MOSQS.len() {
        if skip & (1 << k) == 0 {
            step_one(g, k, dt);
        }
    }
}

/// Golden Master (MOSQ_EVENTS): activate_cr empieza en este cuadro (Steam: primera fila a y = 1200).
pub const EV_ACTIVATE: u8 = 0;
/// Golden Master: activate_cr termina en este cuadro (Steam: primera fila de vuelta en la posicion de escena).
pub const EV_ACTIVE: u8 = 1;
/// Golden Master: KillPlatform en este cuadro (la bala de la libelula, aun sin portar).
pub const EV_KILL: u8 = 2;
