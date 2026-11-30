//! Tiempos y trayectoria de la jefa al ritmo de Steam (lo demas en steer.rs):
//! - move_cr: `angle = Rand.Bool() ? 2 PI : 0` decide el sentido del bucle. Se prueban los dos y se queda el
//!   que sigue al `b_box` grabado en el CSV (el inicial sale del preroll: se prueba con otras semillas).
//! - initalAttackDelayRange (fin de la intro) y attackDelayRange / spawnerDelay de las constelaciones: se
//!   corrige la espera para que el ataque empiece cuando en Steam (estimado con el numero del sprite del clip).
use super::*;
use crate::levels::blimp::anim_lady_gen as la;
use crate::levels::blimp::{S_GEMINI, S_INTRO, S_SAGITTARIUS, S_TAURUS};

const LOOK: usize = 40; // cuadros para comparar el sentido del bucle con b_box
const MAX_AHEAD: usize = 900;

fn copy(s: &GameState) -> GameState {
    unsafe { core::ptr::read(s) }
}

fn lady_states(code: u8) -> &'static [u8] {
    match code {
        0 => &[la::S_SHOOT_START],
        1 => &[la::S_TORNADO_START],
        2 => &[la::S_DASH_START],
        3 => &[la::S_TAURUS_ATTACK],
        4 => &[la::S_SAGITTARIUS_ATTACK, la::S_SAGITTARIUS_ATTACK_START],
        _ => &[la::S_GEMINI_ATTACK],
    }
}

impl Replay {
    /// Corre `st` con las entradas grabadas desde la fila `from` (sin los ajustes del arnes) hasta `until`.
    fn ahead(&self, st: &GameState, from: usize, until: &dyn Fn(&GameState, usize) -> bool) -> Option<usize> {
        let mut s = copy(st);
        for k in 0..MAX_AHEAD {
            let row = self.rows.get(from + k)?;
            game_update(&mut s, &row.input, row.dt);
            if until(&s, k) {
                return Some(k + 1);
            }
        }
        None
    }

    /// Error medio del collider de la jefa contra `b_box` de las filas siguientes.
    fn path_error(&self, st: &GameState, from: usize) -> f32 {
        let mut s = copy(st);
        let (mut e, mut n) = (0.0f32, 0u32);
        for k in 0..LOOK {
            let Some(row) = self.rows.get(from + k) else { break };
            game_update(&mut s, &row.input, row.dt);
            if let (Some(Some((x, y, _, _))), Some((cx, cy, _))) =
                (row.b_box, blimp::hits::boss_circle(blimp::game_ref(&s)))
            {
                e += (cx - x).hypot(cy - y);
                n += 1;
            }
        }
        if n == 0 { f32::MAX } else { e / n as f32 }
    }

    /// Semilla del preroll (intro antes de Level.Started) con la que la jefa sigue a `b_box` desde la fila 0.
    pub(super) fn steer_preroll(&mut self) {
        let base = self.path_error(&self.state, 0);
        if base < 1.0 {
            return;
        }
        let (mut best, mut best_e) = (None, base);
        for k in 1..=256u32 {
            let mut meta = self.meta;
            meta.seed = meta.seed.wrapping_add(k.wrapping_mul(0x9E37_79B9));
            let st = init_state_for_trace(&meta);
            let e = self.path_error(&st, 0);
            if e < best_e {
                best_e = e;
                best = Some(meta);
                if e < 1.0 {
                    break;
                }
            }
        }
        if let Some(meta) = best {
            self.state = init_state_for_trace(&meta);
            self.steer_log.push((
                self.rows[0].frame,
                format!("sentido del bucle de la jefa (semilla del preroll): error {base:.0} -> {best_e:.1} px"),
            ));
        }
    }

    pub(super) fn steer_lady_time(&mut self, ev: &mut SteamEvents, before: &GameState, f: u32) {
        let next = self.i; // primera fila futura
        let (lb, la_) = (&blimp::game_ref(before).lady, &blimp::game_ref(&self.state).lady);
        // move_cr: sentido del bucle
        if lb.state == S_INTRO && lb.sub == 0 && la_.sub == 1 {
            let angle = la_.angle;
            let other = if angle > 1.0 { 0.0 } else { core::f32::consts::TAU };
            let e0 = self.path_error(&self.state, next);
            let mut alt = copy(&self.state);
            blimp::game(&mut alt).lady.angle = other;
            let e1 = self.path_error(&alt, next);
            if e1 + 1.0 < e0 {
                self.state = alt;
                self.steer_log
                    .push((f, format!("sentido del bucle de la jefa como en Steam (error {e0:.0} -> {e1:.0} px)")));
            }
        }
        let (lb, la_) = (&blimp::game_ref(before).lady, &blimp::game_ref(&self.state).lady);
        // Espera que decide cuando empieza el siguiente ataque.
        let (codes, field): (&[u8], u8) = if lb.state == S_INTRO && lb.sub == 1 && la_.sub == 2 {
            (&[0, 1, 2], 0)
        } else if matches!(la_.state, S_TAURUS | S_SAGITTARIUS | S_GEMINI) && la_.wait_loop > lb.wait_loop + 1e-3 {
            (
                match la_.state {
                    S_TAURUS => &[3],
                    S_SAGITTARIUS => &[4],
                    _ => &[5],
                },
                1,
            )
        } else {
            return;
        };
        let Some(&(target, code)) = ev.starts.iter().find(|(t, c)| *t + 6.0 >= f as f32 && codes.contains(c)) else {
            return;
        };
        let states = lady_states(code);
        let Some(k) = self.ahead(&self.state, next, &|s, _| states.contains(&blimp::game_ref(s).lady.anim.state))
        else {
            return;
        };
        if ((f as f32 + k as f32) - target).abs() < 1.5 {
            return;
        }
        // La espera no corre siempre (bucle, Idle...): biseccion sobre su valor hasta acertar el cuadro.
        let set = |st: &mut GameState, v: f32| {
            let l = &mut blimp::game(st).lady;
            if field == 0 { l.timer = v } else { l.wait_loop = v }
        };
        let old = {
            let l = &blimp::game_ref(&self.state).lady;
            if field == 0 { l.timer } else { l.wait_loop }
        };
        let pred = |me: &Self, v: f32| -> f32 {
            let mut st = copy(&me.state);
            set(&mut st, v);
            me.ahead(&st, next, &|s, _| states.contains(&blimp::game_ref(s).lady.anim.state))
                .map_or(f32::MAX, |a| f as f32 + a as f32)
        };
        let (mut lo, mut hi) = (0.0f32, old + ((target - f as f32) / 60.0).max(0.0) + 3.0);
        let (mut best_v, mut best_e) = (old, ((f as f32 + k as f32) - target).abs());
        for _ in 0..14 {
            let mid = 0.5 * (lo + hi);
            let p = pred(self, mid);
            if (p - target).abs() < best_e {
                best_e = (p - target).abs();
                best_v = mid;
            }
            if p < target { lo = mid } else { hi = mid }
        }
        set(&mut self.state, best_v);
        self.steer_log.push((f, format!(
            "espera de la jefa como en Steam: {old:.2} -> {best_v:.2} s (ataque en Steam ~{target:.0}, port {} -> {:.0})",
            f as usize + k, pred(self, best_v)
        )));
    }
}
