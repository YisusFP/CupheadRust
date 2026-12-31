//! Quien recibe las balas, que se parrea y que lastima.
use super::super::boss::HIT_FLASH_TIME;
use super::engine::{HEART_R, TAIL_R};
use super::fx::FxKind;
use super::pumpkins::BRICK_HALF;
use super::*;

/// Caja (x, y, semiancho, semialto); un circulo lleva el radio en los dos y `round`.
#[derive(Clone, Copy)]
pub(super) struct Area {
    pub x: f32,
    pub y: f32,
    pub hw: f32,
    pub hh: f32,
    pub round: bool,
}

impl Area {
    pub fn circle(x: f32, y: f32, r: f32) -> Self {
        Area { x, y, hw: r, hh: r, round: true }
    }

    pub fn boxed(x: f32, y: f32, hw: f32, hh: f32) -> Self {
        Area { x, y, hw, hh, round: false }
    }

    fn touches_circle(&self, x: f32, y: f32, r: f32) -> bool {
        if self.round {
            let (dx, dy, reach) = (x - self.x, y - self.y, r + self.hw);
            dx * dx + dy * dy <= reach * reach
        } else {
            circle_box(x, y, r, self.x, self.y, self.hw, self.hh)
        }
    }

    fn touches_box(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        if self.round {
            circle_box(self.x, self.y, self.hw, px, py, hw, hh)
        } else {
            box_box(self.x, self.y, self.hw, self.hh, px, py, hw, hh)
        }
    }
}

impl TrainState {
    /// El jefe de la fase (el primer ghoul vivo en la tercera), si esta en escena.
    fn boss_areas(&self) -> [Option<(Target, Area)>; 2] {
        let one = |a: Option<Area>| [a.map(|a| (Target::Boss, a)), None];
        if self.life.dead {
            return [None, None];
        }
        match self.stage {
            SPECTER => one(self.specter.present().then(|| {
                let (x, y, hw, hh) = self.specter.body();
                Area::boxed(x, y, hw, hh)
            })),
            SKELETON => one(self.skeleton.head().map(|(x, y)| Area::circle(x, y, skeleton::HEAD_R))),
            GHOULS => core::array::from_fn(|i| {
                let (x, y, r) = self.ghouls.head(i, &self.props().ghouls)?;
                Some((Target::Ghoul(i as u8), Area::circle(x, y, r)))
            }),
            _ => one((self.engine.on && self.engine.hp > 0.0).then(|| {
                let (x, y) = self.engine.heart();
                Area::circle(x, y, HEART_R)
            })),
        }
    }

    /// El corazon solo recibe balas con la puerta abierta.
    fn boss_open(&self) -> bool {
        self.stage != ENGINE || self.engine.damageable()
    }

    pub(super) fn main_target(&self) -> Option<(f32, f32, f32, f32)> {
        self.boss_areas().into_iter().flatten().next().map(|(_, a)| (a.x, a.y, a.hw, a.hh))
    }

    fn aim_at(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let eye = self.eyes.active().iter().position(|e| {
            let a = Area::circle(e.x, e.y, specter::EYE_R);
            e.alive && a.touches_circle(x, y, r)
        });
        let pumpkin = self.pumpkins.list.active().iter().position(|p| {
            let (px, py, pr) = p.circle();
            p.alive && !p.dying && Area::circle(px, py, pr).touches_circle(x, y, r)
        });
        let ghost = self.cannons.ghosts.active().iter().position(|g| g.hurtable() && g.touches_circle(x, y, r));
        let boss = || {
            let open = self.boss_open();
            let hit = |(t, a): (Target, Area)| (open && a.touches_circle(x, y, r)).then_some(t);
            self.boss_areas().into_iter().flatten().find_map(hit)
        };
        eye.map(|i| Target::Eye(i as u8))
            .or_else(|| pumpkin.map(|i| Target::Pumpkin(i as u8)))
            .or_else(|| ghost.map(|i| Target::Ghost(i as u8)))
            .or_else(boss)
    }

    /// Resta vida a una parte del jefe y la misma a la barra total; devuelve si la parte cayo.
    fn drain(life: &mut BossLife, state: &mut GameState, part: &mut f32, dmg: f32, last: bool) -> bool {
        if *part <= 0.0 {
            return false;
        }
        let dmg = dmg.min(*part);
        *part -= dmg;
        let fell = *part <= 0.0;
        // el ultimo golpe de la ultima parte vacia la barra (K.O.) aunque sobre un redondeo
        let total = if fell && last { life.hp } else { dmg.min(life.hp - 0.5).max(0.0) };
        life.hit(state, total);
        state.enemy.hit_flash = HIT_FLASH_TIME;
        if fell {
            state.sfx_flags |= SFX_BOSS_EXPLO;
        }
        fell
    }

    fn hurt_boss(&mut self, state: &mut GameState, ghoul: Option<usize>, dmg: f32) {
        if self.life.dead || !self.boss_open() {
            return;
        }
        let easy_end = self.props().engine.hp <= 0.0;
        match self.stage {
            SPECTER => {
                self.since_hit = 0.0;
                if Self::drain(&mut self.life, state, &mut self.specter.hp, dmg, false) {
                    self.specter.kill();
                }
            }
            SKELETON => {
                if self.skeleton.head().is_some() {
                    self.since_hit = 0.0;
                    if Self::drain(&mut self.life, state, &mut self.skeleton.hp, dmg, false) {
                        self.skeleton.kill();
                    }
                }
            }
            GHOULS => {
                let Some(i) = ghoul.or_else(|| (0..2).find(|&i| self.ghouls.list[i].hp > 0.0)) else { return };
                self.since_hit = 0.0;
                self.struck = i as u8;
                let last = easy_end && self.ghouls.list[1 - i].hp <= 0.0;
                if Self::drain(&mut self.life, state, &mut self.ghouls.list[i].hp, dmg, last) {
                    self.ghouls.kill(i);
                }
            }
            _ => {
                if self.engine.on {
                    self.since_hit = 0.0;
                    if Self::drain(&mut self.life, state, &mut self.engine.hp, dmg, true) {
                        self.engine.kill();
                    }
                }
            }
        }
    }

    /// Todo lo que lastima y no desaparece al tocar.
    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |a: Area| a.touches_box(px, py, hw, hh);
        let boss = self.boss_areas().into_iter().flatten().any(|(_, a)| hit(a));
        let eye = self.eyes.active().iter().any(|e| e.alive && hit(Area::circle(e.x, e.y, specter::EYE_R)));
        let pumpkin = self.pumpkins.list.active().iter().any(|p| {
            let (x, y, r) = p.circle();
            let brick = p.holding.then(|| p.held());
            p.alive && !p.dying && (hit(Area::circle(x, y, r)) || brick.is_some_and(|(x, y)| hit(brick_area(x, y))))
        });
        let brick = self.pumpkins.bricks.active().iter().any(|b| b.alive && hit(brick_area(b.x, b.y)));
        let hands = self.stage == SKELETON && self.skeleton.slapping() && {
            let (l, r) = self.skeleton.hands_x();
            let (w, h) = skeleton::HAND_HALF;
            [l, r].into_iter().any(|x| hit(Area::boxed(x, skeleton::HAND_Y, w, h)))
        };
        let bolt = self.stage == GHOULS
            && (0..2).any(|i| {
                let b = self.ghouls.bolt(i, &self.props().ghouls);
                b.is_some_and(|(x, y, w, h)| hit(Area::boxed(x, y, w, h)))
            });
        let skull = self.cannons.skulls.active().iter();
        let skull = skull.into_iter().any(|s| s.alive && hit(Area::circle(s.x, s.y, cannons::SKULL_R)));
        boss || eye || pumpkin || brick || hands || bolt || skull
    }

    /// Fantasmas, fuego y bombas: hacen dano y se gastan.
    fn spend_on_player(&mut self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let mut hit = false;
        for g in self.cannons.ghosts.active_mut().iter_mut().filter(|g| g.hurtable()) {
            if ghost_hits_box(g, px, py, hw, hh) {
                g.die();
                hit = true;
            }
        }
        for f in self.engine.fires.active_mut().iter_mut().filter(|f| f.kind != 0) {
            if circle_box(f.x, f.y, f.r, px, py, hw, hh) {
                self.fx.add(FxKind::FireDie, f.x, f.y);
                f.kind = 0;
                hit = true;
            }
        }
        for d in self.engine.drops.active_mut().iter_mut().filter(|d| d.alive) {
            if d.touches_box(px, py, hw, hh) {
                d.alive = false;
                hit = true;
            }
        }
        hit
    }

    /// Objetos rosas: valvulas, cola, bloques y calaveras. Devuelve donde fue el parry.
    fn parry_at(&mut self, px: f32, py: f32) -> Option<(f32, f32)> {
        if let Some(side) = self.cart.valve_at(px, py, PARRY_RADIUS) {
            let at = self.cart.valve(side);
            self.cart.activate(side);
            return Some(at);
        }
        if self.stage == ENGINE && self.engine.tail_on {
            let (x, y) = self.engine.tail();
            if Area::circle(x, y, TAIL_R).touches_circle(px, py, PARRY_RADIUS) {
                self.engine.parry_tail(&self.props().engine);
                return Some((x, y));
            }
        }
        let near = |x: f32, y: f32| brick_area(x, y).touches_circle(px, py, PARRY_RADIUS);
        if let Some(b) = self.pumpkins.bricks.active_mut().iter_mut().find(|b| b.alive && near(b.x, b.y)) {
            b.alive = false;
            self.fx.add(FxKind::BrickDie, b.x, b.y);
            return Some((b.x, b.y));
        }
        for i in 0..self.pumpkins.list.used() {
            let p = self.pumpkins.list[i];
            let (x, y) = p.held();
            if p.alive && p.holding && near(x, y) {
                self.pumpkins.release(i, false);
                self.fx.add(FxKind::BrickDie, x, y);
                return Some((x, y));
            }
        }
        let skulls = self.cannons.skulls.active_mut().iter_mut();
        let touch = |s: &&mut cannons::Skull| {
            s.alive && Area::circle(s.x, s.y, cannons::SKULL_R).touches_circle(px, py, PARRY_RADIUS)
        };
        let parried = skulls.into_iter().find(touch).map(|s| {
            s.alive = false;
            (s.x, s.y)
        });
        if let Some((x, y)) = parried {
            self.fx.add(FxKind::SkullDie, x, y);
        }
        parried
    }
}

fn brick_area(x: f32, y: f32) -> Area {
    Area::boxed(x, y, BRICK_HALF.0, BRICK_HALF.1)
}

/// SAT entre la caja rotada del fantasma (`heading`) y la caja del jugador.
fn ghost_hits_box(g: &cannons::Ghost, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let (cx, cy, tilt) = g.body();
    let (s, c) = (sinf(tilt), cosf(tilt));
    let (ac, as_) = (c.abs(), s.abs());
    let (dx, dy) = (px - cx, py - cy);
    let (gw, gh) = cannons::GHOST_HALF;
    dx.abs() <= hw + gw * ac + gh * as_
        && dy.abs() <= hh + gw * as_ + gh * ac
        && (dx * c + dy * s).abs() <= gw + hw * ac + hh * as_
        && (-dx * s + dy * c).abs() <= gh + hw * as_ + hh * ac
}

/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    let hit = g.aim_at(x, y, r);
    g.target = hit.unwrap_or(Target::Boss);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    let boss = || g.boss_open() && g.main_target().is_some();
    !state.level_won && (g.target != Target::Boss || boss())
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe de la fase.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    match core::mem::replace(&mut g.target, Target::Boss) {
        Target::Boss => g.hurt_boss(state, None, dmg),
        Target::Ghoul(i) => g.hurt_boss(state, Some(i as usize), dmg),
        Target::Eye(i) => {
            let e = &mut g.eyes[i as usize];
            (e.hp, e.flash) = (e.hp - dmg, HIT_FLASH_TIME);
            e.alive &= e.hp > 0.0;
            if !e.alive {
                g.fx.add(FxKind::EyeDie, e.x, e.y);
            }
        }
        Target::Pumpkin(i) => {
            let p = &mut g.pumpkins.list[i as usize];
            (p.hp, p.flash) = (p.hp - dmg, HIT_FLASH_TIME);
            if p.alive && !p.dying && p.hp <= 0.0 {
                g.pumpkins.kill(i as usize);
            }
        }
        Target::Ghost(i) => {
            let f = &mut g.cannons.ghosts[i as usize];
            (f.hp, f.flash) = (f.hp - dmg, HIT_FLASH_TIME);
            if f.hurtable() && f.hp <= 0.0 {
                f.die();
            }
        }
    }
    g.sync_enemy(state);
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let px = state.x;
    let Some((x, y)) = game(state).parry_at(px, player_cy) else { return false };
    do_parry(state, x, y);
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game(state);
    let spent = g.spend_on_player(px, py, hw, hh);
    spent || g.touches_player(px, py, hw, hh)
}
