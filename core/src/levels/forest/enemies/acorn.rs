//! ForestPlatformingLevelAcornMaker (PlatformingLevelShootingEnemy, TriggerType.Range), ForestPlatformingLevelAcorn,
//! ForestPlatformingLevelAcornPropeller y ForestPlatformingLevelAcornSpawner.
use super::super::camera::Cam;
use super::super::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use super::data::*;
use super::props::*;
use super::util::*;

pub const MAX_ACORNS: usize = 6;
pub const MAX_PROPELLERS: usize = 4;

/// ranged_cr: esperando jugador en rango / cuadro tras detectarlo / _initialShotDelay / _projectileDelay.
const RG_CHECK: u8 = 0;
const RG_AFTER: u8 = 1;
const RG_INITIAL: u8 = 2;
const RG_DELAY: u8 = 3;

#[derive(Clone, Copy, Default)]
pub struct Maker {
    pub started: bool,
    pub phase: u8,
    pub fired: bool,
    /// Die() en curso (Death) / destruido.
    pub dying: bool,
    pub dead: bool,
    pub hp: f32,
    pub delay: f32,
    pub die_t: f32,
    pub anim_t: f32,
    pub wait: Wait,
    pub flash: f32,
}

/// Fases del vuelo de una bellota.
pub const AC_UP: u8 = 0;
pub const AC_FLY: u8 = 1;
pub const AC_DROP: u8 = 2;
pub const AC_FALL: u8 = 3;

#[derive(Clone, Copy, Default)]
pub struct Acorn {
    pub active: bool,
    pub phase: u8,
    /// -1 = Left (escala 1), 1 = Right (escala -1).
    pub dir: i8,
    pub entered: bool,
    pub from_maker: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub hp: f32,
    /// Tiempo desde Start(): killAcorns la alcanza durante acorn_death_timer_cr (0.2 s).
    pub age: f32,
    pub anim_t: f32,
    pub flash: f32,
}

impl Acorn {
    /// CircleCollider2D r 45, offset (-5, -15) con la escala x de la direccion.
    pub fn center(&self) -> (f32, f32) {
        let sx = if self.dir < 0 { 1.0 } else { -1.0 };
        (self.x + ACORN_OFF.0 * sx, self.y + ACORN_OFF.1)
    }
}

#[derive(Clone, Copy, Default)]
pub struct Propeller {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
}

pub fn maker_init() -> Maker {
    Maker { hp: MAKER_HP, ..Default::default() }
}

/// OnStart (LevelStart): _projectileDelay = ProjectileDelay.RandomFloat() y ranged_cr.
pub fn maker_start(m: &mut Maker, rng: &mut u32) {
    m.started = true;
    m.delay = rnd(rng, MAKER_DELAY);
    m.phase = RG_CHECK;
}

fn in_range(pc: (f32, f32)) -> bool {
    let (dx, dy) = (ACORN_MAKER.x - pc.0, ACORN_MAKER.y - pc.1);
    crate::math::sqrtf(dx * dx + dy * dy) <= ACORN_MAKER.range
}

/// ranged_cr (Update). `px` = transform.position.x del jugador; `pc` = su centro.
pub fn maker_step(
    m: &mut Maker,
    acorns: &mut [Acorn; MAX_ACORNS],
    pc: (f32, f32),
    px: f32,
    alive: bool,
    cam: &Cam,
    rng: &mut u32,
    dt: f32,
) {
    if !m.started || m.dying {
        return;
    }
    let check = |m: &mut Maker| {
        if alive && in_range(pc) {
            m.phase = RG_AFTER; // el while (!inRange) cede aun al detectarlo
        } else {
            m.phase = RG_CHECK;
        }
    };
    match m.phase {
        RG_CHECK => check(m),
        RG_AFTER => {
            if !m.fired {
                m.wait = Wait::start(rnd(rng, ACORN_MAKER.initial_delay), dt);
                m.phase = RG_INITIAL;
            } else {
                // Shoot(): bellota hacia el lado del jugador desde SpawnRoot (moveUpFirst)
                let dir = if px < ACORN_MAKER.x { -1 } else { 1 };
                spawn_acorn(acorns, ACORN_MAKER.spawn.0, ACORN_MAKER.spawn.1, dir, true, cam, pc, dt);
                m.wait = Wait::start(m.delay, dt);
                m.phase = RG_DELAY;
            }
        }
        _ => {
            if m.wait.poll(dt) {
                if m.phase == RG_INITIAL {
                    m.fired = true;
                }
                check(m);
            }
        }
    }
}

/// Die() de la maquina: killAcorns, Death, colliders apagados. Devuelve true la primera vez.
pub fn maker_die(m: &mut Maker, acorns: &mut [Acorn; MAX_ACORNS]) -> bool {
    if m.dying {
        return false;
    }
    m.dying = true;
    m.die_t = 0.0;
    for a in acorns.iter_mut() {
        if a.active && a.from_maker && a.age < 0.2 + DT {
            a.active = false; // Kill(): base.Die() sin helice
        }
    }
    true
}

/// Clip Death (0.6667 s): el evento Die (0.625 s) llama base.Die -> Destroy.
pub fn maker_anim(m: &mut Maker, dt: f32) {
    m.anim_t += dt;
    if m.dying && !m.dead {
        m.die_t += dt;
        if m.die_t >= 0.625 + dt {
            m.dead = true;
        }
    }
}

/// ForestPlatformingLevelAcorn.Spawn: Instantiate + Awake y arranca move_up_cr o main_cr (su primer paso corre ya).
#[allow(clippy::too_many_arguments)]
pub fn spawn_acorn(
    acorns: &mut [Acorn; MAX_ACORNS],
    x: f32,
    y: f32,
    dir: i8,
    from_maker: bool,
    cam: &Cam,
    pc: (f32, f32),
    dt: f32,
) {
    let Some(a) = acorns.iter_mut().find(|a| !a.active) else { return };
    *a = Acorn { active: true, x, y, dir, from_maker, hp: ACORN_HP, age: -dt, ..Default::default() };
    a.phase = if from_maker { AC_UP } else { AC_FLY };
    if from_maker {
        step_up(a, cam, pc, dt);
    } else {
        step_fly(a, pc, dt, &mut []);
    }
}

/// move_up_cr (Update, CupheadTime.Delta): sube hasta Bounds.yMax - 100 y arranca main_cr.
fn step_up(a: &mut Acorn, cam: &Cam, pc: (f32, f32), dt: f32) {
    if a.y < cam_bounds(cam).3 - 100.0 {
        a.y += ACORN_FLY * dt;
    } else {
        a.phase = AC_FLY;
        step_fly(a, pc, dt, &mut []);
    }
}

/// main_cr (WaitForFixedUpdate): vuela hacia el jugador, cae acelerando 0.5 s y sigue cayendo.
fn step_fly(a: &mut Acorn, pc: (f32, f32), dt: f32, props: &mut [Propeller]) {
    match a.phase {
        AC_FLY => {
            if (a.dir < 0 && a.x > pc.0) || (a.dir > 0 && a.x < pc.0) {
                a.x += ACORN_FLY * dt * a.dir as f32;
            } else {
                // SetTrigger("Drop"), LaunchPropeller y caida con aceleracion lineal
                a.phase = AC_DROP;
                a.t = 0.0;
                a.anim_t = 0.0;
                launch_propeller(props, a.x, a.y);
                step_fly(a, pc, dt, props);
            }
        }
        AC_DROP => {
            if a.t < 0.5 {
                a.y -= ACORN_DROP * dt * a.t / 0.5;
                a.t += dt;
            } else {
                a.phase = AC_FALL;
                step_fly(a, pc, dt, props);
            }
        }
        AC_FALL => a.y -= ACORN_DROP * dt,
        _ => {}
    }
}

pub fn launch_propeller(props: &mut [Propeller], x: f32, y: f32) {
    if let Some(p) = props.iter_mut().find(|p| !p.active) {
        *p = Propeller { active: true, x, y, t: 0.0 };
    }
}

/// Paso fijo (main_cr) de todas las bellotas.
pub fn acorns_fixed(
    acorns: &mut [Acorn; MAX_ACORNS],
    props: &mut [Propeller; MAX_PROPELLERS],
    pc: (f32, f32),
    dt: f32,
) {
    for a in acorns.iter_mut().filter(|a| a.active && a.phase != AC_UP) {
        step_fly(a, pc, dt, props);
    }
}

/// Update de las bellotas (move_up_cr, entrada/salida de pantalla) y de las helices.
pub fn acorns_update(
    acorns: &mut [Acorn; MAX_ACORNS],
    props: &mut [Propeller; MAX_PROPELLERS],
    cam: &Cam,
    pc: (f32, f32),
    dt: f32,
) {
    for a in acorns.iter_mut().filter(|a| a.active) {
        a.age += dt;
        a.anim_t += dt;
        if a.phase == AC_UP {
            step_up(a, cam, pc, dt);
        }
        let p = (a.x, a.y);
        if cam_contains(cam, p, (0.0, 0.0)) {
            a.entered = true;
        }
        if (a.entered && !cam_contains(cam, p, (100.0, 100.0))) || a.x < LEVEL_LEFT - 100.0 || a.x > LEVEL_RIGHT + 100.0
        {
            a.active = false;
        }
    }
    for p in props.iter_mut().filter(|p| p.active) {
        p.y += ACORN_PROPELLER * dt;
        p.t += dt;
        if p.t > 5.0 {
            p.active = false;
        }
    }
}

/// Die() por disparos: helice si aun no cayo.
pub fn acorn_die(a: &mut Acorn, props: &mut [Propeller; MAX_PROPELLERS]) {
    if a.phase == AC_UP || a.phase == AC_FLY {
        launch_propeller(props, a.x, a.y);
    }
    a.active = false;
}

/// ForestPlatformingLevelAcornSpawner.Spawn: entra por el borde contrario a su direccion, a Bounds.yMax - yString.
pub fn spawner_spawn(lr: &mut u8, yi: &mut u8, acorns: &mut [Acorn; MAX_ACORNS], cam: &Cam, pc: (f32, f32), dt: f32) {
    *lr = ((*lr as usize + 1) % ACORN_LR.len()) as u8;
    let dir: i8 = if ACORN_LR[*lr as usize] != b'L' { 1 } else { -1 };
    *yi = ((*yi as usize + 1) % ACORN_Y.len()) as u8;
    let b = cam_bounds(cam);
    let x = if dir != -1 { b.0 - 50.0 } else { b.1 + 50.0 };
    spawn_acorn(acorns, x, b.3 - ACORN_Y[*yi as usize], dir, false, cam, pc, dt);
}
