//! Balas del jugador contra el jefe y los pajaritos, y peligros contra la caja del avion.
use super::shots::{FEATHER_HALF, Kind, LASER_HALF, center, heading};
use super::*;
use crate::plane::PARRY_RADIUS;

/// Forma de un proyectil del avion o de un blanco.
#[derive(Clone, Copy, Debug)]
pub enum Probe {
    Circle(f32, f32, f32),
    Box(f32, f32, f32, f32),
    /// centro, semiejes y angulo (radianes).
    Obb(f32, f32, f32, f32, f32),
}

impl Probe {
    /// ¿Toca el circulo?
    pub fn hits_circle(self, x: f32, y: f32, r: f32) -> bool {
        match self {
            Probe::Circle(a, b, q) => (x - a) * (x - a) + (y - b) * (y - b) <= (r + q) * (r + q),
            Probe::Box(a, b, w, h) => circle_box(x, y, r, a, b, w, h),
            Probe::Obb(a, b, w, h, ang) => {
                let (s, c) = (crate::math::sinf(ang), crate::math::cosf(ang));
                let (dx, dy) = (x - a, y - b);
                circle_box(dx * c + dy * s, -dx * s + dy * c, r, 0.0, 0.0, w, h)
            }
        }
    }

    /// ¿Toca la caja (centro + semiejes)?
    pub fn hits_box(self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        match self {
            Probe::Circle(a, b, r) => circle_box(a, b, r, x, y, hw, hh),
            Probe::Box(a, b, w, h) => box_box(a, b, w, h, x, y, hw, hh),
            Probe::Obb(a, b, w, h, ang) => obb_box(a, b, w, h, ang, x, y, hw, hh),
        }
    }
}

/// Ids de blanco: 0 el jefe (cuco, hijo o corazon) y 1 + i los pajaritos.
pub const ID_END: u8 = 1 + N_FLOCK as u8;

impl WallyState {
    pub(super) fn target_touches(&self, id: u8, p: Probe) -> bool {
        if id == 0 {
            return self.boss_boxes().into_iter().flatten().any(|b| match b.shape {
                Shape::Box { hw, hh } => p.hits_box(b.x, b.y, hw, hh),
                Shape::Circle { r } => p.hits_circle(b.x, b.y, r),
            });
        }
        let b = self.birds.all()[id as usize - 1];
        let (x, y) = flock::center(&b);
        b.alive && p.hits_circle(x, y, flock::R)
    }

    /// Centro del blanco `id`, si recibe balas.
    pub(super) fn target_center(&self, id: u8) -> Option<(f32, f32)> {
        if id == 0 {
            return self.boss_boxes().into_iter().flatten().next().map(|b| (b.x, b.y));
        }
        let b = self.birds.all()[id as usize - 1];
        b.alive.then_some(flock::center(&b))
    }

    pub(super) fn first_hit(&self, p: Probe) -> Option<u8> {
        // los pajaritos van delante del jefe
        (1..ID_END).chain(core::iter::once(0)).find(|&id| self.target_touches(id, p))
    }

    /// El collider de un proyectil enemigo contra la caja del avion.
    fn shot_touches(s: &Proj, bx: f32, by: f32, hw: f32, hh: f32) -> bool {
        let (x, y) = center(s);
        match Kind::from_tag(s.tag) {
            Kind::Laser => obb_box(x, y, LASER_HALF.0, LASER_HALF.1, heading(s), bx, by, hw, hh),
            Kind::Feather => obb_box(x, y, FEATHER_HALF.0, FEATHER_HALF.1, heading(s), bx, by, hw, hh),
            _ => circle_box(x, y, s.r, bx, by, hw, hh),
        }
    }

    /// Algo lastima al avion. Los proyectiles que lo tocan mueren, este o no invulnerable.
    pub(super) fn touch_player(&mut self) -> bool {
        let (x, y, hw, hh) = self.plane.hurtbox();
        let mut hit = false;
        for s in self.shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
            if Self::shot_touches(s, x, y, hw, hh) {
                hit = true;
                s.kind = 0;
            }
        }
        self.shots.trim();
        if self.life.dead {
            return hit;
        }
        hit |= self.birds.active().iter().any(|b| {
            let (bx, by) = flock::center(b);
            b.alive && circle_box(bx, by, flock::R, x, y, hw, hh)
        });
        hit |= self.son_eggs().iter().flatten().any(|&(ex, ey)| circle_box(ex, ey, son::EGG_R, x, y, hw, hh));
        hit |= self.son.fighting() && self.son_pose().box_hits_hazard(x, y, hw, hh);
        hit |= self.body_touches(x, y, hw, hh);
        hit
    }

    /// Consume un objeto rosa al alcance del parry; devuelve donde estaba.
    fn take_parry(&mut self) -> Option<(f32, f32)> {
        let (x, y, ..) = self.plane.hurtbox();
        let near = |cx: f32, cy: f32, r: f32| {
            (cx - x) * (cx - x) + (cy - y) * (cy - y) <= (r + PARRY_RADIUS) * (r + PARRY_RADIUS)
        };
        for s in self.shots.active_mut().iter_mut().filter(|s| s.kind == 2) {
            let (sx, sy) = center(s);
            if near(sx, sy, s.r) {
                s.kind = 0;
                return Some((sx, sy));
            }
        }
        for b in self.birds.active_mut().iter_mut().filter(|b| b.alive && b.tag == flock::PINK) {
            let (bx, by) = flock::center(b);
            if near(bx, by, flock::R) {
                b.alive = false;
                return Some((b.x, b.y));
            }
        }
        None
    }
}

/// `LevelHooks::try_parry`: con la ventana de parry del avion abierta, parrea lo rosa al alcance.
pub fn try_parry(state: &mut GameState, _cy: f32) -> bool {
    if !game_ref(state).plane.parrying() {
        return false;
    }
    let Some((x, y)) = game(state).take_parry() else { return false };
    let pl = &mut game(state).plane;
    pl.attack_parry_used = true;
    pl.parry_hit();
    state.parries_count = state.parries_count.saturating_add(1);
    state.hitstop_timer = HITSTOP_TIME;
    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
    crate::vfx::spawn_vfx(state, VFX_PARRY, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
    true
}

pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let Some(id) = g.first_hit(Probe::Circle(cx, cy, r)) else { return false };
    g.target = id;
    true
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

/// El ultimo blanco tocado recibe dano (no mientras cae la casa o sin cajas activas).
pub fn target_damageable(state: &GameState) -> bool {
    let g = game_ref(state);
    g.target_center(g.target).is_some()
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || state.hp <= 0 || dmg <= 0.0 {
        return;
    }
    let g = game(state);
    if g.target > 0 {
        let i = g.target as usize - 1;
        let Some(b) = g.birds.active_mut().get_mut(i).filter(|b| b.alive) else { return };
        b.damage(dmg);
        if b.hp <= 0.0 {
            b.alive = false;
            let (x, y) = (b.x, b.y);
            boom(state, x, y);
        }
        return;
    }
    if g.target_center(0).is_none() {
        return;
    }
    let mut g = *g;
    if g.life.hit(state, dmg) == DamageOutcome::Knockout && g.son.fighting() {
        g.kill_son(state);
    }
    state.enemy.phase = g.stage;
    state.enemy.alive = !g.life.dead;
    *game(state) = g;
}

/// `LevelHooks::hits_player`: el avion usa su propia caja.
pub fn hits_player(state: &mut GameState, _x: f32, _cy: f32, _hw: f32, _hh: f32) -> bool {
    game(state).touch_player()
}
