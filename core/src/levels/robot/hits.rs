//! Blancos del avion, dano (con el reparto de `TotalHealth`), parry y contacto.
use super::arms::OFF;
use super::foes::{BOMB_R, SHOTBOT_HALF};
use super::inventor::{BLOCK_HALF, GEM_R};
use super::*;
use crate::levels::boss::flash_again;

pub const HEAD: u8 = 0;
pub const CHEST: u8 = 1;
pub const HEART: u8 = 2;
pub const HATCH: u8 = 3;
pub const HELI_BODY: u8 = 4;
pub const INV_BODY: u8 = 5;
pub const INV_CORE: u8 = 6;
pub const BOMB0: u8 = 7;
pub const BOT0: u8 = BOMB0 + N_BOMBS as u8;
/// Los orbes tienen `DamageReceiver` y 9999 de vida: suenan a golpe y dan medidor, pero no se rompen.
pub const ORB0: u8 = BOT0 + N_SHOTBOTS as u8;
pub const ID_END: u8 = ORB0 + N_ORBS as u8;

/// Cuerpo del robot (no recibe dano, pero choca): torso y cintura. La cabeza se mueve (`Giant::head_body`).
const BODY: [Box4; 2] = [(77.0, -139.0, 163.4, 184.1), (82.0, -346.0, 117.2, 93.8)];

type Box4 = (f32, f32, f32, f32);

fn inside(p: Probe, b: Box4) -> bool {
    p.hits_box(b.0, b.1, b.2, b.3)
}

fn bounding(p: Probe) -> Box4 {
    match p {
        Probe::Circle(x, y, r) => (x, y, r, r),
        Probe::Box(x, y, hw, hh) | Probe::Obb(x, y, hw, hh, _) => (x, y, hw, hh),
    }
}

/// Separacion de ejes entre un triangulo y una caja alineada.
pub(super) fn triangle_box(t: &[(f32, f32); 3], (bx, by, hw, hh): Box4) -> bool {
    let axes = [(1.0, 0.0), (0.0, 1.0)]
        .into_iter()
        .chain((0..3).map(|i| (t[(i + 1) % 3].1 - t[i].1, t[i].0 - t[(i + 1) % 3].0)));
    for (ax, ay) in axes {
        let (mut lo, mut hi) = (f32::MAX, f32::MIN);
        for &(x, y) in t {
            let d = x * ax + y * ay;
            (lo, hi) = (lo.min(d), hi.max(d));
        }
        let (c, r) = (bx * ax + by * ay, hw * ax.abs() + hh * ay.abs());
        if c + r < lo || c - r > hi {
            return false;
        }
    }
    true
}

impl RobotState {
    /// Caja de un blanco que ahora mismo puede recibir dano.
    pub(super) fn target_box(&self, id: u8) -> Option<Box4> {
        if self.life.dead {
            return None;
        }
        let g = &self.giant;
        let giant = self.stage == GIANT && self.frame > INTRO_FRAMES;
        match id {
            HEAD => (giant && g.head_hp > 0.0).then(|| g.head_box(self.frame)),
            CHEST => (giant && g.chest_hp > 0.0).then(|| g.chest_box()),
            HEART => (giant && g.heart_out()).then(|| g.heart_box()),
            HATCH => (giant && g.hatch_hp > 0.0).then(|| g.hatch_box(self.frame)),
            HELI_BODY => self.heli_box(),
            // la maquina y el doctor son un solo `DamageReceiver`: un blanco con dos cajas (`touches`)
            INV_BODY => None,
            INV_CORE => (self.stage == INVENTOR).then(|| self.inv.boxes()).flatten().map(|(body, core)| core.unwrap_or(body)),
            _ if id < BOT0 => {
                let b = &self.bombs[(id - BOMB0) as usize];
                let (x, y) = b.center();
                (b.age != 0 && b.blast == 0).then_some((x, y, BOMB_R, BOMB_R))
            }
            _ if id < ORB0 => {
                let b = &self.bots[(id - BOT0) as usize];
                b.pos().map(|(x, y)| (x, y, SHOTBOT_HALF.0, SHOTBOT_HALF.1))
            }
            _ => {
                let o = self.orbs.get((id - ORB0) as usize)?;
                (o.age != 0).then(|| o.box_())
            }
        }
    }

    pub(super) fn touches(&self, id: u8, probe: Probe) -> bool {
        self.target_box(id).is_some_and(|b| inside(probe, b))
            || (id == INV_CORE && self.stage == INVENTOR && self.inv.boxes().is_some_and(|(body, _)| inside(probe, body)))
    }

    pub(super) fn first_hit(&self, probe: Probe) -> Option<u8> {
        (0..ID_END).find(|&id| self.touches(id, probe))
    }

    /// Lo que se come las balas y las bombas del avion sin recibir dano (`CollisionDeath.Other` y `Enemies`): el rayo
    /// de los orbes, el haz de la antena, los brazos retorcidos y las paredes electricas.
    pub(super) fn blocks(&self, probe: Probe) -> bool {
        let p = self.props();
        self.orbs.iter().filter_map(|o| o.lasers(p)).flatten().any(|b| inside(probe, b))
            || (self.giant.head.laser_live(p) && triangle_box(&self.laser_triangle(), bounding(probe)))
            || self.arms.hurt_box().is_some_and(|b| inside(probe, b))
            || self.inv.blocks.iter().filter(|b| b.age != 0).any(|b| {
                let (x, y) = b.pos(p);
                inside(probe, (x, y, BLOCK_HALF.0, BLOCK_HALF.1))
            })
    }

    /// Caja que representa al jefe en `state.enemy`.
    pub(super) fn main_box(&self) -> Box4 {
        match self.stage {
            GIANT if self.giant.heart_out() => self.giant.heart_box(),
            GIANT => (ROOT_X + self.giant.dx + 77.0, -139.0, 163.4, 184.1),
            HELI => self.heli.box_(),
            INVENTOR => self.inv.boxes().map_or((self.inv.x, self.inv.y, 70.0, 90.0), |(body, core)| core.unwrap_or(body)),
            _ => (ROOT_X + self.giant.dx, 100.0, 90.0, 90.0),
        }
    }

    /// `BossLife::hit` sin cortar el destello en marcha.
    fn hurt_boss(&mut self, state: &mut GameState, dmg: f32) {
        let flash = flash_again(state.enemy.hit_flash);
        self.life.hit(state, dmg);
        state.enemy.hit_flash = flash;
    }

    pub(super) fn damage(&mut self, state: &mut GameState, id: u8, dmg: f32) {
        if self.life.dead || self.target_box(id).is_none() || dmg <= 0.0 {
            return;
        }
        if id >= BOMB0 {
            return self.damage_minion(id, dmg);
        }
        let hp = match id {
            HEAD => Some(&mut self.giant.head_hp),
            CHEST => Some(&mut self.giant.chest_hp),
            HEART => Some(&mut self.giant.heart_hp),
            HATCH => Some(&mut self.giant.hatch_hp),
            _ => None,
        };
        let Some(hp) = hp else {
            // cabeza voladora e inventor: todo va a `TotalHealth`
            self.hurt_boss(state, dmg);
            if matches!(self.stage, FALLING | HELI) {
                self.heli.hp -= dmg;
                if self.heli.hp <= 0.0 && !self.life.dead {
                    self.start_inventor();
                }
            }
            return;
        };
        let took = dmg.min(*hp);
        *hp -= took;
        let broke = *hp <= 0.0;
        // en Simple el corazon es el ultimo golpe: que el redondeo no deje el jefe con 0.001 de vida
        let last = broke && id == HEART && self.difficulty == DIFF_EASY;
        self.hurt_boss(state, if last { self.life.hp } else { took });
        if !broke {
            return;
        }
        if id != HEART {
            self.part_broke();
        }
        match id {
            HEAD => self.head_broke(),
            HATCH => self.hatch_broke(),
            CHEST => self.giant.chest_dead_at = self.frame,
            _ if !self.life.dead => self.fall(&mut state.rng),
            _ => {
                self.giant.head.laser_off();
                self.arms.leave(true, &mut state.rng);
            }
        }
    }

    fn damage_minion(&mut self, id: u8, dmg: f32) {
        if id >= ORB0 {
            return;
        }
        if id < BOT0 {
            let b = &mut self.bombs[(id - BOMB0) as usize];
            b.flash = flash_again(b.flash);
            b.hp -= dmg;
            if b.hp <= 0.0 {
                b.explode();
            }
        } else {
            let b = &mut self.bots[(id - BOT0) as usize];
            b.flash = flash_again(b.flash);
            b.hp -= dmg;
            if b.hp <= 0.0 {
                *b = Shotbot::default();
            }
        }
    }

    /// Gemas rosas y orbes con escudo.
    pub(super) fn take_parry(&mut self, probe_r: (f32, f32, f32)) -> Option<(f32, f32)> {
        let (px, py, r) = probe_r;
        let probe = Probe::Circle(px, py, r);
        let p = self.props();
        for o in self.orbs.iter_mut().filter(|o| o.pink()) {
            let b = o.box_();
            if probe.hits_box(b.0, b.1, b.2, b.3) {
                (o.open, o.open_at) = (true, o.age);
                return Some((o.x, o.y));
            }
        }
        for w in self.inv.waves.iter_mut().filter(|w| w.age != 0) {
            for i in 0..w.count(p) {
                if w.pink(i) && w.gone & (1 << i) == 0 {
                    let (x, y, deg) = w.bullet(p, i);
                    let (cx, cy) = inventor::gem_hit(x, y, deg);
                    if probe.hits_circle(cx, cy, GEM_R) {
                        w.gone |= 1 << i;
                        return Some((cx, cy));
                    }
                }
            }
        }
        None
    }

    /// ¿Algo lastima a la caja del avion? Las bombas estallan y las gemas se gastan al tocarlo; lo demas sigue su camino
    /// (`CollisionDeath.Player` de cada prefab).
    pub(super) fn touch_player(&mut self, area: Box4) -> bool {
        if self.life.dead {
            return false;
        }
        let probe = Probe::Box(area.0, area.1, area.2, area.3);
        let p = self.props();
        let mut hit = false;
        hit |= self.shots.active().iter().any(|s| s.kind != 0 && probe.hits_circle(s.x, s.y, s.r));
        for b in self.bombs.iter_mut().filter(|b| b.age != 0) {
            if b.circle().is_some_and(|c| probe.hits_circle(c.0, c.1, c.2)) {
                b.explode();
                hit = true;
            }
        }
        hit |= self
            .bots
            .iter()
            .filter_map(Shotbot::pos)
            .any(|(x, y)| inside(probe, (x, y, SHOTBOT_HALF.0, SHOTBOT_HALF.1)));
        // del orbe solo lastima el rayo: `DamagesType.Player` es 0 en `Robot_Orb.prefab`, y en las trazas el avion lo
        // atraviesa siete veces sin perder vida
        hit |= self.orbs.iter().filter_map(|o| o.lasers(p)).flatten().any(|b| inside(probe, b));
        if self.stage == GIANT {
            let x = ROOT_X + self.giant.dx;
            let head = self.giant.head_body(self.frame);
            hit |= BODY.iter().copied().chain(head).any(|b| inside(probe, (x + b.0, b.1, b.2, b.3)));
            hit |= self.giant.head.laser_live(p) && triangle_box(&self.laser_triangle(), area);
        }
        if self.arms.kind != OFF {
            hit |= self.arms.hurt_box().is_some_and(|b| inside(probe, b));
        }
        hit |= self.heli_box().is_some_and(|b| inside(probe, b));
        if self.stage == INVENTOR {
            hit |= self.inv.boxes().is_some_and(|(body, core)| inside(probe, body) || core.is_some_and(|c| inside(probe, c)));
            for w in self.inv.waves.iter_mut().filter(|w| w.age != 0) {
                for i in 0..w.count(p) {
                    let (x, y, deg) = w.bullet(p, i);
                    let (cx, cy) = inventor::gem_hit(x, y, deg);
                    if w.gone & (1 << i) == 0 && probe.hits_circle(cx, cy, GEM_R) {
                        w.gone |= 1 << i;
                        hit = true;
                    }
                }
            }
            for b in self.inv.blocks.iter().filter(|b| b.age != 0) {
                let (x, y) = b.pos(p);
                hit |= inside(probe, (x, y, BLOCK_HALF.0, BLOCK_HALF.1));
            }
        }
        hit
    }
}

// --- tabla de enganches (`levels::hooks`) ---

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    match g.first_hit(Probe::Circle(x, y, r)) {
        Some(id) => {
            g.target = id;
            true
        }
        None => g.blocks(Probe::Circle(x, y, r)),
    }
}

pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    !g.life.dead && (0..ID_END).any(|id| g.target_box(id).is_some())
}

pub fn target_damageable(state: &GameState) -> bool {
    let g = game_ref(state);
    g.target_box(g.target).is_some()
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    g.damage(state, g.target, dmg);
    sync_enemy(state, &g);
    *game(state) = g;
}

/// `DamageReceiver.pauseAnim_cr`: el super sacude la camara con cada golpe y apaga 0.15 s el Animator del que lo recibe.
/// Pecho y escotilla apagan ademas el del robot entero (`animatorsEffectedByPause`); la antena no tiene, y a los enemigos
/// sueltos no se les nota.
pub(super) fn super_pause(state: &mut GameState, id: u8) {
    let mut held = game(state).held;
    let was = held;
    crate::levels::hit_pause::start(state, &mut held);
    game(state).held = if id == HEAD || id >= BOMB0 { was } else { held };
}

pub fn try_parry(state: &mut GameState, _: f32) -> bool {
    let (x, y, ..) = game_ref(state).rig.plane.hurtbox();
    game(state).take_parry((x, y, crate::plane::PARRY_RADIUS)).is_some()
}

pub fn hits_player(state: &mut GameState, x: f32, cy: f32, hw: f32, hh: f32) -> bool {
    game(state).touch_player((x, cy, hw, hh))
}
