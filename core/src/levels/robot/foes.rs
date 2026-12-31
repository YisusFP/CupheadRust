//! Enemigos sueltos: Shotbots, bombas perseguidoras, orbes (con sus laseres) y balas.
use super::tables::{BLAST_R, SHOTBOT_PATH};
use super::*;
use crate::math::{cosf, sinf};

/// `Proj::tag` de las balas.
pub const BOLT: u8 = 0;
pub const NUT: u8 = 1;
pub const TWISTY_SHOT: u8 = 2;

pub const SHOTBOT_HALF: (f32, f32) = (35.5, 37.5);
pub const BOMB_R: f32 = 34.6;
/// Su circulo va por delante del `transform`, hacia donde vuela, y algo a la derecha: `m_Offset` (-42.06, 1.23) con el
/// giro de `spriteRotation` 180 (igual en los 2295 cuadros de bomba en vuelo de las tres trazas).
const BOMB_AHEAD: (f32, f32) = (42.06, -1.23);
/// `bomb_bot_explode` dura 37 cuadros; su collider crece y mengua con el dibujo (`BLAST_R`) y lastima hasta el 35.
const BOMB_BLAST_FRAMES: u16 = 37;
/// `homingEaseTime`: la bomba pasa del impulso inicial a perseguir en 4 s (`HomingProjectile.move_cr`).
const BOMB_EASE: f32 = 4.0;
/// `DestroyLifetime`: a los 20 s desaparece sin estallar.
const BOMB_LIFE: u16 = 1200;
/// Velocidad de los Shotbots con la que se midio `SHOTBOT_PATH`.
const SHOTBOT_BASE_SPEED: f32 = 380.0;
/// Orbe: escala 0.5 -> 1 en 0.9 s; sube hasta `y = -32.6` una vez a la izquierda de `OffsetAfterSpawn`.
/// `Robot_Orb.prefab`: `m_Offset` `(0, -2.65)`, `m_Size` `(77.62, 62.5)`.
pub const ORB_HALF: (f32, f32) = (38.8, 31.3);
const ORB_OFF_Y: f32 = -2.65;
const ORB_RISE_X: f32 = 174.5;
const ORB_TOP_Y: f32 = -32.6;
/// Laseres del orbe (`Robot_Orb.prefab`, verificados en `232745 f930` y `232817 f870`): `(dy, hw, hh)`.
const ORB_LASER_TOP: (f32, f32, f32) = (247.0, 14.2, 256.0);
const ORB_LASER_BTM: (f32, f32, f32) = (-249.0, 13.865, 256.0);

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Shotbot {
    /// Cuadros desde que nacio (0: libre).
    pub age: u16,
    /// Desplazamiento de la raiz al nacer: todo el recorrido sale de ahi.
    pub dx: f32,
    pub hp: f32,
    /// Cuadros de `SHOTBOT_PATH` que recorre en cada cuadro.
    pub pace: f32,
    /// `HitFlash` propio, como en `Bomb`.
    pub flash: f32,
}

impl Shotbot {
    /// Ultimo cuadro del recorrido.
    const LAST: f32 = 4.0 * (SHOTBOT_PATH.len() - 1) as f32;

    /// Centro actual, o `None` si ya salio de la tabla.
    pub fn pos(&self) -> Option<(f32, f32)> {
        if self.age == 0 {
            return None;
        }
        self.at((self.age - 1) as f32 * self.pace)
    }

    fn at(&self, n: f32) -> Option<(f32, f32)> {
        if n >= Self::LAST {
            return None;
        }
        let i = (n / 4.0) as usize;
        let k = n / 4.0 - i as f32;
        let (a, b) = (SHOTBOT_PATH[i], SHOTBOT_PATH[i + 1]);
        let mix = |a: i16, b: i16| a as f32 + (b - a) as f32 * k;
        Some((mix(a.0, b.0) + self.dx, mix(a.1, b.1)))
    }

    /// `transform`, que es donde va el dibujo: 6.6 px por detras del centro de su caja y 5.4 a la izquierda.
    pub fn root(&self) -> Option<(f32, f32)> {
        let (x, y) = self.pos()?;
        let rad = self.heading() * (core::f32::consts::PI / 180.0);
        let (s, c) = (sinf(rad), cosf(rad));
        Some((x - 6.6 * c - 5.4 * s, y - 6.6 * s + 5.4 * c))
    }

    /// Hacia donde vuela, en grados (`transform.right`).
    pub fn heading(&self) -> f32 {
        let n = self.age as f32 * self.pace;
        let near = |n: f32| self.at(n.clamp(0.0, Self::LAST - 1.0));
        match (near(n - 3.0), near(n + 1.0)) {
            (Some(a), Some(b)) => super::super::proj::angle_of(b.0 - a.0, b.1 - a.1),
            _ => 180.0,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Bomb {
    /// Cuadros desde que nacio (0: libre).
    pub age: u16,
    /// Cuadros de explosion que quedan (0: volando).
    pub blast: u16,
    /// `timeBeforeHoming`, en cuadros.
    straight: u16,
    pub x: f32,
    pub y: f32,
    /// `homingDirection` en grados: apunta al avion desde que nace, aunque aun vuele con el impulso.
    deg: f32,
    pub hp: f32,
    /// Impulso inicial, siempre horizontal, y velocidad de este cuadro.
    launch: f32,
    pub vx: f32,
    pub vy: f32,
    pub flash: f32,
}

impl Bomb {
    /// Cuadros desde que estallo (solo con `blast > 0`).
    pub fn blast_age(&self) -> u16 {
        BOMB_BLAST_FRAMES - self.blast
    }

    /// Centro de su circulo en vuelo.
    pub fn center(&self) -> (f32, f32) {
        let (ux, uy) = super::super::proj::unit_to(0.0, 0.0, self.vx, self.vy);
        let (f, l) = BOMB_AHEAD;
        (self.x + ux * f - uy * l, self.y + uy * f + ux * l)
    }

    /// Circulo que lastima: la bomba, o su explosion mientras dure.
    pub fn circle(&self) -> Option<(f32, f32, f32)> {
        if self.age == 0 {
            return None;
        }
        if self.blast == 0 {
            let (x, y) = self.center();
            return Some((x, y, BOMB_R));
        }
        BLAST_R.get(self.blast_age() as usize).map(|&r| (self.x + 5.0, self.y + 4.0, r as f32))
    }

    /// `HomingProjectile.move_cr`: impulso, 4 s de transicion y persecucion.
    fn fly(&mut self, p: &Props, target: (f32, f32), dt: f32) {
        let want = super::super::proj::angle_of(target.0 - self.x, target.1 - self.y);
        let mut diff = crate::math::wrap_degrees(want - self.deg);
        if diff > 180.0 {
            diff -= 360.0;
        }
        self.deg += diff * (dt * p.bomb_turn).min(1.0);
        let t = (self.age as f32 - 1.0 - self.straight as f32) * dt;
        (self.vx, self.vy) = (self.launch, 0.0);
        if t >= 0.0 {
            let k = if t < BOMB_EASE { sinf(t / BOMB_EASE * core::f32::consts::FRAC_PI_2) } else { 1.0 };
            let rad = self.deg * (core::f32::consts::PI / 180.0);
            let (hx, hy) = (cosf(rad) * p.bomb_homing, sinf(rad) * p.bomb_homing);
            (self.vx, self.vy) = (self.launch + (hx - self.launch) * k, hy * k);
        }
        self.x += self.vx * dt;
        self.y += self.vy * dt;
    }

    pub fn explode(&mut self) {
        if self.blast == 0 {
            self.blast = BOMB_BLAST_FRAMES;
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Orb {
    /// Cuadros desde que salio (0: libre).
    pub age: u16,
    /// Lo parrearon: sin laseres.
    pub open: bool,
    /// Edad que tenia entonces.
    pub open_at: u16,
    pub x: f32,
    pub y: f32,
}

impl Orb {
    fn scale(&self) -> f32 {
        // `fade_in_cr`: de 0.5 a 1 en 0.9 s, easeInSine
        let t = self.age as f32 / 54.0;
        if t < 1.0 { 1.0 - 0.5 * cosf(t * core::f32::consts::FRAC_PI_2) } else { 1.0 }
    }

    /// Caja del orbe en mundo (`m_Offset.y = -2.65` escalado; trazas `232745 f348` y `232817 f294/f870`).
    pub fn box_(&self) -> (f32, f32, f32, f32) {
        let k = self.scale();
        (self.x, self.y + ORB_OFF_Y * k, ORB_HALF.0 * k, ORB_HALF.1 * k)
    }

    /// Rosa (se puede parrear) mientras tenga los escudos.
    pub fn pink(&self) -> bool {
        self.age != 0 && !self.open
    }

    /// Edad del orbe en la que empieza a abrirse (`slide_out_cr`). Trazas: `robot_orb_spark_start` 60 o 61 cuadros
    /// despues de salir, cuando el orbe ya tiene edad 2, y `robot_orb_spark_loop` 72 mas tarde.
    fn slide_at(p: &Props) -> u32 {
        frames(p.orb_open_delay) + 1
    }

    /// Edad del orbe en la que se despliegan los laseres.
    fn laser_on_at(p: &Props) -> u32 {
        Self::slide_at(p) + frames(p.orb_laser_delay) + 1
    }

    /// Para el dibujo: cuadros abriendose (0: cerrado) y cerrandose tras el parry.
    pub fn slide(&self, p: &Props) -> (u32, u32) {
        let (age, at) = (self.age as u32, Self::slide_at(p));
        let end = if self.open { self.open_at as u32 } else { age };
        (end.saturating_sub(at), if self.open { age - end } else { 0 })
    }

    pub fn laser_age(&self, p: &Props) -> u32 {
        (self.age as u32).saturating_sub(Self::laser_on_at(p))
    }

    /// Cajas de los dos laseres una vez desplegados.
    pub fn lasers(&self, p: &Props) -> Option<[(f32, f32, f32, f32); 2]> {
        let on = Self::laser_on_at(p);
        let (t, b) = (ORB_LASER_TOP, ORB_LASER_BTM);
        (self.pink() && self.age as u32 >= on)
            .then_some([(self.x, self.y + t.0, t.1, t.2), (self.x, self.y + b.0, b.1, b.2)])
    }
}

impl RobotState {
    pub(super) fn spawn_shot(&mut self, tag: u8, x: f32, y: f32, deg: f32, speed: f32) {
        let rad = deg * (core::f32::consts::PI / 180.0);
        let r = if tag == TWISTY_SHOT { 28.25 } else { 31.4 };
        let shot = Proj { kind: 1, tag, x, y, vx: cosf(rad) * speed, vy: sinf(rad) * speed, r, ..Proj::default() };
        self.shots.add(shot);
    }

    pub(super) fn spawn_shotbot(&mut self, dx: f32) {
        let (hp, pace) = (self.props().shotbot_hp, self.props().shotbot_speed / SHOTBOT_BASE_SPEED);
        if let Some(b) = self.bots.iter_mut().find(|b| b.age == 0) {
            *b = Shotbot { age: 1, dx, hp, pace, flash: 0.0 };
        }
    }

    /// `dir`: hacia donde sale, +1 derecha. `straight`: cuadros con el impulso entero antes de empezar a perseguir.
    pub(super) fn spawn_bomb(&mut self, x: f32, y: f32, dir: f32, straight: u32) {
        let (hp, launch) = (self.props().bomb_hp, dir * self.props().bomb_speed);
        let deg = if dir > 0.0 { 0.0 } else { 180.0 };
        if let Some(b) = self.bombs.iter_mut().find(|b| b.age == 0) {
            *b = Bomb { age: 1, straight: straight as u16, x, y, deg, hp, launch, vx: launch, ..Bomb::default() };
        }
    }

    pub(super) fn spawn_orb(&mut self, x: f32, y: f32) {
        if let Some(o) = self.orbs.iter_mut().find(|o| o.age == 0) {
            *o = Orb { age: 1, x, y, ..Orb::default() };
        }
    }

    pub(super) fn step_foes(&mut self, target: (f32, f32), dt: f32) {
        let p = self.props();
        for s in self.shots.active_mut() {
            if s.kind == 0 {
                continue;
            }
            s.x += s.vx * dt;
            s.y += s.vy * dt;
            if s.x.abs() > 760.0 || s.y.abs() > 480.0 {
                s.kind = 0;
            }
        }
        self.shots.trim();
        for b in self.bots.iter_mut().filter(|b| b.age != 0) {
            b.flash = (b.flash - dt).max(0.0);
            b.age += 1;
            if b.pos().is_none() {
                *b = Shotbot::default();
            }
        }
        for b in self.bombs.iter_mut().filter(|b| b.age != 0) {
            b.flash = (b.flash - dt).max(0.0);
            if b.blast > 0 {
                b.blast -= 1;
                if b.blast == 0 {
                    *b = Bomb::default();
                }
                continue;
            }
            if b.age > 1 {
                b.fly(p, target, dt); // el cuadro en que nace aun no se mueve
            }
            b.age += 1;
            if b.age >= BOMB_LIFE {
                *b = Bomb::default();
            }
        }
        self.touch_bombs();
        for o in self.orbs.iter_mut().filter(|o| o.age != 0) {
            o.age += 1;
            o.x -= p.orb_speed * dt;
            if o.x < ORB_RISE_X && o.y < ORB_TOP_Y {
                o.y = (o.y + 0.5 * p.orb_speed * dt).min(ORB_TOP_Y);
            }
            if o.x < crate::plane::SCREEN_BOUNDS.left - ORB_HALF.0 {
                *o = Orb::default();
            }
        }
    }

    /// `RobotLevelHatchBombBot.OnCollisionEnemy`: estallan contra las piezas del robot y contra otra bomba o su
    /// explosion. Al robot no le quitan vida: el C# guarda `bombBossDamage` pero solo dana al avion.
    fn touch_bombs(&mut self) {
        for i in 0..self.bombs.len() {
            let b = self.bombs[i];
            if b.age == 0 || b.blast > 0 {
                continue;
            }
            let (x, y) = b.center();
            let probe = Probe::Circle(x, y, BOMB_R);
            let part = (hits::HEAD..=hits::HATCH)
                .any(|id| self.target_box(id).is_some_and(|b| probe.hits_box(b.0, b.1, b.2, b.3)));
            let other = |j: usize| self.bombs[j].circle().is_some_and(|c| probe.hits_circle(c.0, c.1, c.2));
            if part || (0..self.bombs.len()).any(|j| j != i && other(j)) {
                self.bombs[i].explode();
            }
        }
    }
}
