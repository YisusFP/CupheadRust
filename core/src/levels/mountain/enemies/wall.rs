//! MountainPlatformingLevelWall: muro con cara que sube y baja y escupe aceite que rebota. Solo recibe dano la cara
//! (Head, que ademas es ParrySwitch); el cuerpo dana al tocarlo. Al morir se lleva la plataforma solida.
use super::super::scene_gen::WALL_COLS;
use super::data::WALLS;
use super::types::*;
use super::util::{cam_contains, rnd};
use super::{Ctx, SFX_OIL_BOUNCE, SFX_WALL_ATTACK, SFX_WALL_DEATH, SFX_WALL_SPAWN};
use crate::levels::mountain::game::Terrain;
use crate::math::{atan2f, cosf, sinf, sqrtf};

/// EnemyDatabase: wall.
pub const HP: f32 = 60.0;
const FACE_TIME: f32 = 1.8;
const FACE_TRAVEL: f32 = 100.0;
const ATTACK_DELAY: (f32, f32) = (1.4, 2.2);
const V: (f32, f32) = (-350.0, 270.0);
const GRAVITY: f32 = 3000.0;
/// BoxCollider2D del muro y de la cara (offset y medios tamanos).
const BODY: (f32, f32, f32, f32) = (45.0, -123.0, 103.0, 208.74);
const HEAD: (f32, f32, f32, f32) = (-65.0, -130.0, 48.0, 67.5);
/// ParrySwitch.coolDown.
const COOLDOWN: f32 = 0.4;

pub const A_NONE: u8 = 0;
pub const A_INTRO: u8 = 1;
pub const A_IDLE: u8 = 2;
pub const A_DEATH: u8 = 3;
pub const A_DEATH_BOIL: u8 = 4;
const LEN: [f32; 5] = [1.0, 13.0 / 24.0, 9.0 / 24.0, 10.0 / 24.0, 6.0 / 24.0];
pub const FACE_NONE: u8 = 0;
pub const FACE_IDLE: u8 = 1;
pub const FACE_ATTACK: u8 = 2;
pub const FACE_DEATH: u8 = 3;
const FACE_LEN: [f32; 4] = [1.0, 0.25, 23.0 / 24.0, 10.0 / 24.0];
const EV_FACE_ON: f32 = 0.5;
const EV_SHOOT: f32 = 13.0 / 24.0;

#[derive(Clone, Copy, Default)]
pub struct Wall {
    pub anim: Anim,
    pub face: Anim,
    pub hp: f32,
    /// Desplazamiento de Head respecto a la escena y tween en curso.
    pub head_y: f32,
    pub from: f32,
    pub t: f32,
    pub wait: Delay,
    pub parry_t: f32,
    pub shots: u8,
    pub on: bool,
    pub dead: bool,
    pub gone: bool,
    pub up: bool,
    pub moving: bool,
    pub trig_attack: bool,
    /// Primer cuadro del parpadeo entre tweens (`yield return null`).
    pub pause: bool,
}

#[derive(Clone, Copy, Default)]
pub struct Oil {
    pub x: f32,
    pub y: f32,
    pub vy: f32,
    pub rot: f32,
    pub ground: f32,
    /// Tiempo en "Hit" (< 0 = volando) y espera antes de poder rebotar otra vez.
    pub hit_t: f32,
    pub block_t: f32,
    pub active: bool,
    pub pink: bool,
}

/// Uno cada ~2 s por muro; cruza la camara en ~4 s.
pub const OILS: usize = 6;
/// Wall_Projectile.prefab: CircleCollider2D, OffsetRoot1 y OffsetRoot.
pub const OIL_R: f32 = 33.31;
const ROOT_BEGIN: (f32, f32) = (-34.8, -50.4);
const ROOT_END: (f32, f32) = (-46.0, 84.0);
const HIT_LEN: f32 = 7.0 / 24.0;

pub fn init() -> Wall {
    Wall { hp: HP, wait: Delay::new(0.2), ..Default::default() }
}

fn place(i: usize, scroll: (f32, f32), p: (f32, f32)) -> (f32, f32) {
    if WALLS[i].scroll { (p.0 + scroll.0, p.1 + scroll.1) } else { p }
}

/// Collider del cuerpo: su Animator lo enciende al terminar "Wall_Intro", 33 cuadros despues que el de la cara (Steam
/// 233333: f3612 -> f3645 y f4960 -> f4993), y lo apaga al morir.
pub fn body(w: &Wall, i: usize, scroll: (f32, f32)) -> Option<(f32, f32, f32, f32)> {
    let (x, y) = place(i, scroll, (WALLS[i].x, WALLS[i].y));
    (w.on && !w.dead && w.anim.st != A_INTRO).then_some((x + BODY.0, y + BODY.1, BODY.2, BODY.3))
}

pub fn head_pos(w: &Wall, i: usize, scroll: (f32, f32)) -> (f32, f32) {
    let (x, y) = place(i, scroll, WALLS[i].head);
    (x, y + w.head_y)
}

/// Collider de la cara.
pub fn head(w: &Wall, i: usize, scroll: (f32, f32)) -> Option<(f32, f32, f32, f32)> {
    let (x, y) = head_pos(w, i, scroll);
    (w.on && !w.dead && w.parry_t <= 0.0).then_some((x + HEAD.0, y + HEAD.1, HEAD.2, HEAD.3))
}

pub fn update(w: &mut Wall, i: usize, oils: &mut [Oil; OILS], g: &mut Terrain, c: &mut Ctx, dt: f32) {
    if w.gone {
        return;
    }
    let scroll = g.scroll();
    if !w.on {
        if w.wait.poll(dt) && c.feet.0 >= place(i, scroll, (WALLS[i].trigger_x, 0.0)).0 {
            w.on = true;
            for k in WALL_COLS[i] {
                g.set_col_enabled(k, true);
            }
            w.anim.play(A_INTRO);
            *c.sfx |= SFX_WALL_SPAWN;
        } else {
            w.anim.step(LEN[0], dt);
        }
        return;
    }
    if w.parry_t > 0.0 {
        w.parry_t -= dt;
    }
    if w.dead {
        dying(w, i, g, dt);
        return;
    }
    if !w.moving && w.anim.st == A_IDLE {
        // move_cr sigue tras "Wall_Intro": shoot_cr y el vaiven de la cara (primero hacia abajo)
        w.moving = true;
        w.wait = Delay::new(rnd(c.rng, ATTACK_DELAY));
        w.t = 0.0;
        w.from = 0.0;
    }
    if w.moving {
        face_move(w, dt);
        if w.pause {
            // `yield return null` de shoot_cr tras SetTrigger("Attack")
            w.pause = false;
            w.wait = Delay::new(rnd(c.rng, ATTACK_DELAY));
        }
        if w.wait.poll(dt) {
            w.trig_attack = true;
            w.pause = true;
        }
    }
    if w.anim.step(LEN[w.anim.st as usize], dt) && w.anim.st == A_INTRO {
        w.anim.st = A_IDLE;
    }
    if w.anim.st == A_INTRO && fires(EV_FACE_ON, w.anim.t, dt) {
        w.face.play(FACE_IDLE);
        return;
    }
    if w.face.st == FACE_NONE {
        return;
    }
    if w.face.step(FACE_LEN[w.face.st as usize], dt) {
        w.face.st = if w.face.st == FACE_IDLE && w.trig_attack {
            w.trig_attack = false;
            FACE_ATTACK
        } else {
            FACE_IDLE
        };
    } else if w.face.st == FACE_ATTACK && fires(EV_SHOOT, w.face.t, dt) {
        shoot(w, i, oils, scroll);
        *c.sfx |= SFX_WALL_ATTACK;
    }
}

/// head.y con easeInOutSine entre +-100 px.
fn face_move(w: &mut Wall, dt: f32) {
    let to = if w.up { FACE_TRAVEL } else { -FACE_TRAVEL };
    if w.t < FACE_TIME - 1e-4 {
        w.head_y = lerp(w.from, to, in_out_sine(w.t / FACE_TIME));
        w.t += dt;
    } else {
        w.head_y = to;
        w.from = to;
        w.up = !w.up;
        w.t = 0.0;
    }
}

fn shoot(w: &mut Wall, i: usize, oils: &mut [Oil; OILS], scroll: (f32, f32)) {
    let d = &WALLS[i];
    let (x, y) = place(i, scroll, d.root);
    let ground = place(i, scroll, (0.0, d.ground_y)).1;
    let pink = w.shots == 2;
    w.shots = if pink { 0 } else { w.shots + 1 };
    if let Some(o) = oils.iter_mut().find(|o| !o.active) {
        *o = Oil { x, y: y + w.head_y, vy: V.1, rot: 0.0, ground, hit_t: -1.0, block_t: 0.0, active: true, pink };
    }
}

/// Die(): cara apagada, Wall_Death, 1.67 s y 0.65 s de desvanecido; luego Destroy.
pub fn die(w: &mut Wall, sfx: &mut u32) {
    w.dead = true;
    w.trig_attack = false;
    w.anim.play(A_DEATH);
    w.face.play(FACE_DEATH);
    w.wait = Delay::new(1.67 + 0.65);
    w.t = 0.0;
    *sfx |= SFX_WALL_DEATH;
}

fn dying(w: &mut Wall, i: usize, g: &mut Terrain, dt: f32) {
    // death_shake_cr: +-4 px en 0.01 s por lado
    w.up = !w.up;
    if w.anim.st == A_DEATH {
        if w.anim.step(LEN[A_DEATH as usize], dt) {
            w.anim.st = A_DEATH_BOIL;
        }
        return;
    }
    w.anim.step(LEN[A_DEATH_BOIL as usize], dt);
    if w.wait.poll(dt) {
        w.gone = true;
        for k in WALL_COLS[i] {
            g.set_col_enabled(k, false);
        }
    }
}

impl Oil {
    /// CircleCollider2D: "Boil" y "Hit" animan m_Offset, girado con el proyectil.
    pub fn circle(&self) -> (f32, f32, f32) {
        let (ox, oy) = if self.hit_t < 0.0 {
            (-17.1, -3.82)
        } else if self.hit_t < 5.0 / 24.0 {
            (-0.22, 34.0)
        } else if self.hit_t < 6.0 / 24.0 {
            (-36.8, 75.3)
        } else {
            (-20.2, -6.2)
        };
        let r = self.rot.to_radians();
        let (s, c) = (sinf(r), cosf(r));
        (self.x + ox * c - oy * s, self.y + ox * s + oy * c, OIL_R)
    }
    fn aim(&mut self) {
        self.rot = atan2f(-self.vy, -V.0).to_degrees();
    }
}

pub fn oil_fixed(o: &mut Oil, dt: f32) {
    if o.hit_t >= 0.0 {
        return;
    }
    o.x += V.0 * dt;
    o.y += o.vy * dt;
    o.vy -= GRAVITY * dt;
    o.aim();
}

pub fn oil_update(o: &mut Oil, c: &mut Ctx, dt: f32) {
    if !cam_contains(c.cam, (o.x, o.y), (0.0, 1000.0)) {
        o.active = false;
        return;
    }
    if o.hit_t >= 0.0 {
        let t = o.hit_t + dt;
        if fires(0.25, t, dt) {
            // ChangeRootEnd
            o.x += ROOT_END.0;
            o.y += ROOT_END.1;
            o.aim();
        }
        o.hit_t = if t >= HIT_LEN - 1e-4 { -1.0 } else { t };
        return;
    }
    if o.block_t > 0.0 {
        o.block_t -= dt; // handle_hit_ground_cr: 0.2 s mas con onGround = true
        return;
    }
    if o.y <= o.ground {
        // HandleHitGround y ChangeRootBeginning (con el giro del ultimo FixedUpdate)
        let r = o.rot.to_radians();
        let (s, k) = (sinf(r), cosf(r));
        o.x += ROOT_BEGIN.0 * k - ROOT_BEGIN.1 * s;
        o.y += ROOT_BEGIN.0 * s + ROOT_BEGIN.1 * k;
        o.rot = 0.0;
        o.vy = sqrtf(2.0 * V.1 / GRAVITY) * GRAVITY;
        o.hit_t = 0.0;
        o.block_t = 0.2;
        *c.sfx |= SFX_OIL_BOUNCE;
    }
}

/// OnActivate -> StartParryCooldown: la cara se apaga 0.4 s.
pub fn parried(w: &mut Wall) {
    w.parry_t = COOLDOWN;
}
