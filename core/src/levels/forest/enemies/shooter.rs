//! PlatformingLevelShootingEnemy en modo OnScreen (onscreen_cr) para ForestPlatformingLevelLobber y
//! ForestPlatformingLevelMushroom, su Shoot() ArcAimedAtPlayer, los proyectiles (BasicProjectile) y la explosion
//! del Lobber (ForestPlatformingLevelLobberProjectileExplosion).
use super::super::camera::Cam;
use super::props::*;
use super::types::*;
use super::util::*;

pub const SH_LOBBER: u8 = 0;
pub const SH_MUSHROOM: u8 = 1;

/// Animacion: Idle/Hidden (bucle) y Shoot.
pub const SA_IDLE: u8 = 0;
pub const SA_SHOOT: u8 = 1;

const OS_SCREEN: u8 = 0;
const OS_INITIAL: u8 = 1;
const OS_ANIM: u8 = 2;
const OS_ANIM2: u8 = 3;
const OS_DELAY: u8 = 4;

const LOBBER_IDLE: f32 = 1.25;
const LOBBER_SHOOT: f32 = 1.000_000_1;
const LOBBER_SHOOT_EV: f32 = 0.625;
const MUSH_HIDDEN: f32 = 0.25;
const MUSH_SHOOT: f32 = 3.333_333_7;
const MUSH_EMERGE_EV: f32 = 0.125;
const MUSH_SHOOT_EV: f32 = 0.708_333_3;

#[derive(Clone, Copy, Default)]
pub struct Shooter {
    pub alive: bool,
    pub started: bool,
    pub phase: u8,
    pub fired: bool,
    /// SetTrigger("Shoot") pendiente.
    pub shoot_req: bool,
    pub anim: u8,
    /// -1 = Left (escala 1), 1 = Right (escala -1). Solo la seta gira (setDirection).
    pub dir: i8,
    pub kill_in: u8,
    pub hp: f32,
    pub delay: f32,
    pub anim_t: f32,
    pub wait: Wait,
}

pub fn init(kind: u8, rng: &mut u32) -> Shooter {
    let mut s =
        Shooter { alive: true, dir: -1, hp: if kind == SH_LOBBER { LOBBER_HP } else { MUSH_HP }, ..Default::default() };
    if kind == SH_LOBBER {
        s.anim_t = rnd(rng, (0.0, 1.0)) * LOBBER_IDLE; // Awake: Play("Idle", 0, Random.Range(0, 1))
    }
    s
}

/// OnStart: _projectileDelay = ProjectileDelay.RandomFloat() y onscreen_cr.
pub fn on_start(s: &mut Shooter, kind: u8, rng: &mut u32) {
    s.started = true;
    s.delay = rnd(rng, if kind == SH_LOBBER { LOBBER_DELAY } else { MUSH_DELAY });
    s.phase = OS_SCREEN;
}

/// onscreen_cr (Update).
pub fn step(s: &mut Shooter, d: &ShooterDef, cam: &Cam, rng: &mut u32, dt: f32) {
    if !s.alive || !s.started {
        return;
    }
    let screen = |s: &mut Shooter, rng: &mut u32| {
        if !cam_contains(cam, (d.x, d.y), (-d.pad, 0.0)) {
            s.phase = OS_SCREEN;
        } else if !s.fired {
            s.wait = Wait::start(rnd(rng, d.initial), dt);
            s.phase = OS_INITIAL;
        } else {
            s.shoot_req = true; // StartShoot()
            s.phase = OS_ANIM; // WaitForAnimationToStart("Shoot")
        }
    };
    match s.phase {
        OS_SCREEN => screen(s, rng),
        OS_INITIAL => {
            if s.wait.poll(dt) {
                s.fired = true;
                screen(s, rng);
            }
        }
        OS_ANIM => {
            if s.anim == SA_SHOOT {
                s.phase = OS_ANIM2;
            }
        }
        OS_ANIM2 => {
            s.wait = Wait::start(s.delay, dt);
            s.phase = OS_DELAY;
        }
        _ => {
            if s.wait.poll(dt) {
                screen(s, rng);
            }
        }
    }
}

/// Eventos del Animator en este cuadro.
pub const EVT_SHOOT: u8 = 1;
pub const EVT_EMERGE: u8 = 2;

/// Paso del Animator (animator_platformer_forest_lobber / _mushroom). Con Exit Time 0 la salida espera a la vuelta del
/// clip (Lobber Idle -> Shoot) o a su fin (Shoot -> Idle), como en Steam (Mushroom (1) de 134605: f474 -> f672).
pub fn step_anim(s: &mut Shooter, kind: u8, dt: f32) -> u8 {
    let mut ev = 0u8;
    let (idle, shoot) = if kind == SH_LOBBER { (LOBBER_IDLE, LOBBER_SHOOT) } else { (MUSH_HIDDEN, MUSH_SHOOT) };
    let t0 = s.anim_t;
    let t1 = t0 + dt;
    s.anim_t = t1;
    let fire = |a: f32, b: f32, at: f32| at > a && at <= b;
    if s.anim == SA_IDLE {
        if s.shoot_req {
            if kind == SH_MUSHROOM {
                // Hidden -> Shoot sin Exit Time: entra ya y el estado nuevo arranca en 0
                s.shoot_req = false;
                s.anim = SA_SHOOT;
                s.anim_t = 0.0;
            } else if (t0 / idle) as i32 != (t1 / idle) as i32 {
                s.shoot_req = false;
                s.anim = SA_SHOOT;
                s.anim_t = t1 - (t1 / idle) as i32 as f32 * idle;
                if fire(-1.0, s.anim_t, LOBBER_SHOOT_EV) {
                    ev |= EVT_SHOOT;
                }
            }
        }
    } else {
        let (em, sh) = if kind == SH_LOBBER { (-1.0, LOBBER_SHOOT_EV) } else { (MUSH_EMERGE_EV, MUSH_SHOOT_EV) };
        if fire(t0, t1, em) {
            ev |= EVT_EMERGE;
        }
        if fire(t0, t1, sh) {
            ev |= EVT_SHOOT;
        }
        if t1 >= shoot {
            s.anim = SA_IDLE;
            s.anim_t = t1 - shoot;
        }
    }
    ev
}

/// Collider de la seta: CircleCollider2D r 40 con m_Offset animado (anim_platformer_forest_mushroom_hidden/_shoot).
pub fn mush_offset(s: &Shooter) -> (f32, f32) {
    if s.anim != SA_SHOOT {
        return (0.0, -70.0);
    }
    const XK: [(f32, f32); 5] =
        [(0.0, 0.0), (0.291_666_66, 0.0), (0.458_333_34, 20.0), (0.791_666_7, -60.0), (1.208_333_4, 0.0)];
    const YK: [(f32, f32); 12] = [
        (0.0, -70.0),
        (0.083_333_336, -70.0),
        (0.291_666_66, 0.0),
        (0.458_333_34, -20.0),
        (1.041_666_6, -20.0),
        (1.208_333_4, -20.0),
        (1.666_666_6, -30.0),
        (1.708_333_4, -30.0),
        (2.583_333_3, -30.0),
        (2.666_666_7, -30.0),
        (2.833_333_3, 0.0),
        (3.083_333_3, -70.0),
    ];
    fn curve(k: &[(f32, f32)], t: f32) -> f32 {
        if t <= k[0].0 {
            return k[0].1;
        }
        for w in k.windows(2) {
            if t <= w[1].0 {
                let u = (t - w[0].0) / (w[1].0 - w[0].0);
                return w[0].1 + (w[1].1 - w[0].1) * u;
            }
        }
        k[k.len() - 1].1
    }
    let sx = if s.dir < 0 { 1.0 } else { -1.0 };
    (curve(&XK, s.anim_t) * sx, curve(&YK, s.anim_t))
}

/// DamageReceiver.enabled de la seta (curva m_Enabled del clip Shoot: 0.125 -> 3.0833).
pub fn damageable(s: &Shooter, kind: u8) -> bool {
    kind == SH_LOBBER || (s.anim == SA_SHOOT && s.anim_t >= 0.125 && s.anim_t < 3.083_333_3)
}

/// Collider (centro y radio).
pub fn collider(s: &Shooter, kind: u8, d: &ShooterDef) -> (f32, f32, f32) {
    if kind == SH_LOBBER {
        (d.x + LOBBER_OFF.0, d.y + LOBBER_OFF.1, LOBBER_R)
    } else {
        let o = mush_offset(s);
        (d.x + o.0, d.y + o.1, MUSH_R)
    }
}

/// Proyectil de un disparador.
#[derive(Clone, Copy, Default)]
pub struct Shot {
    pub active: bool,
    pub kind: u8,
    pub pink: bool,
    pub rendered: bool,
    pub x: f32,
    pub y: f32,
    pub sx: f32,
    pub sy: f32,
    /// Speed (transform.right * Speed por FixedDelta).
    pub speed: f32,
    pub acc: f32,
    pub life: f32,
    pub dist0: (f32, f32),
}

/// Explosion del Lobber.
#[derive(Clone, Copy, Default)]
pub struct Explosion {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
}

/// Shoot() ArcAimedAtPlayer: (angulo, velocidad).
pub fn arc_aim(kind: u8, s: &Shooter, d: &ShooterDef, root: (f32, f32), target: (f32, f32)) -> (f32, f32) {
    let (min_a, max_a, min_s, max_s, g) = if kind == SH_LOBBER {
        (LOBBER_ANGLE.0, LOBBER_ANGLE.1, LOBBER_SPEED.0, LOBBER_SPEED.1, LOBBER_GRAVITY)
    } else {
        (MUSH_ANGLE.0, MUSH_ANGLE.1, MUSH_SPEED.0, MUSH_SPEED.1, 0.0)
    };
    let mut num2 = f32::MAX;
    let mut num = max_a;
    let mut speed = max_s;
    let v = ((target.0 - root.0).abs(), target.1 - root.1);
    let (mut smin, mut smax) = (min_s, max_s);
    if v.1 > 0.0 && d.arc_extra > 0.0 {
        let t = smax / g;
        let h = smax * t - 0.5 * g * t * t;
        let h2 = h + v.1 * d.arc_extra;
        let t2 = crate::math::sqrtf(2.0 * h2 / g);
        smax = t2 * g;
        smin *= smax / max_s;
    }
    let lerp = |a: f32, b: f32, t: f32| a + (b - a) * t.clamp(0.0, 1.0);
    let mut k = 0.0f32;
    while k < 1.0 {
        let a = lerp(min_a, max_a, k);
        let sp = lerp(smin, smax, k);
        let dir = angle_dir(a);
        let (vx, vy) = (dir.0 * sp, dir.1 * sp);
        let n24 = v.0 / vx;
        let n25 = vy * n24 - 0.5 * g * n24 * n24;
        let n26 = (v.1 - n25).abs();
        let skip = g > 0.01 && vy - g * n24 > 0.0;
        if !skip && n26 < num2 {
            num2 = n26;
            num = a;
            speed = sp;
        }
        k += 0.01;
    }
    let facing = kind == SH_MUSHROOM;
    if (!facing && target.0 < d.x) || (facing && s.dir < 0) {
        num = 180.0 - num;
    }
    (num, speed)
}

/// ProjectileRoot en mundo (hijo del disparador: la escala x de la seta lo refleja).
pub fn root(s: &Shooter, kind: u8, d: &ShooterDef) -> (f32, f32) {
    let sx = if kind == SH_MUSHROOM && s.dir > 0 { -1.0 } else { 1.0 };
    (d.x + d.root.0 * sx, d.y + d.root.1)
}

pub fn new_shot(kind: u8, root: (f32, f32), angle: f32, speed: f32, pink: bool) -> Shot {
    let dir = angle_dir(angle);
    Shot {
        active: true,
        kind,
        pink,
        x: root.0,
        y: root.1,
        sx: dir.0,
        sy: dir.1,
        speed,
        dist0: root,
        ..Default::default()
    }
}

/// BasicProjectile.FixedUpdate -> Move().
pub fn shot_fixed(p: &mut Shot, dt: f32) {
    let g = if p.kind == SH_LOBBER { LOBBER_GRAVITY } else { 0.0 };
    p.x += p.sx * p.speed * dt;
    p.y += p.sy * p.speed * dt - p.acc * dt;
    p.acc += g * dt;
}

/// AbstractProjectile.Update: distancia (3000, solo Lobber), vida (10 s, solo Lobber) y salida de pantalla (solo seta).
pub fn shot_update(p: &mut Shot, cam: &Cam, dt: f32) {
    if p.kind == SH_LOBBER {
        let (dx, dy) = (p.x - p.dist0.0, p.y - p.dist0.1);
        if dx * dx + dy * dy >= 3000.0 * 3000.0 || p.life >= 10.0 {
            p.active = false;
        }
    }
    p.life += dt;
    if p.kind == SH_MUSHROOM {
        let on = cam_contains(cam, (p.x, p.y), (150.0, 150.0));
        if p.rendered && !on {
            p.active = false;
        }
        p.rendered |= on;
    }
}

/// ForestPlatformingLevelLobberProjectile.OnCollisionGround/Other: explota en suelo solido o al caer sobre una
/// plataforma que no se atraviesa.
pub fn lobber_hits_ground(p: &Shot, g: &super::super::game::ForestGame) -> bool {
    use super::super::geom::{GROUND, corners_with_axes};
    use super::super::motor::collider;
    let falling = p.acc.abs() > p.sy * p.speed;
    for i in super::super::motor::candidates::cast(GROUND, super::super::geom::Dir::Down, p.x, LOBBER_SHOT_R, 0.0) {
        let (c, dx, dy) = collider(g, i);
        if c.kind != GROUND || !g.col_enabled(i) {
            continue;
        }
        if c.platform && (c.fall_through || !falling) {
            continue;
        }
        // circulo r 20 contra la caja girada: punto mas cercano en el espacio local de la caja
        let (s, co) = if c.rot == 0.0 { (0.0, 1.0) } else {
            super::super::projectiles::axes(i as usize, c.rot.to_radians())
        };
        let k = corners_with_axes(&c, dx, dy, (s, co));
        let (cx, cy) = ((k[0].0 + k[2].0) * 0.5, (k[0].1 + k[2].1) * 0.5);
        let (rx, ry) = (p.x - cx, p.y - cy);
        let (lx, ly) = (rx * co + ry * s, -rx * s + ry * co);
        let (qx, qy) = (lx.clamp(-c.hw, c.hw), ly.clamp(-c.hh, c.hh));
        if (lx - qx) * (lx - qx) + (ly - qy) * (ly - qy) <= LOBBER_SHOT_R * LOBBER_SHOT_R {
            return true;
        }
    }
    false
}
