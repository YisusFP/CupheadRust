//! Proyectiles de los enemigos (BasicProjectile): un solo pool. Se mueven en FixedUpdate y AbstractProjectile.Update los
//! destruye por tiempo o al salir de la camara (150 px) despues de haberse visto.
use super::super::camera::Cam;
use super::super::geom::{GROUND, circle_hits_box};
use super::super::motor::{COL_CAM_LEFT, candidates, collider};
use super::*;

/// BalloonShot, CannonProjectile, Magician_Bullet, Arcade_Bullet y HotdogProjectile.
pub const K_BALLOON: u8 = 0;
pub const K_CANNON: u8 = 1;
pub const K_MAGIC: u8 = 2;
pub const K_ARCADE: u8 = 3;
pub const K_HOTDOG: u8 = 4;

/// Vivos a la vez: 24 de tres globos reventados seguidos, 5 del canon, 4 de los magos, 10 de la maquina o 10 hot dogs.
pub const MAX: usize = 40;

pub const BALLOON_R: f32 = 14.0;
pub const CANNON_R: f32 = 40.0;
const MAGIC_R: f32 = 75.0;
const MAGIC_OFF: f32 = 9.325_329;
/// Arcade_Bullet: escala 0.75 y girada -90.
pub const ARCADE_SCALE: f32 = 0.75;
const ARCADE_R: f32 = 64.95 * ARCADE_SCALE;
/// anim_platforming_level_arcade_bullet_shot (loop 1.3333): m_Offset, tangentes planas.
const ARCADE_CLIP: f32 = 1.333_333_3;
const ARCADE_OFF: [(f32, f32, f32); 3] = [(0.0, -20.05, -12.47), (0.583_333, -8.2, 23.3), (1.291_667, -14.4, -9.86)];
/// Clip Death de la bala (evento Die en 0.3333, len 0.375).
const ARCADE_DEATH: f32 = 0.375;
/// HotdogProjectile por condimento (ketchup, mostaza, pepinillo): m_Offset.x y m_Size.x; alto 38.588.
const HOTDOG_BOX: [(f32, f32); 3] = [(-18.329_987, 125.0), (-10.0, 90.0), (-10.0, 100.0)];
/// scaleOnStart_cr: scaleFactor 5 por segundo desde 0.
const HOTDOG_GROW: f32 = 5.0;

const S_ACTIVE: u8 = 1;
const S_RENDERED: u8 = 2;
const S_DEAD: u8 = 4;
const S_PINK: u8 = 8;

#[derive(Clone, Copy, Default)]
pub struct Shot {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    /// lifetime (o tiempo muerto de la bala de la maquina).
    pub t: f32,
    pub kind: u8,
    /// Canon: color (0 rosa, 1 verde, 2 naranja). Hot dog: condimento; bit 4 = lado derecho. Mago: su indice.
    pub var: u8,
    flags: u8,
}

/// Forma de dano: circulo (hh < 0: x, y, r) o caja.
pub enum Form {
    Circle(f32, f32, f32),
    Box(f32, f32, f32, f32),
}

impl Shot {
    pub fn active(&self) -> bool {
        self.flags & S_ACTIVE != 0
    }
    /// Collider encendido.
    pub fn alive(&self) -> bool {
        self.flags & (S_ACTIVE | S_DEAD) == S_ACTIVE
    }
    pub fn pink(&self) -> bool {
        self.flags & S_PINK != 0
    }
    pub fn free(&mut self) {
        self.flags = 0;
    }
    /// localScale.x del hot dog, que crece al salir.
    pub fn scale(&self) -> f32 {
        if self.kind == K_HOTDOG { (self.t * HOTDOG_GROW).min(1.0) } else { 1.0 }
    }
    pub fn form(&self) -> Form {
        match self.kind {
            K_BALLOON => Form::Circle(self.x, self.y, BALLOON_R),
            K_CANNON => Form::Circle(self.x, self.y, CANNON_R),
            K_MAGIC => {
                let k = MAGIC_OFF / MAGICIAN_BULLET_SPEED;
                Form::Circle(self.x + self.vx * k, self.y + self.vy * k, MAGIC_R)
            }
            K_ARCADE => {
                let (ox, oy) = arcade_offset(self.t);
                Form::Circle(self.x + oy * ARCADE_SCALE, self.y - ox * ARCADE_SCALE, ARCADE_R)
            }
            _ => {
                let (ox, w) = HOTDOG_BOX[(self.var & 3).min(2) as usize];
                let k = self.scale();
                Form::Box(self.x + ox * k, self.y - 0.964_721_7, w * 0.5 * k, 19.294_067)
            }
        }
    }
    pub fn touches(&self, b: (f32, f32, f32, f32)) -> bool {
        match self.form() {
            Form::Circle(x, y, r) => util::circle_box(x, y, r, b.0, b.1, b.2, b.3),
            Form::Box(x, y, hw, hh) => util::box_box(x, y, hw, hh, b.0, b.1, b.2, b.3),
        }
    }
}

fn arcade_offset(t: f32) -> (f32, f32) {
    let t = t - ARCADE_CLIP * crate::math::floorf(t / ARCADE_CLIP);
    let k = usize::from(t >= ARCADE_OFF[1].0);
    let (a, b) = (ARCADE_OFF[k], ARCADE_OFF[k + 1]);
    let u = ((t - a.0) / (b.0 - a.0)).clamp(0.0, 1.0);
    let s = u * u * (3.0 - 2.0 * u);
    (a.1 + (b.1 - a.1) * s, a.2 + (b.2 - a.2) * s)
}

/// BasicProjectile.Create en el primer hueco libre.
pub fn spawn(shots: &mut [Shot; MAX], kind: u8, var: u8, pink: bool, pos: (f32, f32), v: (f32, f32)) {
    if let Some(s) = shots.iter_mut().find(|s| !s.active()) {
        let flags = if pink { S_ACTIVE | S_PINK } else { S_ACTIVE };
        *s = Shot { x: pos.0, y: pos.1, vx: v.0, vy: v.1, t: 0.0, kind, var, flags };
    }
}

/// FixedUpdate -> Move().
pub fn fixed(shots: &mut [Shot; MAX], dt: f32) {
    for s in shots.iter_mut().filter(|s| s.alive()) {
        s.x += s.vx * dt;
        s.y += s.vy * dt;
    }
}

/// CollisionDeath.Ground de las balas de la maquina: mueren al tocar un suelo solido.
pub fn collide(g: &mut ForestGame) {
    for i in 0..MAX {
        let s = g.en.shots[i];
        if s.kind != K_ARCADE || !s.alive() {
            continue;
        }
        let Form::Circle(x, y, r) = s.form() else { continue };
        let hit = candidates::solids(x, r).filter(|&k| k < COL_CAM_LEFT).any(|k| {
            let (c, dx, dy) = collider(&g.terrain, k);
            c.kind == GROUND && circle_hits_box(&c, dx, dy, x, y, r)
        });
        if hit {
            let s = &mut g.en.shots[i];
            s.flags |= S_DEAD;
            s.t = 0.0;
        }
    }
}

/// AbstractProjectile.Update.
pub fn update(en: &mut Enemies, cam: &Cam, dt: f32) {
    for i in 0..MAX {
        let s = &mut en.shots[i];
        if !s.active() {
            continue;
        }
        let life = match s.kind {
            K_MAGIC => f32::MAX, // DestroyLifetime 0: sin limite
            K_HOTDOG => 20.0,
            _ => 10.0,
        };
        let over = if s.flags & S_DEAD != 0 { s.t >= ARCADE_DEATH } else { s.t >= life };
        s.t += dt;
        let on = util::cam_contains(cam, (s.x, s.y), (150.0, 150.0));
        if !over && (on || s.flags & S_RENDERED == 0) {
            if on {
                s.flags |= S_RENDERED;
            }
            continue;
        }
        s.free();
        if s.kind == K_MAGIC {
            // OnDestroy -> OnProjectileDeath: SetTrigger("EndAttack")
            let k = s.var as usize;
            en.magicians[k].end_attack = true;
        }
    }
}
