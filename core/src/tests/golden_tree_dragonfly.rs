//! Golden Master de la libelula ("Dragonfly"): filas A/B de `*_boss.csv` (posicion, estado del Animator, collider);
//! el dano de las balas sale de sus filas H (DF_DAMAGE, con el multiplicador del amuleto de esa vida).
use super::*;
use crate::levels::tree::MOSQS;
use crate::levels::tree::enemies::{df_anim::*, dragonfly};

/// Clip de cada estado del Animator de la libelula.
fn clip(s: u8) -> &'static str {
    match s {
        S_IDLE => "anim_platforming_dragonfly_idle",
        S_WARNING_START => "anim_platforming_dragonfly_attack_warning_start",
        S_WARNING_LOOP => "anim_platforming_dragonfly_attack_warning_loop",
        S_WARNING_END => "anim_platforming_dragonfly_attack_warning_end",
        S_ATTACK_START => "anim_platforming_dragonfly_attack_start",
        S_ATTACK_LOOP => "anim_platforming_dragonfly_attack_loop",
        S_ATTACK_END => "anim_platforming_dragonfly_attack_end",
        S_ATTACK_TO_IDLE => "anim_platforming_dragonfly_attack_to_idle",
        _ => "anim_platforming_dragonfly_death",
    }
}

impl Audit {
    /// Antes del tick: dano de las filas H del cuadro siguiente y el primer disparo (azar de _initialShotDelay).
    pub(super) fn df_tick(&self, frame: u32) {
        let ws = |f: u32| self.a(f, "Dragonfly").is_some_and(|a| a.2 == clip(S_WARNING_START));
        let first = ws(frame + 1) && !ws(frame) && !(frame.saturating_sub(250)..frame).any(ws);
        crate::levels::tree::enemies::DF_FIRST_SHOT.with(|c| c.set(Some(first)));
        // fin de la espera de fall_cr: su primer paso (velocidad 0) en este tick y la y ya baja en la fila siguiente
        let dead = |f: u32| self.a(f, "Dragonfly").is_some_and(|a| a.2 == clip(S_DEATH));
        let y = |f: u32| self.a(f, "Dragonfly").map(|a| a.1);
        let fall = dead(frame + 1) && y(frame + 1) == y(frame) && y(frame + 2).is_some_and(|b| Some(b) != y(frame + 1));
        crate::levels::tree::enemies::DF_FALL.with(|c| c.set(Some(fall)));
        // proximo KillPlatform de un mosquito de la libelula (sus 5 primeros de MOSQS) y el tick en que lo eligio
        let target = self
            .mq
            .events
            .range(frame..frame + 150)
            .find_map(|(&t, evs)| {
                evs.iter()
                    .find(|&&(k, ev)| k < 5 && ev == crate::levels::tree::enemies::mosquito::EV_KILL)
                    .map(|&(k, _)| (k, t))
            })
            .and_then(|(k, kill)| self.df_pick_tick(k as usize, kill).map(|p| (k, p)));
        crate::levels::tree::enemies::DF_TARGET.with(|c| c.set(target));
        if first {
            crate::levels::tree::enemies::DF_DELAY_IDX.with(|c| c.set(self.df_delay_index(frame + 1)));
        }
        if let Some(r) = self.rows.get(&(frame + 1, "Dragonfly".to_string()))
            && r.hit
        {
            let d: f32 = self.df_hits.get(&(frame + 1)).copied().unwrap_or(0.0);
            crate::levels::tree::enemies::DF_DAMAGE.with(|c| c.set(d * self.logs.mult));
        }
    }

    /// delayIndex inicial: shoot_cr deja quieta la y (sin sine_cr) desde Shoot hasta isShooting = false; el ciclo que
    /// dura 0.2 s mas es el de dragonFlyAtkDelayString[3] (0.6).
    fn df_delay_index(&self, first: u32) -> Option<u8> {
        let y = |f: u32| self.a(f, "Dragonfly").map(|a| a.1);
        let ws = |f: u32| self.a(f, "Dragonfly").is_some_and(|a| a.2 == clip(S_WARNING_START));
        let mut holds = Vec::new();
        let mut f = first;
        while ws(f) && holds.len() < 8 {
            let (y0, start) = (y(f)?, f);
            let mut g = f + 1;
            while y(g)? == y0 && g < start + 400 {
                g += 1;
            }
            holds.push(g - start);
            // siguiente Warning_Start
            f = g;
            while y(f).is_some() && !ws(f) && f < g + 400 {
                f += 1;
            }
        }
        // ~152 cuadros con 0.4 s, ~164 con 0.6 s; otras duraciones (muerte a mitad) no cuentan
        (0u8..4).find(|&d0| {
            holds.iter().enumerate().all(|(i, &h)| {
                let long = (d0 as usize + i) % 4 == 3;
                match h {
                    145..=157 => !long,
                    158..=170 => long,
                    _ => true,
                }
            })
        })
    }

    /// Tick P en que shoot_cr eligio al mosquito `k` para que la bala lo apague en el tick `kill`: direccion con las
    /// posiciones de Steam de P, la bala sale en P + 1 desde projectileRoot (angulo + 5, 750 px/s) y toca el
    /// collider del mosquito (60 x 60 con escala 0.94) en la fase de colisiones del tick P + 1 + m.
    fn df_pick_tick(&self, k: usize, kill: u32) -> Option<u32> {
        let (dfly, mkey) = ("Dragonfly", mosq::key(k));
        let my = |f: u32| self.a(f, &mkey).map(|a| a.1 - MOSQS[k].plat.1).filter(|y| y.is_finite());
        let h = 30.0 * 0.94;
        (kill.saturating_sub(150)..kill.saturating_sub(1)).rev().find(|&p| {
            let (Some(d), Some(m0), Some(f)) = (self.a(p + 1, dfly), my(p + 1), self.a(p + 2, dfly)) else {
                return false;
            };
            let a = (m0 - d.1).atan2(MOSQS[k].x - d.0) + 5f32.to_radians();
            let (vx, vy) = (a.cos() * dragonfly::SHOT_SPEED / 60.0, a.sin() * dragonfly::SHOT_SPEED / 60.0);
            let (x0, y0) = (f.0 + dragonfly::ROOT.0, f.1 + dragonfly::ROOT.1);
            let last = kill - p - 1;
            (1..=last).all(|m| {
                let (x, y) = (x0 + vx * m as f32, y0 + vy * m as f32);
                let Some(yy) = my(p + 1 + m) else { return m == last };
                let (nx, ny) = (x.clamp(MOSQS[k].x - h, MOSQS[k].x + h), y.clamp(yy - h, yy + h));
                let hit = (x - nx).powi(2) + (y - ny).powi(2) <= crate::levels::tree::enemies::df_shot::SHOT_R.powi(2);
                hit == (m == last)
            })
        })
    }

    pub(super) fn record_df(&mut self, frame: u32, state: &GameState) {
        let d = crate::levels::tree::enemies_ref(state).dragonfly;
        if d.flags & dragonfly::F_GONE != 0 {
            return;
        }
        self.compare("Dragonfly", frame, (d.x, d.y), clip(d.anim.state), dragonfly::bounds(&d));
    }
}
