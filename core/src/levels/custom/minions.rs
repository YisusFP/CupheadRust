//! Esbirros de un nivel de datos: aparicion, vuelo, y a quien le toca el dano de cada bala del jugador.
//!
//! `LevelHooks` separa el golpe en dos llamadas: `circle_hits` dice si la bala toca algo y `apply_damage` resta vida sin
//! decir a quien. Como en flor y ranas, la primera anota el objetivo (`target`) y la segunda lo usa. Un esbirro tapa al
//! jefe: si la bala toca a los dos, el golpe es suyo.
use super::super::boss::DamageOutcome;
use super::super::minion::{Minion, MinionSpec};
use super::state::CustomState;
use super::timeline::in_phase;
use super::waves::NO_ROUTE;
use crate::types::*;

/// `CustomState::target`: la ultima bala no toco a ningun esbirro.
pub(super) const TARGET_BOSS: i8 = -1;

impl CustomState {
    /// El esbirro `i` y su ficha, si sigue vivo.
    pub(super) fn minion(&self, i: usize) -> Option<(Minion, &'static MinionSpec)> {
        let m = *self.minions.active().get(i).filter(|m| m.alive)?;
        Some((m, self.spec().active_minions().get(m.tag as usize)?))
    }

    /// Esbirros vivos con su indice y su ficha.
    pub fn live_minions(&self) -> impl Iterator<Item = (usize, Minion, &'static MinionSpec)> + '_ {
        (0..self.minions.used()).filter_map(|i| self.minion(i).map(|(m, s)| (i, m, s)))
    }

    /// Cuantos de esa ficha siguen vivos.
    pub(super) fn count_minions(&self, tag: u8) -> usize {
        self.minions.active().iter().filter(|m| m.alive && m.tag == tag).count()
    }

    pub(super) fn step_minions(&mut self, dt: f32, target: (f32, f32)) {
        let a = &self.spec().arena;
        let floor = if a.hazard_floor { f32::NEG_INFINITY } else { a.ground_y }; // en un foso no hay donde pararse
        for i in 0..self.minions.used() {
            let Some((mut m, s)) = self.minion(i) else { continue };
            let from = (m.x, m.y);
            if !self.follow_route(i, &mut m, dt) {
                m.step(s, target, floor, dt);
            }
            (self.flyers[i].vx, self.flyers[i].vy) = ((m.x - from.0) / dt, (m.y - from.1) / dt);
            m.alive &= !m.expired(s) && !a.is_far_out(m.x, m.y);
            self.minions[i] = m;
        }
        self.minions.trim();
    }

    /// Hace aparecer a los que ya tocan en la linea de tiempo de la fase.
    pub(super) fn spawn_minions(&mut self) {
        for (i, s) in self.spec().active_minions().iter().enumerate() {
            if !self.next_minion.take(i, self.phase_t, s.repeat_every) {
                continue;
            }
            if s.max_alive == 0 || self.count_minions(i as u8) < s.max_alive as usize {
                self.launch(Minion::spawn(s, i as u8, self.boss_pos()), NO_ROUTE);
            }
        }
    }

    /// Una bala del jugador (circulo) toca un esbirro o al jefe; anota a cual.
    pub(super) fn aim_bullet(&mut self, x: f32, y: f32, r: f32) -> bool {
        let hit = self.live_minions().find(|(_, m, s)| m.touches_circle(s, x, y, r)).map(|(i, ..)| i);
        self.target = hit.map_or(TARGET_BOSS, |i| i as i8);
        hit.is_some() || self.bullet_touches(x, y, r)
    }

    /// Reparte el dano de la ultima bala: al esbirro que toco o al jefe. El objetivo se gasta con el golpe: un
    /// `apply_damage` directo, sin `circle_hits` antes, siempre es para el jefe.
    pub(super) fn take_hit(&mut self, state: &mut GameState, dmg: f32) {
        let target = core::mem::replace(&mut self.target, TARGET_BOSS);
        if target == TARGET_BOSS {
            self.damage(state, dmg);
            return;
        }
        if state.level_won || state.hp <= 0 {
            return;
        }
        // `damage_boss` ya encendio el destello del jefe, pero el golpe no fue suyo
        state.enemy.hit_flash = self.boss_flash;
        let i = target as usize;
        let Some((mut m, s)) = self.minion(i) else { return };
        let took = m.damage(dmg);
        self.minions[i] = m;
        if m.hp <= 0.0 {
            self.explode_minion(state, i);
        }
        if s.shares_boss_hp && took > 0.0 {
            self.damage(state, took);
        }
    }

    /// Lo destruye con su explosion y su sonido.
    pub(super) fn explode_minion(&mut self, state: &mut GameState, i: usize) {
        let Some((m, s)) = self.minion(i) else { return };
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, m.x, m.y, 0.0, 0.0, 0.0, 0.0, 1);
        state.sfx_flags |= s.death_sfx;
        self.minions[i].alive = false;
        self.minions.trim();
    }

    /// Cambio de fase o K.O.: explotan los que no existen en lo que sigue.
    pub(super) fn retire_minions(&mut self, state: &mut GameState, out: DamageOutcome) {
        for i in 0..self.minions.used() {
            let stays = match out {
                DamageOutcome::PhaseChanged(ph) => self.minion(i).is_some_and(|(_, s)| in_phase(s.phase_mask, ph)),
                _ => false,
            };
            if !stays {
                self.explode_minion(state, i);
            }
        }
    }

    /// Un esbirro que lastima toca al jugador (centro y semiejes).
    pub(super) fn minion_touches(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        self.live_minions().any(|(_, m, s)| s.contact && m.touches_box(s, px, py, hw, hh))
    }
}
