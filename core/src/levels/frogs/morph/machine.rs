// Monedas, ataque y rodillos de la tragamonedas (FrogsLevelMorphed)
// Extraido de morph.rs (sin cambios de logica).
use super::*;

impl Morphed {
    pub(super) fn start_coin_loop(&mut self) {
        self.coin_t = 0.0;
        self.coin_val = 0.0;
        self.coin_delay = 0.0;
    }

    pub(super) fn coin_step(&mut self, dt: f32, px: f32, py: f32) {
        let delay = lerp(MORPH.coin_delay, self.coin_val);
        if self.coin_delay >= delay {
            self.coin_delay = 0.0;
            self.shot_pending = SHOOT_EVENT;
            self.mouth_t = D_SHOOT;
        }
        if self.coin_val < 1.0 {
            self.coin_val = self.coin_t / MORPH.coin_min_max_time;
            self.coin_t += dt;
        } else {
            self.coin_val = 1.0;
        }
        self.coin_delay += dt;
        if self.shot_pending >= 0.0 {
            self.shot_pending -= dt;
            if self.shot_pending < 0.0 {
                let a = atan2f(py - COIN_ROOT.1, px - COIN_ROOT.0);
                let sp = lerp(MORPH.coin_speed, self.coin_val);
                if let Some(c) = self.coins.iter_mut().find(|c| !c.alive) {
                    *c = Coin { alive: true, x: COIN_ROOT.0, y: COIN_ROOT.1, vx: cosf(a) * sp, vy: sinf(a) * sp };
                }
                self.shot_pending = -1.0;
            }
        }
    }

    pub(super) fn spawn(&mut self, kind: u8, speed: f32, up: bool) {
        if let Some(b) = self.bullets.iter_mut().find(|b| !b.alive) {
            *b = SlotBullet::spawn(kind, speed, up);
        }
    }

    /// Un tick de los bucles de disparo (snake_cr / bison_cr / tiger_cr / oni_cr). Devuelve true al terminar.
    pub(super) fn attack_step(&mut self, dt: f32, rng: &mut u32) -> bool {
        let m = &MORPH;
        let (dur, spd, dly): (f32, (f32, f32), (f32, f32)) = match self.mode {
            MODE_SNAKE => (m.snake_duration, m.snake_speed, m.snake_delay),
            MODE_BISON => (m.bison_duration as f32, m.bison_speed, m.bison_delay),
            MODE_TIGER => (m.tiger_duration, (m.tiger_speed, m.tiger_speed), m.tiger_delay),
            _ => (DEMON.max_time, DEMON.speed, DEMON.delay),
        };
        let oni = self.mode == MODE_ONI;
        if !oni && self.atk_t >= dur {
            return true;
        }
        if self.atk_bd >= self.atk_delay {
            self.atk_speed = lerp(spd, self.atk_val);
            match self.mode {
                MODE_SNAKE => self.spawn(MODE_SNAKE, self.atk_speed, false),
                MODE_TIGER => self.spawn(MODE_TIGER, self.atk_speed, false),
                MODE_BISON => {
                    let up = self.dir_up;
                    self.spawn(MODE_BISON, self.atk_speed, up);
                    let last = self.dir_up;
                    self.dir_up = rand_int(rng, 0, 2) == 0;
                    self.same_dir = if last == self.dir_up { self.same_dir + 1 } else { 0 };
                    if self.same_dir >= 3 {
                        self.dir_up = !self.dir_up;
                        self.same_dir = 0;
                    }
                }
                _ => {
                    let s = DEMON.strings[self.main_idx];
                    let c = s.split(',').nth(self.idx).unwrap_or("S").as_bytes()[0];
                    match c {
                        b'S' => self.spawn(MODE_SNAKE, self.atk_speed, false),
                        b'T' => self.spawn(MODE_TIGER, self.atk_speed, false),
                        b'B' => {
                            let up = rand_int(rng, 0, 2) == 0;
                            self.spawn(MODE_BISON, self.atk_speed, up);
                        }
                        _ => self.spawn(MODE_ONI, self.atk_speed, false),
                    }
                    if self.idx < 11 {
                        self.idx += 1;
                    } else {
                        self.main_idx = (self.main_idx + 1) % DEMON.strings.len();
                        self.idx = 0;
                    }
                }
            }
            self.atk_bd = 0.0;
        }
        self.atk_delay = lerp(dly, self.atk_val);
        self.atk_bd += dt;
        if self.atk_val < 1.0 {
            self.atk_val = self.atk_t / dur;
            self.atk_t += dt;
        } else {
            self.atk_val = 1.0;
        }
        false
    }

    pub(super) fn slots_update(&mut self) {
        let s = MORPH.slot_selection_duration_pct;
        let stop = 3.0 * s;
        let flash0 = stop + 1.0 * s;
        let fl = 0.8 * s;
        let mode_off = SLOT_OFFSETS[self.mode as usize];
        for i in 0..3 {
            let d = 0.2 * i as f32;
            let tt = self.pt - d;
            if tt < 0.0 {
                continue;
            }
            if self.pt - d < stop {
                self.slot_offset[i] = (tt * 5.0) % 1.0;
                self.slots_spinning = true;
            } else {
                let v = ((self.pt - stop - d) / 1.0).clamp(0.0, 1.0);
                self.slot_offset[i] = ease_out_elastic(-3.0, mode_off, v);
            }
            self.slot_flash[i] = (0..3).any(|k| {
                let a = flash0 + fl * k as f32 + d;
                self.pt >= a && self.pt < a + 0.2
            });
        }
        self.slots_spinning = self.pt < stop + 0.4;
    }
}
