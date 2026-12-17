//! ForestPlatformingLevelChomper (main_cr / move_cr) y ForestPlatformingLevelChomperSpawner.
use super::data::*;
use super::props::*;
use super::util::*;

pub const CA_UP: u8 = 0;
pub const CA_BITE: u8 = 1;
pub const CA_DOWN: u8 = 2;
const UP_ANIM_LENGTH: f32 = 0.333_333;
const FREEZE_TIME: f32 = 1.0 / 24.0;

#[derive(Clone, Copy, Default)]
pub struct Chomper {
    pub alive: bool,
    /// main_cr: 0 sin arrancar, 1 initialDelay, 2 espera de Bite, 3 esperando fin de move_cr, 4 mainDelay.
    pub main: u8,
    /// move_cr: 0 quieto, 1 subiendo, 2 congelado (1/24 s), 3 bajando.
    pub mv: u8,
    pub started: bool,
    /// SetTrigger("Bite") pendiente: Up (bucle, Exit Time 0) pasa a Bite al cerrar la vuelta del clip.
    pub bite_req: bool,
    pub anim: u8,
    pub x: f32,
    pub y: f32,
    pub start_y: f32,
    pub apex_y: f32,
    pub t: f32,
    pub hp: f32,
    pub anim_t: f32,
    /// Espera de main_cr y del congelado de move_cr (nunca coinciden: el Bite llega antes del apice).
    pub wait: Wait,
}

pub fn init(i: usize) -> Chomper {
    let d = &CHOMPERS[i];
    Chomper { alive: true, x: d.x, y: d.y, hp: CHOMPER_HP, ..Default::default() }
}

/// OnStart (startCondition LevelStart + _startDelay): startY = posicion actual.
pub fn on_start(c: &mut Chomper) {
    c.start_y = c.y;
    c.started = true;
}

/// StartAttacking (spawner): arranca main_cr con initialDelay.
pub fn start_attacking(c: &mut Chomper, i: usize, rng: &mut u32, dt: f32) {
    if c.alive && c.main == 0 {
        c.wait = Wait::start(rnd(rng, CHOMPERS[i].initial), dt);
        c.main = 1;
    }
}

fn begin_up(c: &mut Chomper, i: usize, dt: f32) {
    let d = &CHOMPERS[i];
    let tta = d.speed / d.g_up;
    let up = tta - UP_ANIM_LENGTH;
    let extra = (up / UP_ANIM_LENGTH) % 1.0;
    // animator.Play("Up", 0, 1 - normalizedExtraTime)
    c.anim = CA_UP;
    c.bite_req = false;
    // la primera actualizacion del Animator tras Play deja el tiempo pedido (ver ground_co::step_anim)
    c.anim_t = (1.0 - extra) * UP_ANIM_LENGTH - dt;
    // StartCoroutine(move_cr()): el primer paso corre ya (t += FixedDelta y coloca)
    c.mv = 1;
    c.t = 0.0;
    step_move(c, i, dt);
    c.wait = Wait::start(up - 0.166_666_5, dt);
    c.main = 2;
}

/// move_cr (WaitForFixedUpdate entre pasos; el congelado usa WaitForSeconds en Update).
pub fn step_move(c: &mut Chomper, i: usize, dt: f32) {
    let d = &CHOMPERS[i];
    let tta = d.speed / d.g_up;
    match c.mv {
        1 => {
            if c.t < tta {
                c.t += dt;
                c.y = c.start_y + d.speed * c.t - 0.5 * d.g_up * c.t * c.t;
            } else {
                c.wait = Wait::start(FREEZE_TIME, dt);
                c.mv = 2;
            }
        }
        2 => {
            if c.wait.poll(dt) {
                c.apex_y = c.y;
                c.t = 0.0;
                c.mv = 3;
                step_move(c, i, dt);
            }
        }
        3 => {
            if c.t < tta {
                c.t += dt;
                c.y = c.apex_y - 0.5 * d.g_down * c.t * c.t;
            } else {
                c.mv = 0;
            }
        }
        _ => {}
    }
}

/// main_cr (Update).
pub fn step_main(c: &mut Chomper, i: usize, rng: &mut u32, dt: f32) {
    match c.main {
        1 => {
            if c.wait.poll(dt) {
                begin_up(c, i, dt);
            }
        }
        2 => {
            if c.wait.poll(dt) {
                c.bite_req = true; // SetTrigger("Bite")
                c.main = 3;
                step_main(c, i, rng, dt);
            }
        }
        3 => {
            if c.mv == 0 {
                c.wait = Wait::start(rnd(rng, CHOMPERS[i].main), dt);
                c.main = 4;
            }
        }
        4 => {
            if c.wait.poll(dt) {
                begin_up(c, i, dt);
            }
        }
        _ => {}
    }
}

/// ForestPlatformingLevelChomperSpawner.Update: el rectangulo de inicio arranca a sus chompers una vez.
pub fn spawners(started: &mut u8, pc: (f32, f32), chompers: &mut [Chomper; 8], rng: &mut u32, dt: f32) {
    for (k, s) in CHOMPER_SPAWNERS.iter().enumerate() {
        if *started & (1 << k) != 0 {
            continue;
        }
        // xVariation = 0 en las dos (Random.Range(-0, 0) no cambia el ancho)
        if rect_contains(s.x + s.rect.0, s.y + s.rect.1, s.rect.2, s.rect.3, pc) {
            *started |= 1 << k;
            for (i, c) in chompers.iter_mut().enumerate() {
                if s.mask & (1 << i) != 0 {
                    start_attacking(c, i, rng, dt);
                }
            }
        }
    }
}

const BITE_LEN: f32 = 0.625_000_06;

/// Paso del Animator (animator_platforming_forest_chomper).
pub fn step_anim(c: &mut Chomper, dt: f32) {
    let t0 = c.anim_t;
    let t1 = t0 + dt;
    c.anim_t = t1;
    if c.anim == CA_UP && c.bite_req && crate::math::floorf(t0 / UP_ANIM_LENGTH) != crate::math::floorf(t1 / UP_ANIM_LENGTH) {
        c.bite_req = false;
        c.anim = CA_BITE;
        c.anim_t = t1 - crate::math::floorf(t1 / UP_ANIM_LENGTH) * UP_ANIM_LENGTH;
    } else if c.anim == CA_BITE && t1 >= BITE_LEN {
        c.anim = CA_DOWN;
        c.anim_t = t1 - BITE_LEN;
    }
}

/// Centro del CircleCollider2D (m_Offset.y animado en anim_platforming_forest_chomper_bite).
pub fn center(c: &Chomper) -> (f32, f32) {
    let oy = if c.anim == CA_BITE {
        super::ground::curve(
            &[
                (0.0, 0.0),
                (0.125, 0.0),
                (0.166_666_67, 70.0),
                (0.208_333_33, 70.0),
                (0.291_666_66, 50.0),
                (0.5, 50.0),
                (0.583_333_3, 0.0),
            ],
            c.anim_t,
        )
    } else {
        0.0
    };
    (c.x, c.y + oy)
}
