// Director de fases de las ranas: estado, patrones, morph y rodada (FrogsLevel)
// Extraido de sim.rs (sin cambios de logica).
use super::*;

impl FrogsSim {
    pub(super) fn update_state(&mut self) {
        let frac = self.hp / FROGS_HP;
        let next = match self.state {
            State::Main if frac <= ROLL_TRIGGER => Some(State::Roll),
            State::Roll if frac <= MORPH_TRIGGER => Some(State::Morph),
            _ => None,
        };
        if let Some(n) = next {
            self.state = n;
            self.cur_short = false;
            self.cur_tall = false;
            self.pat_idx = 0;
            self.roll_stage = 0;
            self.fan_gap = -1.0;
            if n == State::Morph {
                self.final_form = true;
            }
        }
    }

    pub(super) fn direct(&mut self, dt: f32) {
        match self.state {
            State::Main => {
                if self.cur_short && self.short_ready() {
                    self.cur_short = false;
                }
                if self.cur_tall && self.tall_ready() {
                    self.cur_tall = false;
                }
                if !self.cur_short && !self.cur_tall && self.short_ready() && self.tall_ready() {
                    let pats = state_patterns(State::Main);
                    self.pat_idx = (self.pat_idx + 1) % pats.len();
                    match pats[self.pat_idx] {
                        Pattern::ShortRage => {
                            self.start_rage();
                            self.cur_short = true;
                        }
                        _ => {
                            self.start_fireflies();
                            self.cur_tall = true;
                        }
                    }
                }
            }
            State::Roll => self.direct_roll(dt),
            State::Morph => {}
        }
    }

    pub(super) fn step_morph(&mut self, dt: f32, _px: f32, _py: f32) {
        if self.state != State::Morph {
            return;
        }
        if self.morph_stage == 0 {
            self.morph_stage = 1;
        }
        if self.morph_stage == 1 {
            // waitForFrogs_cr: ambas ranas libres
            if self.short_ready() && self.tall_ready() {
                self.morph_stage = 2;
                self.morph_t = 0.0;
                self.short.sched.clear();
                self.tall.sched.clear();
                self.tall.fan_on = false;
                self.fan_force = 0.0;
                self.short.rolling = false;
                self.short.set_anim(SA_IDLE);
                self.tall.set_anim(TA_MORPH);
                self.morph_roll_x0 = self.short.x;
                self.morph_roll_y0 = self.short.y;
                self.morph_tall_x0 = self.tall.x;
            }
            return;
        }
        if self.morph_stage != 2 {
            return;
        }
        let t0 = self.morph_t;
        self.morph_t += dt;
        let t = self.morph_t;
        // morphRoll_cr: Play("Idle") + OnRoll (sale de Idle al final de su vuelta), espera a que termine Roll y 1.5 s
        let idle_len = short_idle_wait(SA_IDLE, 0.0);
        if t0 < idle_len && t >= idle_len {
            self.short.set_anim(SA_ROLL_START);
        }
        let roll_go = idle_len + D_ROLL_START + 1.5;
        if t0 < roll_go && t >= roll_go {
            self.short.set_anim(SA_ROLLING_START);
        }
        if t0 < roll_go && t >= roll_go {
            self.shake = 4.0;
        }
        if t >= roll_go {
            let v = ((t - roll_go) / 1.0).clamp(0.0, 1.0);
            let end = (self.tall.x + SHORT_MORPH_ROOT.0, TALL_POS.1 + SHORT_MORPH_ROOT.1);
            self.short.x = self.morph_roll_x0 + (end.0 - self.morph_roll_x0) * v;
            self.short.y = self.morph_roll_y0 + (end.1 - self.morph_roll_y0) * v;
        }
        let cont = roll_go + 1.0; // la rana baja llega y la alta continua
        if t0 < cont && t >= cont {
            self.short.hidden = true;
            self.shake = 0.0;
            self.tall.set_anim(TA_MORPH_CONTINUE);
        }
        if t >= cont {
            let v = ((t - cont) / 1.0).clamp(0.0, 1.0);
            let e = 0.5 - 0.5 * cosf(v * core::f32::consts::PI); // easeInOutSine
            self.tall.x = self.morph_tall_x0 + (TALL_MORPH_END.0 - self.morph_tall_x0) * e;
        }
        let enable_at = cont + D_MORPH_END;
        if t0 < enable_at && t >= enable_at {
            let demon = !self.demon_alive;
            self.tall_hidden = true;
            self.shake_once = 20.0; // CupheadLevelCamera.Shake(20, 0.6)
            self.morph_stage = 3;
            self.morphed.enable(demon, &mut self.rng);
        }
    }

    pub(super) fn direct_roll(&mut self, dt: f32) {
        match self.roll_stage {
            0 => {
                if self.short_ready() && self.tall_ready() {
                    self.start_roll();
                    self.roll_stage = 1;
                }
            }
            1 => {
                if self.short_ready() {
                    self.roll_stage = 2;
                    self.fan_gap = 1.0; // rollFan_cr: espera 1 s tras terminar el roll
                }
            }
            _ => {
                if self.short_ready() {
                    self.start_clap(); // unico patron de Roll (Normal): ShortClap
                }
                if self.tall_ready() {
                    if self.fan_gap > 0.0 {
                        self.fan_gap -= dt;
                    } else {
                        self.start_fan();
                        self.fan_gap = TALL_FAN.hesitate as f32;
                    }
                }
            }
        }
    }
}
