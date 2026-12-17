//! TreePlatformingLevelWoodpecker (PlatformingLevelShootingEnemy con _triggerType TriggerVolumes): triggerVolumes_cr
//! decide cuando "dispara" y Shoot() arranca move_down_cr (baja, avisa, pica contra el suelo y vuelve a subir).
//! Sin DamageReceiver (Start lo apaga): no se le puede pegar; su BoxCollider2D dana por contacto todo el tiempo.
//! Fuente: TreePlatformingLevelWoodpecker.cs, PlatformingLevelShootingEnemy.cs (triggerVolumes_cr, IsPlayerInVolumes),
//! Woodpecker.controller y EnemyProperties "woodpecker" de data_enemies.asset.
use super::cr::UWait;
use super::types::WoodpeckerDef;
use super::util::rnd;
use super::wp_anim::*;
use crate::animctl::MiniAnimator;

/// EnemyProperties woodpecker: WoodpeckermoveDownTime, WoodpeckerWarningDuration, WoodpeckerAttackDuration,
/// WoodpeckermoveUpTime y ProjectileDelay (1-1).
pub const MOVE_DOWN: f32 = 0.6;
pub const WARNING: f32 = 0.4;
pub const ATTACK: f32 = 0.7;
pub const MOVE_UP: f32 = 0.9;
pub const DELAY: (f32, f32) = (1.0, 1.0);
/// move_down_cr: tramo midPos -> endPos (while t < 0.2 con Lerp de t / 0.5) y altura de midPos sobre endPos.
const MID_TIME: f32 = 0.2;
const MID_DIV: f32 = 0.5;
const MID_UP: f32 = 200.0;
/// CupheadLevelCamera.Current.Shake(10, WoodpeckerAttackDuration).
pub const SHAKE: f32 = 10.0;

// triggerVolumes_cr
const TV_OFF: u8 = 0;
/// Comprueba el volumen y cede; si estaba dentro, el cuadro siguiente sigue en TV_AFTER.
const TV_CHECK: u8 = 1;
const TV_AFTER: u8 = 2;
const TV_INITIAL: u8 = 3;
const TV_DELAY: u8 = 4;

// move_down_cr
pub const CR_NONE: u8 = 0;
pub const CR_DOWN: u8 = 1;
pub const CR_WARN: u8 = 2;
pub const CR_MID: u8 = 3;
pub const CR_ATTACK: u8 = 4;
pub const CR_UP: u8 = 5;
/// Ultimo `yield return null` tras isDown = false.
pub const CR_END: u8 = 6;

/// Bits de lo que paso en el cuadro (para sonido y camara).
pub const WE_SHAKE: u8 = 1;
pub const WE_ATTACK_SOUND: u8 = 2;

#[derive(Clone, Copy)]
pub struct Woodpecker {
    pub x: f32,
    pub y: f32,
    /// Variable `start` de move_down_cr (origen del tramo en curso).
    pub from: (f32, f32),
    pub cr: u8,
    pub t: f32,
    pub wait: UWait,
    pub is_down: bool,
    pub tv: u8,
    pub tv_wait: UWait,
    pub has_fired: bool,
    /// _projectileDelay (OnStart).
    pub delay: f32,
    pub anim: MiniAnimator,
    /// Destruido (Die de la base en OnLevelEnd).
    pub gone: bool,
}

pub fn init(d: &WoodpeckerDef) -> Woodpecker {
    let anim = MiniAnimator::new(&TABLE, true);
    Woodpecker {
        x: d.x,
        y: d.y,
        from: (d.x, d.y),
        cr: CR_NONE,
        t: 0.0,
        wait: UWait::default(),
        is_down: false,
        tv: TV_OFF,
        tv_wait: UWait::default(),
        has_fired: false,
        delay: 0.0,
        anim,
        gone: false,
    }
}

/// midPos = (endPos.x, endPos.y + 200).
fn mid(d: &WoodpeckerDef) -> (f32, f32) {
    (d.end.0, d.end.1 + MID_UP)
}

/// EaseUtils.Ease(easeInOutSine, 0, 1, v).
fn ease_in_out_sine(v: f32) -> f32 {
    -0.5 * (crate::math::cosf(core::f32::consts::PI * v) - 1.0)
}

/// Vector2.Lerp (t limitado a [0, 1]).
fn lerp(a: (f32, f32), b: (f32, f32), t: f32) -> (f32, f32) {
    let t = t.clamp(0.0, 1.0);
    (a.0 + (b.0 - a.0) * t, a.1 + (b.1 - a.1) * t)
}

/// IsPlayerInVolumes: RectUtils.NewFromCenter(position, boxSize) desplazado por transform.position; Rect.Contains.
pub fn in_volume(w: &Woodpecker, d: &WoodpeckerDef, p: (f32, f32)) -> bool {
    let (cx, cy) = (d.vol.0 + w.x, d.vol.1 + w.y);
    let (x0, y0) = (cx - d.vol.2 * 0.5, cy - d.vol.3 * 0.5);
    p.0 >= x0 && p.0 < x0 + d.vol.2 && p.1 >= y0 && p.1 < y0 + d.vol.3
}

/// OnStart: _projectileDelay = ProjectileDelay.RandomFloat() y triggerVolumes_cr (su primera vuelta corre ya).
pub fn on_start(w: &mut Woodpecker, d: &WoodpeckerDef, rng: &mut u32, pc: (f32, f32)) {
    w.delay = rnd(rng, DELAY);
    check(w, d, pc);
}

/// Cabeza del `while (!within)`: mira el volumen y cede.
fn check(w: &mut Woodpecker, d: &WoodpeckerDef, pc: (f32, f32)) {
    w.tv = if in_volume(w, d, pc) { TV_AFTER } else { TV_CHECK };
}

/// Update: triggerVolumes_cr y move_down_cr. Devuelve WE_*.
pub fn update(w: &mut Woodpecker, d: &WoodpeckerDef, rng: &mut u32, pc: (f32, f32), dt: f32) -> u8 {
    let mut ev = 0u8;
    // move_down_cr que ya estaba en marcha (la de este cuadro, si Shoot la arranca abajo, corre dentro de Shoot)
    if w.cr != CR_NONE {
        ev |= run(w, d, dt);
    }
    match w.tv {
        TV_CHECK => check(w, d, pc),
        TV_AFTER => {
            if !w.has_fired {
                w.tv_wait = UWait::start(rnd(rng, d.initial), dt);
                w.tv = TV_INITIAL;
            } else {
                ev |= shoot(w, d, dt);
                w.tv_wait = UWait::start(w.delay, dt);
                w.tv = TV_DELAY;
            }
        }
        TV_INITIAL => {
            if w.tv_wait.poll(dt) {
                w.has_fired = true;
                check(w, d, pc); // continue
            }
        }
        TV_DELAY => {
            if w.tv_wait.poll(dt) {
                check(w, d, pc);
            }
        }
        _ => {}
    }
    // Animator (despues de los Update y corrutinas)
    if w.anim.step(&TABLE, dt) & (1 << EV_SOUNDWOODPECKERSTART) != 0 {
        ev |= WE_ATTACK_SOUND;
    }
    ev
}

/// Shoot(): if (!isDown) StartCoroutine(move_down_cr()).
fn shoot(w: &mut Woodpecker, d: &WoodpeckerDef, dt: f32) -> u8 {
    if w.is_down {
        return 0;
    }
    w.is_down = true;
    w.anim.set_bool(P_MOVINGDOWN, true);
    w.t = 0.0;
    w.from = (w.x, w.y);
    w.cr = CR_DOWN;
    run(w, d, dt)
}

/// Una vuelta de move_down_cr hasta su siguiente yield.
fn run(w: &mut Woodpecker, d: &WoodpeckerDef, dt: f32) -> u8 {
    let mut ev = 0u8;
    loop {
        match w.cr {
            CR_DOWN => {
                if w.t < MOVE_DOWN {
                    (w.x, w.y) = lerp(w.from, mid(d), ease_in_out_sine(w.t / MOVE_DOWN));
                    w.t += dt;
                    return ev;
                }
                (w.x, w.y) = mid(d);
                w.from = (w.x, w.y);
                w.wait = UWait::start(WARNING, dt);
                w.cr = CR_WARN;
                return ev;
            }
            CR_WARN => {
                if !w.wait.poll(dt) {
                    return ev;
                }
                w.anim.set_trigger(P_CONTINUE);
                w.t = 0.0;
                w.cr = CR_MID;
            }
            CR_MID => {
                if w.t < MID_TIME {
                    (w.x, w.y) = lerp(w.from, d.end, w.t / MID_DIV);
                    w.t += dt;
                    return ev;
                }
                w.t = 0.0;
                (w.x, w.y) = d.end;
                w.from = d.end;
                w.anim.set_bool(P_ISATTACKING, true);
                ev |= WE_SHAKE;
                w.wait = UWait::start(ATTACK, dt);
                w.cr = CR_ATTACK;
                return ev;
            }
            CR_ATTACK => {
                if !w.wait.poll(dt) {
                    return ev;
                }
                w.anim.set_bool(P_ISATTACKING, false);
                w.cr = CR_UP;
            }
            CR_UP => {
                if w.t < MOVE_UP {
                    (w.x, w.y) = lerp(w.from, (d.x, d.y), ease_in_out_sine(w.t / MOVE_UP));
                    w.t += dt;
                    return ev;
                }
                w.anim.set_bool(P_MOVINGDOWN, false);
                w.is_down = false;
                w.cr = CR_END;
                return ev;
            }
            _ => {
                w.cr = CR_NONE;
                return ev;
            }
        }
    }
}

/// BoxCollider2D en mundo: centro y semiejes locales (escalados) con el giro del transform.
pub fn obb(w: &Woodpecker, d: &WoodpeckerDef) -> (f32, f32, f32, f32, f32) {
    let r = d.rot.to_radians();
    let (c, s) = (crate::math::cosf(r), crate::math::sinf(r));
    let (ox, oy) = (d.off.0 * d.sx, d.off.1 * d.sy);
    let (hw, hh) = (d.size.0 * d.sx * 0.5, d.size.1 * d.sy * 0.5);
    (w.x + c * ox - s * oy, w.y + s * ox + c * oy, hw, hh, d.rot)
}

/// Collider2D.bounds (AABB del collider girado): centro y semiejes.
pub fn bounds(w: &Woodpecker, d: &WoodpeckerDef) -> (f32, f32, f32, f32) {
    let (cx, cy, hw, hh, rot) = obb(w, d);
    let r = rot.to_radians();
    let (c, s) = (crate::math::cosf(r).abs(), crate::math::sinf(r).abs());
    (cx, cy, c * hw + s * hh, s * hw + c * hh)
}

/// Contacto con una caja alineada (centro px, py y semiejes): separacion por ejes (SAT) de la caja girada.
pub fn touches_box(w: &Woodpecker, d: &WoodpeckerDef, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let (cx, cy, hw, hh, rot) = obb(w, d);
    let r = rot.to_radians();
    let (c, s) = (crate::math::cosf(r), crate::math::sinf(r));
    let (dx, dy) = (px - cx, py - cy);
    // ejes del mundo
    if dx.abs() > phw + c.abs() * hw + s.abs() * hh || dy.abs() > phh + s.abs() * hw + c.abs() * hh {
        return false;
    }
    // ejes de la caja girada
    let (lx, ly) = (dx * c + dy * s, -dx * s + dy * c);
    lx.abs() <= hw + phw * c.abs() + phh * s.abs() && ly.abs() <= hh + phw * s.abs() + phh * c.abs()
}
