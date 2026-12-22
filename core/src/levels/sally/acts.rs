//! Lo que hace Sally cuadro a cuadro: la maquina de estados de `diva.rs` (ataques, cambios de acto y su salida).
use super::diva::*;
use super::shots;
use super::*;
use crate::math::cosf;

impl SallyState {
    fn jump_lists(&self) -> (&'static [u8], &'static [u8]) {
        let p = self.props();
        if self.stage == MAIN { p.jumps_main } else { p.jumps_house }
    }

    fn start_attack(&mut self, px: f32) {
        let p = self.props();
        let list = if self.stage == MAIN { p.main } else { p.house };
        let (types, counts) = self.jump_lists();
        let s = &mut self.sally;
        if !s.chain {
            s.pattern = (s.pattern + 1) % list.len() as u8;
            match list[s.pattern as usize] {
                b'K' => {
                    s.face_to(px);
                    return s.enter(KISS);
                }
                b'T' => return s.enter(TP_UMB),
                b'U' => return s.enter(UMB_INTRO),
                _ => {
                    s.count_i = (s.count_i + 1) % counts.len() as u8;
                    s.done = 0;
                }
            }
        }
        s.type_i = (s.type_i + 1) % types.len() as u8;
        s.jump = types[s.type_i as usize];
        s.enter(TAKEOFF);
    }

    fn land(&mut self, px: f32) {
        let s = &mut self.sally;
        let turn = (px > s.x) != (s.face > 0.0);
        s.enter(LAND);
        s.from.0 = if turn { 1.0 } else { 0.0 };
    }

    pub(super) fn step_sally(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        let p = self.props();
        self.sally.t += dt;
        self.sally.frame = (self.sally.t * 60.0 + 0.5) as u16;
        let (f, px) = (self.sally.frame, player.0);
        match self.sally.act {
            IDLE => {
                if f > 0 && f % 30 == 0 && f > self.sally.wait {
                    if self.sally.leaving {
                        self.sally.enter(EXIT);
                    } else {
                        self.start_attack(px);
                    }
                }
            }
            TAKEOFF if f >= 17 => {
                let range = if self.sally.jump == b'1' { p.dive_height } else { p.roll_height_main };
                let s = &mut self.sally;
                s.from = (s.x, s.y);
                s.to.1 = rand_range(&mut state.rng, range.0, range.1);
                s.enter(RISE);
            }
            RISE => {
                let s = &mut self.sally;
                // 0.1665 s: el ultimo cuadro escrito es el 9 de 10
                s.y = s.from.1 + s.to.1 * f.min(9) as f32 * 0.1;
                if f >= 10 {
                    if s.jump == b'1' {
                        let a = rand_int(&mut state.rng, 25, 35) as f32 * 0.01;
                        s.vx = s.face * cosf(a) * p.dive_speed;
                        s.vy = -p.dive_speed;
                        s.enter(DIVE);
                    } else {
                        s.enter(PREROLL);
                    }
                }
            }
            DIVE => {
                let s = &mut self.sally;
                let inside = if s.vx > 0.0 { s.x + 40.0 < 680.0 } else { s.x - 40.0 > -680.0 };
                if s.y <= SALLY_FLOOR {
                    self.land(px);
                } else {
                    if inside {
                        s.x += s.vx * dt;
                    }
                    s.y += s.vy * dt;
                }
            }
            PREROLL if f >= 4 => self.sally.enter(TRANS),
            TRANS if f >= 12 => {
                let s = &mut self.sally;
                s.from = (s.x, s.y);
                let dx = rand_range(&mut state.rng, 50.0, 100.0);
                s.to = ((s.x + s.face * dx).clamp(-640.0, 640.0), s.y + 100.0);
                s.shot_at = rand_range(&mut state.rng, 0.0, 0.3);
                s.enter(ROLL);
            }
            ROLL => {
                let s = &mut self.sally;
                let pct = f.min(17) as f32 / 60.0;
                s.x = s.from.0 + (s.to.0 - s.from.0) * pct;
                s.y = s.from.1 + (s.to.1 - s.from.1) * pct;
                if !s.fired && !s.leaving && s.t >= s.shot_at {
                    s.fired = true;
                    // `CenterPoint` durante la rodada
                    let (cx, cy) = (s.x - 5.0 * -s.face, s.y - 66.0);
                    shots::fan(&mut self.shots, (cx, cy), player, p);
                }
                if f >= 38 {
                    self.sally.vy = rand_range(&mut state.rng, p.fall.0, p.fall.1);
                    self.sally.fall_i = 1;
                    self.sally.tp = false;
                    self.sally.enter(FALL);
                }
            }
            FALL | TP_FALL => {
                let s = &mut self.sally;
                let target = if s.tp { TP_Y } else { SALLY_FLOOR };
                s.y -= s.vy * dt;
                s.vy += p.fall_accel * s.fall_i as f32;
                s.fall_i = s.fall_i.saturating_add(1);
                if s.y <= target {
                    s.y = target;
                    if s.tp { s.enter(TP_END) } else { self.land(px) }
                }
            }
            LAND if f >= 18 => {
                let count = (self.jump_lists().1[self.sally.count_i as usize] - b'0').max(1);
                let s = &mut self.sally;
                if s.from.0 > 0.0 {
                    s.face = -s.face;
                }
                if s.tp {
                    s.tp = false;
                    s.idle(6, false);
                } else {
                    s.done += 1;
                    if s.leaving {
                        s.idle(0, false);
                    } else if s.done >= count {
                        let rest = rand_range(&mut state.rng, 0.0, 30.0) as u16;
                        s.idle(rest, false);
                    } else {
                        s.idle(18, true);
                    }
                }
            }
            KISS => {
                if f >= 20 && !self.sally.fired {
                    self.sally.fired = true;
                    let s = &mut self.sally;
                    let m = -s.face;
                    // `heartType` = "P,P": todos rosas
                    shots::heart(&mut self.shots, (s.x - 180.0 * m, s.y - 12.0), m, p);
                }
                if f >= 50 {
                    // la pausa corre desde que sale el corazon
                    let rest = (p.kiss_hesitate * 60.0) as i32 - 30;
                    self.sally.idle(rest.max(0) as u16, false);
                }
            }
            UMB_INTRO if f >= 23 => self.sally.enter(UMB_START),
            UMB_START if f >= 12 => self.sally.enter(UMB_SPIN),
            UMB_SPIN => {
                let first = (p.umb_delay * 60.0 + 0.5) as u16;
                let gap = (p.umb_volley * 60.0 + 0.5) as u16;
                let last = first + gap * (p.umb_count as u16 - 1);
                if f >= first && (f - first) % gap == 0 && f <= last {
                    let s = &self.sally;
                    let m = -s.face;
                    // `SpawnPoint[0]` sale hacia donde mira y `SpawnPoint[1]` al reves
                    shots::mouse(&mut self.shots, (s.x - 98.0 * m, s.y + 130.0), s.face, p);
                    shots::mouse(&mut self.shots, (s.x + 73.0 * m, s.y + 136.0), -s.face, p);
                }
                if f >= last + 9 {
                    self.sally.enter(UMB_END);
                }
            }
            UMB_END if f >= 20 => {
                let rest = (p.umb_hesitate * 60.0) as i32 - 29;
                self.sally.idle(rest.max(0) as u16, false);
            }
            TP_UMB if f >= 22 => self.sally.enter(TP_OUT),
            TP_OUT if f >= 37 => {
                self.sally.y = HIGH;
                self.sally.enter(TP_IN);
            }
            TP_IN if f >= 20 => self.sally.enter(TP_LOOP),
            TP_LOOP if f >= 14 => {
                let s = &mut self.sally;
                let offset = p.tp_offsets[s.offset_i as usize % p.tp_offsets.len()];
                s.offset_i = (s.offset_i + 1) % p.tp_offsets.len() as u8;
                s.x = px + offset;
                if offset <= 0.0 {
                    s.x = s.x.max(-605.0);
                    s.face = -s.face;
                } else {
                    s.x = s.x.min(605.0);
                }
                s.vy = rand_range(&mut state.rng, p.fall.0, p.fall.1);
                s.fall_i = 1;
                s.tp = true;
                s.enter(TP_FALL);
            }
            TP_END => {
                let s = &mut self.sally;
                if f > 33 {
                    s.y = (s.y - 700.0 * dt).max(SALLY_FLOOR);
                }
                if f >= 46 {
                    s.y = SALLY_FLOOR;
                    self.land(px);
                }
            }
            EXIT if f >= 23 => {
                self.sally.enter(GONE);
                self.church.close_curtain(self.secret);
            }
            GONE if self.church.curtain_open() => {
                let s = &mut self.sally;
                // entra por el lado contrario al jugador
                s.face = if px > 0.0 { 1.0 } else { -1.0 };
                s.x = -840.0 * s.face;
                s.y = SALLY_FLOOR;
                s.enter(INTRO2);
            }
            INTRO2 => {
                let s = &mut self.sally;
                // `slide_cr`: 0.75 s con `easeInOutSine`, a 24 pasos por segundo
                let step = (s.t.min(0.75) * 24.0) as u32 as f32 / 18.0;
                let k = 0.5 - 0.5 * cosf(core::f32::consts::PI * step);
                s.x = -s.face * (840.0 - 500.0 * k);
                if f >= 123 {
                    s.leaving = false;
                    s.invincible = false;
                    s.type_i = 0;
                    s.idle(60, false);
                    let n = p.house.len() as i32;
                    s.pattern = rand_int(&mut state.rng, 0, n) as u8;
                    s.count_i = rand_int(&mut state.rng, 0, p.jumps_house.1.len() as i32) as u8;
                    self.house.start(state, self.secret);
                }
            }
            DEATH if f >= 40 => self.sally.enter(ASCEND),
            ASCEND => {
                self.sally.y += 300.0 * dt;
                if self.sally.y >= 660.0 {
                    self.sally.enter(DEAD);
                    self.angel.start(self.secret);
                }
            }
            _ => {}
        }
    }
}
