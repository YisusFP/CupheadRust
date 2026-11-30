//! Reproduccion cuadro a cuadro de una traza de Steam para el verificador A/V. Es el bucle de
//! `tests/golden_master.rs::replay_once` (mismas ayudas: `golden_parse`, `golden_check`, `golden_blimp`,
//! `golden_super`) con tres diferencias, todas para poder comparar imagen y sonido:
//! - no apaga las balas enemigas cuando Steam no recibio daño (el arnes de fisica las borraba para evitar
//!   golpes falsos): el avion queda invulnerable mientras la vida coincide, asi las balas siguen vivas;
//! - no se detiene en la primera divergencia de fisica: la cuenta y sigue;
//! - acumula `sfx_flags` / `BlimpView.sfx` de cada `game_update`, tambien de los cuadros sin fila.
use super::*;

#[path = "../tests/golden_blimp.rs"]
mod blimp_gm;
#[path = "../tests/golden_check.rs"]
mod check;
#[path = "../tests/golden_parse.rs"]
mod parse;
#[path = "../tests/golden_super.rs"]
mod super_gm;
use crate::levels::blimp;
use parse::*;

mod steer;
mod steer_lady;
use super::steam_events::SteamEvents;

/// Limite de cuadros sin filas (igual que golden_super::MAX_GAP).
const MAX_GAP: u32 = 600;

pub struct Replay {
    meta: TraceMeta,
    rows: Vec<TraceRow>,
    state: GameState,
    i: usize,
    prev_paused: bool,
    prev_shrunk: bool,
    prev_pbox: Option<PlayerBox>,
    prev_meter: Option<f32>,
    acc_state: u32,
    acc_blimp: u32,
    acc_player: u32,
    updates: u32,
    errs: Vec<String>,
    err_total: u32,
    steam: Option<SteamEvents>,
    steer_log: Vec<(u32, String)>,
}

fn empty_input() -> InputState {
    InputState {
        move_x: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        move_y: 0,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    }
}

impl Replay {
    /// `av_jsonl`: si existe, las decisiones al azar se sincronizan con Steam (steer.rs).
    pub fn open(path: &str, av_jsonl: Option<&str>) -> Result<Replay, String> {
        let csv = std::fs::read_to_string(path).map_err(|e| e.to_string())?;
        let (meta, rows) = parse_trace(&csv)?;
        if meta.level_id != LEVEL_BLIMP {
            return Err("solo trazas de Hilda Berg (level=blimp)".into());
        }
        let state = init_state_for_trace(&meta);
        let prev_shrunk = check::plane_shrunk(&meta, &state);
        let mut r = Replay {
            meta,
            rows,
            state,
            i: 0,
            prev_paused: false,
            prev_shrunk,
            prev_pbox: None,
            prev_meter: meta.super_meter,
            acc_state: 0,
            acc_blimp: 0,
            acc_player: 0,
            updates: 0,
            errs: Vec::new(),
            err_total: 0,
            steam: av_jsonl.and_then(SteamEvents::load),
            steer_log: Vec::new(),
        };
        if r.steam.is_some() {
            r.steer_preroll();
        }
        Ok(r)
    }

    pub fn state(&self) -> *const GameState {
        &self.state
    }

    pub fn sfx(&self) -> (u32, u32) {
        (self.acc_state, self.acc_blimp)
    }

    pub fn psfx(&self) -> u32 {
        self.acc_player
    }

    /// `game_update` de la ultima fila (mas de 1 con la tarjeta KNOCKOUT o el super).
    pub fn updates(&self) -> u32 {
        self.updates
    }

    pub fn sim_errors(&self) -> String {
        self.errs.join("; ")
    }

    pub fn sim_error_count(&self) -> u32 {
        self.errs.len() as u32
    }

    pub fn steer_log(&self) -> &[(u32, String)] {
        &self.steer_log
    }

    /// `game_update` que sincroniza el azar con Steam y acumula las banderas de sonido del cuadro.
    fn upd(&mut self, input: &InputState, dt: f32) {
        let before = unsafe { core::ptr::read(&self.state) };
        game_update(&mut self.state, input, dt);
        self.steer(&before, input, dt);
        self.updates += 1;
        self.acc_state |= self.state.sfx_flags;
        self.acc_blimp |= blimp::game_ref(&self.state).sfx;
        self.acc_player |= blimp::game_ref(&self.state).psfx;
    }

    /// golden_super::press_super con `upd`.
    fn press_super(&mut self, row: usize, prev_meter: f32) {
        let (input, dt, meter) = (self.rows[row].input, self.rows[row].dt, self.rows[row].super_meter);
        if !blimp::super_paused(&self.state) {
            self.state.super_meter = prev_meter;
            let press = InputState { ex_pressed: true, ..input };
            self.upd(&press, dt);
        }
        let mut n = 0;
        while blimp::super_paused(&self.state) && n < MAX_GAP {
            self.upd(&input, dt);
            n += 1;
        }
        if let Some(sm) = meter {
            self.state.super_meter = sm;
        }
    }

    /// golden_super::run_explosion con `upd`.
    fn run_explosion(&mut self, row: usize) {
        let (input, dt) = (self.rows[row].input, self.rows[row].dt);
        let mut n = 0;
        while blimp::game_ref(&self.state).plane.paused && !blimp::super_paused(&self.state) && n < MAX_GAP {
            self.upd(&input, dt);
            n += 1;
        }
    }

    pub fn step(&mut self) -> i32 {
        let i = self.i;
        if i >= self.rows.len() {
            return -1;
        }
        self.i += 1;
        self.acc_state = 0;
        self.acc_blimp = 0;
        self.acc_player = 0;
        self.updates = 0;
        self.errs.clear();
        let meta = self.meta;
        let blimp_sync = !meta.check_boss;
        let (dt, frame) = (self.rows[i].dt, self.rows[i].frame);

        // LevelEnd.win_cr: la tarjeta KNOCKOUT (FixedDelta == 0) no tiene filas.
        while self.state.level_won && self.state.win_timer < WIN_KO_LEN {
            self.upd(&empty_input(), dt);
        }
        self.run_explosion(i);
        let row = &self.rows[i];
        if blimp_sync {
            blimp_gm::sync_boss_hp(&mut self.state, row.boss_hp);
        }
        if !meta.check_boss {
            if row.hp == Some(self.state.hp) {
                // Diferencia con golden_master: sin borrar las balas (el avion queda invulnerable).
                self.state.invuln_timer = 1.0;
                let cur_hp = self.state.hp;
                blimp::game(&mut self.state).plane.status.revive(cur_hp);
            }
            if row.parry_hit && (row.paused || !self.prev_paused) {
                self.state.hitstop_timer = HITSTOP_TIME;
                self.state.super_meter = (self.state.super_meter + EX_COST).min(SUPER_METER_MAX);
                blimp::game(&mut self.state).plane.parry_hit();
            } else if row.paused {
                if self.state.hitstop_timer <= 0.0 {
                    self.state.hitstop_timer = row.dt;
                }
            } else {
                self.state.hitstop_timer = 0.0;
            }
            if let Some(sm) = row.super_meter {
                self.state.super_meter = sm;
            }
        }
        if !meta.check_boss
            && let Some(exp_hp) = row.hp
            && exp_hp < self.state.hp
        {
            let g = blimp::game(&mut self.state);
            g.plane.status.clear_invulnerable();
            g.plane.hit();
            self.state.hp = g.plane.status.health;
            blimp_gm::set_stun_frames(&mut self.state, blimp_gm::stun_frames(&self.rows, i), dt);
        }
        if blimp_sync && blimp_gm::ending_hit(&mut self.state, self.prev_pbox.as_ref(), &self.rows[i]) {
            blimp_gm::set_stun_frames(&mut self.state, blimp_gm::stun_frames(&self.rows, i), dt);
        }
        if super_gm::super_pressed(self.prev_meter, &self.rows[i]) {
            let pm = self.prev_meter.unwrap_or(SUPER_METER_MAX);
            self.press_super(i, pm);
        }
        if blimp_sync {
            super_gm::sync_shake(&mut self.state, &self.rows[i]);
        }
        let input = self.rows[i].input;
        self.upd(&input, dt);

        let row = &self.rows[i];
        self.errs = check::compare(&meta, &self.state, row, self.prev_shrunk);
        self.err_total += self.errs.len() as u32;
        self.prev_paused = row.paused;
        self.prev_shrunk = check::plane_shrunk(&meta, &self.state);
        self.prev_pbox = row.p_box;
        self.prev_meter = row.super_meter.or(self.prev_meter);
        if blimp_sync {
            super_gm::super_hit(&mut self.state, &self.rows, i);
        }
        frame as i32
    }
}
