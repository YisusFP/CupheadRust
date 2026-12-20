// Director de fases de las ranas: estado, patrones, morph y rodada (FrogsLevel)
// Patrones y umbrales salen del modo (props.rs); Simple no tiene Morph y Experto usa RagePlusFireflies.
use super::*;

impl FrogsSim {
    pub(super) fn update_state(&mut self) {
        let p = self.props();
        let frac = self.hp / p.hp;
        let next = match (self.state, p.morph_trigger) {
            (State::Main, Some(m)) if frac < m => Some(State::Morph),
            (State::Main, _) if frac < p.roll_trigger => Some(State::Roll),
            (State::Roll, Some(m)) if frac < m => Some(State::Morph),
            _ => None,
        };
        if let Some(n) = next {
            self.state = n;
            self.cur_short = false;
            self.cur_tall = false;
            self.roll_stage = 0;
            self.fan_gap = -1.0;
            if n == State::Morph {
                self.final_form = true;
            }
        }
    }

    pub(super) fn direct(&mut self, dt: f32) {
        if let Some(ev) = fan_assist().filter(|&e| e != FAN_NONE) {
            self.assist_fan(ev);
        }
        match self.state {
            State::Main => {
                if self.cur_short && self.short_ready() {
                    self.cur_short = false;
                }
                if self.cur_tall && self.tall_ready() {
                    self.cur_tall = false;
                }
                let pats = self.props().main_patterns;
                if pats.len() == 1 && pats[0] == Pattern::RagePlusFireflies {
                    // ragePlusFireflies_cr: cada rana repite su ataque en cuanto termina (Complete)
                    if self.tall_ready() {
                        self.start_fireflies();
                    }
                    if self.short_ready() {
                        self.start_rage();
                    }
                } else if !self.cur_short && !self.cur_tall && self.short_ready() && self.tall_ready() {
                    if let Some(rage) = pattern_assist(0) {
                        self.pat_idx = pats.iter().position(|&q| (q == Pattern::ShortRage) == rage).unwrap_or(0);
                    } else {
                        self.pat_idx = (self.pat_idx + 1) % pats.len();
                    }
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
            // waitForFrogs_cr: ambas ranas libres. El sondeo (yield null) ve el Complete en el Update siguiente,
            // asi que StartMorph corta el viento un cuadro despues (Steam 232809 f3170: aun empuja -100).
            let ready = self.short_ready() && self.tall_ready();
            if !ready {
                self.morph_t = 0.0;
            } else if self.morph_t <= 0.0 {
                self.morph_t = dt;
            } else {
                self.morph_stage = 2;
                self.morph_t = 0.0;
                self.short.sched.clear();
                self.tall.sched.clear();
                self.tall.fan_on = false;
                self.fan_force = 0.0;
                self.short.rolling = false;
                // StartMorph: Play("Idle") no reinicia Idle si ya esta en Idle, y OnRoll sale al final de la
                // vuelta en curso (Steam 232809: StartMorph en 3171, Roll en ~3195, rolling_start en 3361).
                if resolve_short(self.short.anim, self.short.anim_t).0 == SA_IDLE {
                    self.morph_idle_w = short_idle_wait(self.short.anim, self.short.anim_t);
                } else {
                    self.short.set_anim(SA_IDLE);
                    self.morph_idle_w = short_idle_wait(SA_IDLE, 0.0);
                }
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
        let mut t0 = self.morph_t;
        self.morph_t += dt;
        let mut t = self.morph_t;
        // morphRoll_cr: OnRoll (sale de Idle al final de su vuelta), espera a que termine Roll y WaitForSeconds(1.5)
        let idle_len = self.morph_idle_w;
        if t0 < idle_len && t >= idle_len {
            self.short.set_anim(SA_ROLL_START);
        }
        let roll_go = idle_len + D_ROLL_START + uwait(1.5);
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
        let cont = roll_go + uwait(1.0); // rueda 1 s (t += Delta), yield null y ContinueMorph de la alta
        if t0 < cont
            && let Some(due) = morph_end_assist()
        {
            if due && t < cont {
                t0 = cont - dt;
                t = cont;
                self.morph_t = cont;
            } else if !due && t >= cont {
                t = cont - dt;
                self.morph_t = t;
            }
        }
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
        let enable_at = cont + D_MORPH_COMPLETE_EVENT;
        if t0 < enable_at && t >= enable_at {
            let demon = !self.demon_alive;
            self.tall_hidden = true;
            self.shake_once = 20.0; // CupheadLevelCamera.Shake(20, 0.6)
            self.morph_stage = 3;
            self.morphed.enable(demon, &mut self.rng, self.mode);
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
                    // rollState_cr: NextPattern (Normal: solo ShortClap; Simple/Experto alternan con ShortRage)
                    let pats = self.props().roll_patterns;
                    if let Some(rage) = pattern_assist(1) {
                        self.roll_idx = pats.iter().position(|&q| (q == Pattern::ShortRage) == rage).unwrap_or(0);
                    } else {
                        self.roll_idx = (self.roll_idx + 1) % pats.len();
                    }
                    match pats[self.roll_idx] {
                        Pattern::ShortRage => self.start_rage(),
                        _ => self.start_clap(),
                    }
                }
                if self.tall_ready() && fan_assist().is_none() {
                    if self.fan_gap > 0.0 {
                        self.fan_gap -= dt;
                    } else {
                        self.start_fan();
                        self.fan_gap = self.sp().fan.hesitate as f32;
                    }
                }
            }
        }
    }
}
