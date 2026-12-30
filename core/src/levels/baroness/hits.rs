//! Quien recibe las balas, que se puede parrear y que lastima al jugador.
use super::boxes::{BoxList, castle_wall_box, chase_hurt_box, head_box};
use super::candy_corn::mini_box;
use super::fx::{self, FxKind};
use super::jawbreaker::MINI_RADIUS;
use super::shots::{self, BUNCH_PINK, LIT_FRAMES};
use super::*;

/// A quien toco la ultima bala (`circle_hits`), para el `apply_damage` que sigue.
#[repr(C, u8)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Target {
    /// El jefe en turno (tambien lo que recibe un super).
    Main,
    Head,
    Corn(u8),
    Bean(u8),
    Shot(u8),
}

#[derive(Clone, Copy)]
enum Pink {
    Bean(usize),
    Shot(usize),
    Mint,
}

impl BaronessState {
    pub(super) fn boss_boxes(&self) -> BoxList {
        let mut out = BoxList::new();
        self.boss.boxes(self.props(), &mut out);
        out
    }

    /// La caja golpeable del jefe en turno.
    pub(super) fn main_box(&self) -> Option<PlacedBox> {
        match self.stage {
            Stage::Castle => self.boss_boxes().as_slice().iter().find(|b| b.role.is_hurt()).copied(),
            Stage::LastStand => self.baroness.hittable().then(head_box),
            // Steam: el castillo recibe dano desde que empieza a transformarse (212544 f3541)
            Stage::ChaseIntro | Stage::Chase => Some(chase_hurt_box()),
        }
    }

    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let at = |b: &PlacedBox| b.touches_circle(x, y, r);
        let shot =
            self.shots.active().iter().position(|p| shots::destructible(p) && shots::shape(p).is_some_and(|b| at(&b)));
        let corn = || self.corn.active().iter().position(|m| m.alive && at(&mini_box(m)));
        let bean = || self.beans.active().iter().position(|b| b.alive && at(&b.shape()));
        // en Simple la cabeza asomada es el jefe final; antes, pegarle solo corta su ataque
        let head = || self.stage == Stage::Castle && self.baroness.hittable() && at(&head_box());
        let main = || match self.stage {
            Stage::Castle => self.boss_boxes().as_slice().iter().any(|b| b.role.is_hurt() && at(b)),
            _ => self.main_box().is_some_and(|b| at(&b)),
        };
        shot.map(|i| Target::Shot(i as u8))
            .or_else(|| corn().map(|i| Target::Corn(i as u8)))
            .or_else(|| bean().map(|i| Target::Bean(i as u8)))
            .or_else(|| main().then_some(Target::Main))
            .or_else(|| head().then_some(Target::Head))
    }

    fn hurt_main(&mut self, state: &mut GameState, dmg: f32) {
        match self.stage {
            Stage::Castle => self.hurt_mini(state, dmg),
            Stage::LastStand | Stage::ChaseIntro | Stage::Chase => {
                if self.stage == Stage::LastStand && !self.baroness.hittable() {
                    return;
                }
                let flash = flash_again(state.enemy.hit_flash);
                let out = self.life.hit(state, dmg);
                state.enemy.hit_flash = flash;
                if out == DamageOutcome::Knockout {
                    state.sfx_flags |= SFX_BOSS_EXPLO;
                    // `OnDeathEvent` solo quita las cabezas; lo demas sigue su camino sin hacer dano
                    self.heads.clear();
                    self.stopped = Default::default();
                    self.beans_spawner.on = false;
                    self.bursts.start();
                }
            }
        }
    }

    fn nearest_pink(&self, x: f32, y: f32) -> Option<(Pink, f32, f32)> {
        let near = |b: &PlacedBox| b.touches_circle(x, y, PARRY_RADIUS);
        let beans = self.beans.active().iter().enumerate().filter(|(_, b)| b.alive && b.pink);
        let beans = beans.map(|(i, b)| (Pink::Bean(i), b.shape()));
        let shots = self.shots.active().iter().enumerate().filter(|(_, p)| p.kind == 2 && p.tag == BUNCH_PINK);
        let shots = shots.filter_map(|(i, p)| Some((Pink::Shot(i), shots::shape(p)?)));
        let mint = self.chase.mint().filter(|_| self.chase.mint_cooldown <= 0.0);
        beans
            .chain(shots)
            .chain(mint.map(|b| (Pink::Mint, b)))
            .filter(|(_, b)| near(b))
            .map(|(what, b)| (what, b.x, b.y))
            .min_by(|a, b| {
                let d = |p: &(Pink, f32, f32)| (p.1 - x) * (p.1 - x) + (p.2 - y) * (p.2 - y);
                d(a).total_cmp(&d(b))
            })
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |b: PlacedBox| b.touches_box(px, py, hw, hh);
        self.boss_boxes().as_slice().iter().any(|b| b.role.is_hazard() && hit(*b))
            || self.jaw_minis().any(|(x, y)| hit(boxes::ball(x, y, MINI_RADIUS, HitRole::Hazard)))
            || self.corn.active().iter().any(|m| m.alive && hit(mini_box(m)))
            || self.beans.active().iter().any(|b| b.alive && hit(b.shape()))
            || self.shots.active().iter().filter_map(shots::shape).any(hit)
            || self.heads.active().iter().any(|h| h.alive && hit(h.shape()))
            || self.chase.mint().is_some_and(hit)
            || (self.stage == Stage::Chase && hit(castle_wall_box()))
    }

    /// Las bolas chicas que lastiman: las que siguen al rompemuelas y las que quedaron paradas.
    pub(super) fn jaw_minis(&self) -> impl Iterator<Item = (f32, f32)> + '_ {
        let live = match &self.boss {
            Mini::Jaw(j) => Some(j.minis()),
            _ => None,
        };
        let stopped = self.stopped.iter().filter(|s| s.left > 0.0).map(|s| (s.x, s.y));
        live.into_iter().flatten().chain(stopped)
    }
}

/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    let hit = g.aim(x, y, r);
    g.target = hit.unwrap_or(Target::Main);
    hit.is_some() && !g.life.dead
}

pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    !state.level_won && (g.target != Target::Main || g.main_box().is_some())
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe en turno.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    match core::mem::replace(&mut g.target, Target::Main) {
        Target::Main => {
            g.hurt_main(state, dmg);
            if !g.life.dead {
                hit_pause::hit(state, &mut g.held, dmg);
            }
        }
        // solo su destello: se va cuando le toca, con golpes o sin ellos (`attackCount` 1)
        Target::Head => g.baroness.flash = flash_again(g.baroness.flash),
        Target::Corn(i) => {
            let m = &mut g.corn[i as usize];
            m.flash = flash_again(m.flash);
            m.hp -= dmg;
            m.alive = m.hp >= 0.0; // `health < 0`
            let (alive, x, y) = (m.alive, m.x, m.y);
            if !alive {
                fx::spawn(&mut g.fx, FxKind::Corn, 0, x, y);
            }
        }
        Target::Bean(i) => {
            let b = &mut g.beans[i as usize];
            b.flash = flash_again(b.flash);
            b.damage(dmg);
            let b = *b;
            if !b.alive {
                let speed = g.props().beans.speed;
                fx::bean(&mut g.fx, &b, speed);
            }
        }
        Target::Shot(i) => {
            let p = &mut g.shots[i as usize];
            p.ttl -= dmg; // `projectileHP`
            p.bounces = LIT_FRAMES;
            if p.ttl < 0.0 {
                p.kind = 0;
                let (x, y) = (p.x, p.y);
                fx::spawn(&mut g.fx, FxKind::Poof, 0, x, y);
            }
        }
    }
    sync_enemy(state, &g);
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let mut g = *game(state);
    let Some((what, x, y)) = g.nearest_pink(state.x, player_cy) else { return false };
    match what {
        // `OnParryDie` la destruye sin su animacion; las bolas del racimo sueltan su explosion en `Die`
        Pink::Bean(i) => g.beans[i].alive = false,
        Pink::Shot(i) => {
            g.shots[i].kind = 0;
            let (x, y) = (g.shots[i].x, g.shots[i].y);
            fx::spawn(&mut g.fx, FxKind::Poof, 0, x, y);
        }
        Pink::Mint => g.parry_mint(),
    }
    *game(state) = g;
    if matches!(what, Pink::Mint) {
        do_quarter_parry(state, x, y);
    } else {
        do_parry(state, x, y);
    }
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    !g.life.dead && g.touches_player(px, py, hw, hh)
}
