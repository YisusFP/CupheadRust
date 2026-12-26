//! Enemigos sueltos: Shotbots, bombas perseguidoras, orbes (con sus laseres) y balas.
use super::tables::SHOTBOT_PATH;
use super::*;
use crate::math::{cosf, sinf};

/// `Proj::tag` de las balas.
pub const BOLT: u8 = 0;
pub const NUT: u8 = 1;
pub const TWISTY_SHOT: u8 = 2;

pub const SHOTBOT_HALF: (f32, f32) = (35.5, 37.5);
pub const BOMB_R: f32 = 34.6;
pub const BOMB_BLAST_R: f32 = 159.5;
/// `bomb_bot_explode` dura 37 cuadros y solo lastima en los primeros.
const BOMB_BLAST_FRAMES: u16 = 37;
pub const BOMB_BLAST_HURTS: u16 = 14;
/// Vida de la bomba del abdomen (traza: ~1202 cuadros).
const BOMB_LIFE: u16 = 1200;
/// Orbe: escala 0.5 -> 1 en 0.9 s; sube hasta `y = -32.6` una vez a la izquierda de `OffsetAfterSpawn`.
pub const ORB_HALF: (f32, f32) = (38.8, 31.3);
const ORB_RISE_X: f32 = 174.5;
const ORB_TOP_Y: f32 = -32.6;
/// Laseres del orbe: medias medidas y distancia de su centro al del orbe.
pub const ORB_LASER_HALF: (f32, f32) = (14.0, 256.0);
const ORB_LASER_UP: f32 = 249.7;
const ORB_LASER_DOWN: f32 = -246.4;
/// Apertura de los escudos.
const SLIDE: u32 = 30;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Shotbot {
    /// Cuadros desde que nacio (0: libre).
    pub age: u16,
    /// Desplazamiento de la raiz al nacer.
    pub dx: f32,
    pub hp: f32,
}

impl Shotbot {
    /// Centro actual, o `None` si ya salio de la tabla.
    pub fn pos(&self) -> Option<(f32, f32)> {
        if self.age == 0 {
            return None;
        }
        let n = (self.age - 1) as usize;
        let (i, k) = (n / 4, (n % 4) as f32 / 4.0);
        if i + 1 >= SHOTBOT_PATH.len() {
            return None;
        }
        let (a, b) = (SHOTBOT_PATH[i], SHOTBOT_PATH[i + 1]);
        let x = a.0 as f32 + (b.0 - a.0) as f32 * k;
        // el desplazamiento de la raiz solo afecta a la salida
        Some((x + self.dx * (1.0 - n as f32 / 60.0).max(0.0), a.1 as f32 + (b.1 - a.1) as f32 * k))
    }

    /// Hacia donde vuela, en grados (`transform.right`).
    pub fn heading(&self) -> f32 {
        let last = 4 * (SHOTBOT_PATH.len() as u16 - 1);
        let near = |age: u16| Shotbot { age: age.clamp(1, last), ..*self }.pos();
        match (near(self.age.saturating_sub(2)), near(self.age + 2)) {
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
    straight: u16,
    pub x: f32,
    pub y: f32,
    pub deg: f32,
    pub hp: f32,
}

impl Bomb {
    /// Cuadros desde que estallo (solo con `blast > 0`).
    pub fn blast_age(&self) -> u16 {
        BOMB_BLAST_FRAMES - self.blast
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
    pub fn half(&self) -> (f32, f32) {
        let k = 0.5 + 0.5 * (self.age as f32 / 54.0).min(1.0);
        (ORB_HALF.0 * k, ORB_HALF.1 * k)
    }

    /// Rosa (se puede parrear) mientras tenga los escudos.
    pub fn pink(&self) -> bool {
        self.age != 0 && !self.open
    }

    /// Edad del orbe en la que empieza a abrirse (`slide_out_cr`).
    fn slide_at(p: &Props) -> u32 {
        SLIDE + frames(p.orb_open_delay) - 18
    }

    /// Edad del orbe en la que se despliegan los laseres.
    fn laser_on_at(p: &Props) -> u32 {
        Self::slide_at(p) + frames(p.orb_laser_delay)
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
        let (hw, hh) = ORB_LASER_HALF;
        (self.pink() && self.age as u32 >= on)
            .then_some([(self.x, self.y + ORB_LASER_UP, hw, hh), (self.x, self.y + ORB_LASER_DOWN, hw, hh)])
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
        let hp = self.props().shotbot_hp;
        if let Some(b) = self.bots.iter_mut().find(|b| b.age == 0) {
            *b = Shotbot { age: 1, dx, hp };
        }
    }

    pub(super) fn spawn_bomb(&mut self, x: f32, y: f32, deg: f32, straight: u32) {
        let hp = self.props().bomb_hp;
        if let Some(b) = self.bombs.iter_mut().find(|b| b.age == 0) {
            *b = Bomb { age: 1, blast: 0, straight: straight as u16, x, y, deg, hp };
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
            b.age += 1;
            if b.pos().is_none() {
                *b = Shotbot::default();
            }
        }
        for b in self.bombs.iter_mut().filter(|b| b.age != 0) {
            if b.blast > 0 {
                b.blast -= 1;
                if b.blast == 0 {
                    *b = Bomb::default();
                }
                continue;
            }
            b.age += 1;
            let homing = b.age > b.straight;
            if homing {
                // `HomingProjectile`: gira hacia el avion una fraccion `dt * rotationSpeed` por cuadro
                let want = super::super::proj::angle_of(target.0 - b.x, target.1 - b.y);
                let mut diff = crate::math::wrap_degrees(want - b.deg);
                if diff > 180.0 {
                    diff -= 360.0;
                }
                b.deg += diff * (dt * p.bomb_turn).min(1.0);
            }
            let speed = if homing { p.bomb_homing } else { p.bomb_speed };
            let rad = b.deg * (core::f32::consts::PI / 180.0);
            b.x += cosf(rad) * speed * dt;
            b.y += sinf(rad) * speed * dt;
            if b.age >= BOMB_LIFE {
                b.explode();
            }
        }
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
}
