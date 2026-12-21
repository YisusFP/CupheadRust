//! Lo que activa un parry: proyectiles y esbirros rosas, e interruptores con su accion declarativa. Aqui tambien los
//! avisos (`CueSpec`) de la linea de tiempo.
use super::super::common::circle_box;
use super::spec::{PlatDir, SwitchAction, SwitchAnchor, SwitchSpec};
use super::state::CustomState;
use super::timeline::in_phase;
use crate::math::sqrtf;
use crate::types::*;

/// Objeto que se puede parrear.
#[derive(Clone, Copy)]
enum Pink {
    Shot(usize),
    Minion(usize),
    Switch(usize),
}

fn dist(ax: f32, ay: f32, bx: f32, by: f32) -> f32 {
    sqrtf((bx - ax) * (bx - ax) + (by - ay) * (by - ay))
}

impl CustomState {
    /// Donde esta el interruptor `s`, si existe ahora.
    fn switch_pos(&self, s: &SwitchSpec) -> Option<(f32, f32)> {
        if !in_phase(s.phase_mask, self.life.phase) {
            return None;
        }
        let (ax, ay) = match s.anchor {
            SwitchAnchor::Arena => (0.0, 0.0),
            SwitchAnchor::Boss => self.boss_pos(),
            SwitchAnchor::Plat(i) if self.plat_on(i as usize) => {
                let p = &self.plats[i as usize];
                (p.x, p.top_y())
            }
            SwitchAnchor::Plat(_) => return None,
        };
        Some((ax + s.x, ay + s.y))
    }

    /// Interruptores que existen ahora: indice, posicion y si estan listos (para la vista).
    pub fn switch_poses(&self) -> impl Iterator<Item = (usize, f32, f32, bool)> + '_ {
        let all = self.spec().active_switches().iter().enumerate();
        all.filter_map(|(i, s)| self.switch_pos(s).map(|(x, y)| (i, x, y, self.cooldown[i] <= 0.0)))
    }

    /// El objeto rosa mas cercano al alcance del parry en (`px`, `py`), y donde esta.
    fn nearest_pink(&self, px: f32, py: f32) -> Option<(Pink, f32, f32)> {
        let near = |x: f32, y: f32, r: f32| dist(px, py, x, y) <= PARRY_RADIUS + r;
        let shots = self.projs.active().iter().enumerate();
        let shots = shots.filter(|(_, p)| p.kind == 2 && near(p.x, p.y, p.r)).map(|(i, p)| (Pink::Shot(i), p.x, p.y));
        let minions = self
            .live_minions()
            .filter(|(_, m, s)| s.parryable && circle_box(px, py, PARRY_RADIUS, m.x, m.y, s.half_w, s.half_h));
        let minions = minions.map(|(i, m, _)| (Pink::Minion(i), m.x, m.y));
        let switches = self.switch_poses();
        let switches = switches.filter(|&(i, x, y, ready)| ready && near(x, y, self.spec().switches[i].radius));
        let switches = switches.map(|(i, x, y, _)| (Pink::Switch(i), x, y));
        let mut best = None;
        let mut best_d = f32::INFINITY;
        for pink in shots.chain(minions).chain(switches) {
            let d = dist(px, py, pink.1, pink.2);
            if d < best_d {
                (best, best_d) = (Some(pink), d);
            }
        }
        best
    }

    /// Parry del objeto rosa mas cercano: consume el proyectil, destruye al esbirro o activa el interruptor. Devuelve
    /// donde fue.
    pub(super) fn parry_nearest(&mut self, state: &mut GameState, px: f32, py: f32) -> Option<(f32, f32)> {
        let (what, x, y) = self.nearest_pink(px, py)?;
        match what {
            Pink::Shot(i) => {
                self.projs[i].kind = 0;
                self.projs.trim();
            }
            Pink::Minion(i) => self.explode_minion(state, i),
            Pink::Switch(i) => {
                let s = &self.spec().switches[i];
                self.cooldown[i] = s.cooldown;
                self.run_action(s.action);
            }
        }
        Some((x, y))
    }

    fn run_action(&mut self, action: SwitchAction) {
        match action {
            SwitchAction::MovePlatform { plat_idx, dir } => self.send_platform(plat_idx as usize, dir),
            SwitchAction::OpenHurtbox { box_idx, secs } => {
                if let Some(left) = self.open.get_mut(box_idx as usize) {
                    *left = left.max(secs);
                }
            }
        }
    }

    /// Manda la plataforma `i` a un extremo desde donde este. A medio camino tarda solo lo que le falta.
    fn send_platform(&mut self, i: usize, dir: PlatDir) {
        let Some(s) = self.spec().active_plats().get(i) else { return };
        let (x, y) = if dir == PlatDir::End { (s.x1, s.y1) } else { (s.x0, s.y0) };
        let (left, whole) = (dist(self.plats[i].x, self.plats[i].y, x, y), dist(s.x0, s.y0, s.x1, s.y1));
        if left > 0.0 && whole > 0.0 {
            self.plats[i].move_to(x, y, s.secs * left / whole, s.ease);
            self.to_end[i] = dir == PlatDir::End;
        }
    }

    /// Baja la espera de los interruptores y el tiempo de las cajas abiertas.
    pub(super) fn step_switches(&mut self, dt: f32) {
        for t in self.cooldown.iter_mut().chain(self.open.iter_mut()) {
            *t = (*t - dt).max(0.0);
        }
    }

    /// Bit `i` encendido = la caja `gated` `i` esta abierta.
    pub(super) fn open_mask(&self) -> u32 {
        self.open.iter().enumerate().filter(|(_, t)| **t > 0.0).fold(0, |m, (i, _)| m | 1 << i)
    }

    /// Sacudidas y sonidos que ya tocan en la linea de tiempo de la fase.
    pub(super) fn fire_cues(&mut self, state: &mut GameState) {
        for (i, c) in self.spec().active_cues().iter().enumerate() {
            if self.next_cue.take(i, self.phase_t, c.repeat_every) {
                state.sfx_flags |= c.sfx;
                if c.shake > 0.0 && c.shake_secs > 0.0 {
                    crate::vfx::trigger_shake(state, c.shake, c.shake_secs);
                }
            }
        }
    }
}
