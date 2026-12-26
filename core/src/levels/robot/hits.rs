//! Blancos del avion, dano (con el reparto de `TotalHealth`), parry y contacto.
use super::arms::OFF;
use super::foes::{BOMB_BLAST_HURTS, BOMB_BLAST_R, BOMB_R, SHOTBOT_HALF};
use super::inventor::{BLOCK_HALF, GEM_R};
use super::*;

pub const HEAD: u8 = 0;
pub const CHEST: u8 = 1;
pub const HEART: u8 = 2;
pub const HATCH: u8 = 3;
pub const HELI_BODY: u8 = 4;
pub const INV_BODY: u8 = 5;
pub const INV_CORE: u8 = 6;
pub const BOMB0: u8 = 7;
pub const BOT0: u8 = BOMB0 + N_BOMBS as u8;
pub const ID_END: u8 = BOT0 + N_SHOTBOTS as u8;

/// Cuerpo del robot (no recibe dano, pero choca): torso, cintura y cuello.
const BODY: [(f32, f32, f32, f32); 3] =
    [(77.0, -139.0, 163.4, 184.1), (82.0, -346.0, 117.2, 93.8), (33.0, 180.0, 89.4, 174.4)];

type Box4 = (f32, f32, f32, f32);

fn inside(p: Probe, b: Box4) -> bool {
    p.hits_box(b.0, b.1, b.2, b.3)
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
            HELI_BODY if self.stage == HELI => self.heli.on().then(|| self.heli.box_()),
            HELI_BODY => None,
            INV_BODY | INV_CORE if self.stage == INVENTOR => self.inv.boxes().map(|b| b[(id - INV_BODY) as usize]),
            INV_BODY | INV_CORE => None,
            _ if id < BOT0 => {
                let b = &self.bombs[(id - BOMB0) as usize];
                (b.age != 0 && b.blast == 0).then_some((b.x, b.y, BOMB_R, BOMB_R))
            }
            _ => {
                let b = self.bots.get((id - BOT0) as usize)?;
                b.pos().map(|(x, y)| (x, y, SHOTBOT_HALF.0, SHOTBOT_HALF.1))
            }
        }
    }

    pub(super) fn first_hit(&self, probe: Probe) -> Option<u8> {
        (0..ID_END).find(|&id| self.target_box(id).is_some_and(|b| inside(probe, b)))
    }

    /// El orbe es indestructible y se come las balas.
    pub(super) fn blocks(&self, probe: Probe) -> bool {
        self.orbs.iter().filter(|o| o.age != 0).any(|o| {
            let (hw, hh) = o.half();
            inside(probe, (o.x, o.y, hw, hh))
        })
    }

    /// Caja que representa al jefe en `state.enemy`.
    pub(super) fn main_box(&self) -> Box4 {
        match self.stage {
            GIANT if self.giant.heart_out() => self.giant.heart_box(),
            GIANT => (ROOT_X + self.giant.dx + 77.0, -139.0, 163.4, 184.1),
            HELI => self.heli.box_(),
            INVENTOR => self.inv.boxes().map_or((self.inv.x, self.inv.y, 70.0, 90.0), |b| b[1]),
            _ => (ROOT_X + self.giant.dx, 100.0, 90.0, 90.0),
        }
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
            self.life.hit(state, dmg);
            if self.stage == HELI {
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
        self.life.hit(state, if last { self.life.hp } else { took });
        if !broke {
            return;
        }
        match id {
            HEAD => self.head_broke(),
            HATCH => self.hatch_broke(),
            CHEST => self.giant.chest_dead_at = self.frame,
            _ if !self.life.dead => self.fall(),
            _ => self.clear_hazards(),
        }
    }

    fn damage_minion(&mut self, id: u8, dmg: f32) {
        if id < BOT0 {
            let b = &mut self.bombs[(id - BOMB0) as usize];
            b.hp -= dmg;
            if b.hp <= 0.0 {
                b.explode();
            }
        } else {
            let b = &mut self.bots[(id - BOT0) as usize];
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
            let (hw, hh) = o.half();
            if probe.hits_box(o.x, o.y, hw, hh) {
                (o.open, o.open_at) = (true, o.age);
                return Some((o.x, o.y));
            }
        }
        for w in self.inv.waves.iter_mut().filter(|w| w.age != 0) {
            for i in 0..w.count(p) {
                if w.pink(i) && w.gone & (1 << i) == 0 {
                    let (x, y, _) = w.bullet(p, i);
                    if probe.hits_circle(x, y, GEM_R) {
                        w.gone |= 1 << i;
                        return Some((x, y));
                    }
                }
            }
        }
        None
    }

    /// ¿Algo lastima a la caja del avion? Las balas y bombas que tocan desaparecen.
    pub(super) fn touch_player(&mut self, area: Box4) -> bool {
        if self.life.dead {
            return false;
        }
        let probe = Probe::Box(area.0, area.1, area.2, area.3);
        let p = self.props();
        let mut hit = false;
        for s in self.shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
            if probe.hits_circle(s.x, s.y, s.r) {
                s.kind = 0;
                hit = true;
            }
        }
        for b in self.bombs.iter_mut().filter(|b| b.age != 0) {
            let r = if b.blast > 0 { BOMB_BLAST_R } else { BOMB_R };
            if b.blast > 0 && b.blast_age() >= BOMB_BLAST_HURTS {
                continue;
            }
            if probe.hits_circle(b.x, b.y, r) {
                b.explode();
                hit = true;
            }
        }
        hit |= self
            .bots
            .iter()
            .filter_map(Shotbot::pos)
            .any(|(x, y)| inside(probe, (x, y, SHOTBOT_HALF.0, SHOTBOT_HALF.1)));
        for o in self.orbs.iter().filter(|o| o.age != 0) {
            let (hw, hh) = o.half();
            hit |= inside(probe, (o.x, o.y, hw, hh));
            hit |= o.lasers(p).is_some_and(|l| l.iter().any(|&b| inside(probe, b)));
        }
        if self.stage == GIANT {
            let x = ROOT_X + self.giant.dx;
            hit |= BODY.iter().any(|b| inside(probe, (x + b.0, b.1, b.2, b.3)));
            hit |= self.giant.laser_on && triangle_box(&self.giant.laser_triangle(self.frame), area);
        }
        if self.arms.kind != OFF {
            hit |= self.arms.hurt_box().is_some_and(|b| inside(probe, b));
        }
        if self.stage == HELI && self.heli.on() {
            hit |= inside(probe, self.heli.box_());
        }
        if self.stage == INVENTOR {
            hit |= self.inv.boxes().is_some_and(|b| b.iter().any(|&b| inside(probe, b)));
            for w in self.inv.waves.iter().filter(|w| w.age != 0) {
                hit |= (0..w.count(p)).any(|i| {
                    let (x, y, _) = w.bullet(p, i);
                    w.gone & (1 << i) == 0 && probe.hits_circle(x, y, GEM_R)
                });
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

pub fn try_parry(state: &mut GameState, _: f32) -> bool {
    let (x, y, ..) = game_ref(state).rig.plane.hurtbox();
    game(state).take_parry((x, y, crate::plane::PARRY_RADIUS)).is_some()
}

pub fn hits_player(state: &mut GameState, x: f32, cy: f32, hw: f32, hh: f32) -> bool {
    game(state).touch_player((x, cy, hw, hh))
}
