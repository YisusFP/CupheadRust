// Ataques de Ribby y Croaks: arranques, disparos y pasos de cada rana (FrogsLevelShort/Tall)
// Extraido de sim.rs (sin cambios de logica).
use super::*;

impl FrogsSim {
    pub(super) fn start_rage(&mut self) {
        let w = short_idle_wait(self.short.anim, self.short.anim_t);
        build_rage(&mut self.short.sched, &mut self.rng, w);
    }

    pub(super) fn start_clap(&mut self) {
        let w = short_idle_wait(self.short.anim, self.short.anim_t);
        build_clap(&mut self.short.sched, &mut self.rng, w);
    }

    pub(super) fn start_roll(&mut self) {
        let x = self.short.x;
        let w = short_idle_wait(self.short.anim, self.short.anim_t);
        build_roll(&mut self.short.sched, x, w);
        self.short.roll_x0 = x;
    }

    pub(super) fn start_fan(&mut self) {
        let first = self.tall.first_fan;
        self.tall.first_fan = false;
        self.tall.fan_t_end = build_fan(&mut self.tall.sched, &mut self.rng, first);
        self.tall.fan_on = true;
    }

    pub(super) fn start_fireflies(&mut self) {
        let w = tall_idle_wait(self.tall.anim, self.tall.anim_t);
        build_fireflies(&mut self.tall.sched, &mut self.rng, w);
    }

    pub(super) fn spawn_fireball(&mut self, root: usize, parry: bool) {
        let (x, y) = self.short_world(RAGE_ROOTS[root].0, RAGE_ROOTS[root].1);
        let dir = if self.short.facing_right { 1.0 } else { -1.0 };
        if let Some(f) = self.fireballs.iter_mut().find(|f| !f.alive) {
            *f = Fireball { alive: true, parry, x, y, vx: SHORT_RAGE.shot_speed * dir };
        }
    }

    pub(super) fn spawn_clap(&mut self, angle_deg: f32, down: bool) {
        let (x, y) = self.short_world(CLAP_ROOT.0, CLAP_ROOT.1);
        let a = angle_deg * 0.017_453_292;
        let (vx, vy) = (cosf(a) * SHORT_CLAP.bullet_speed, sinf(a) * SHORT_CLAP.bullet_speed);
        let x_dir = if self.short.facing_right { vx } else { -vx };
        if let Some(c) = self.claps.iter_mut().find(|c| !c.alive) {
            *c = ClapBullet { alive: true, x, y, vx: x_dir, vy: if down { -vy } else { vy }, bounced: 0 };
        }
    }

    pub(super) fn spawn_firefly(&mut self, root: usize) {
        let (rx, ry) = (self.tall.x + FIREFLY_ROOTS[root].0, TALL_POS.1 + FIREFLY_ROOTS[root].1);
        let sx = if rand_bool(&mut self.rng) { 1.0 } else { -1.0 };
        let sy = if rand_bool(&mut self.rng) { 1.0 } else { -1.0 };
        let (vx, vy) = (rand01(&mut self.rng) * sx, rand01(&mut self.rng) * sy);
        let l = crate::math::sqrtf(vx * vx + vy * vy).max(0.0001);
        let r = FIREFLY_ROOT_RADIUS * rand01(&mut self.rng);
        let (tx, ty) = (rx + vx / l * r, ry + vy / l * r);
        let (px, py) = (self.tall.x + SPIT_ROOT.0, TALL_POS.1 + SPIT_ROOT.1);
        if let Some(f) = self.fireflies.iter_mut().find(|f| !f.alive) {
            *f = Firefly::spawn(px, py, tx, ty);
        }
    }

    pub(super) fn step_short(&mut self, dt: f32) {
        self.short.sched.advance(dt);
        while let Some(e) = self.short.sched.pop_due() {
            match e.kind {
                K_ANIM => {
                    self.short.set_anim(e.a as u8);
                    self.short.anim_t = self.short.sched.t - e.t;
                }
                K_SHAKE => self.shake = e.a,
                K_FIREBALL => self.spawn_fireball(e.a as usize, e.b > 0.5),
                K_CLAP => self.spawn_clap(e.a, e.b > 0.5),
                K_HIDE => {
                    self.short.hidden = true;
                    self.short.rolling = false;
                }
                K_FLIP_RIGHT => {
                    self.short.hidden = false;
                    self.short.facing_right = true;
                    self.short.x = e.b;
                }
                K_ROLL_MOVE => {
                    self.short.rolling = true;
                    self.short.roll_t0 = e.t;
                    self.short.roll_dur = e.a;
                    self.short.roll_x1 = e.b;
                }
                _ => {}
            }
        }
        if self.short.rolling {
            let v = ((self.short.sched.t - self.short.roll_t0) / self.short.roll_dur).clamp(0.0, 1.0);
            let e = 1.0 - cosf(v * core::f32::consts::FRAC_PI_2); // easeInSine
            self.short.x = self.short.roll_x0 + (self.short.roll_x1 - self.short.roll_x0) * e;
        }
    }

    pub(super) fn step_tall(&mut self, dt: f32) {
        self.tall.sched.advance(dt);
        while let Some(e) = self.tall.sched.pop_due() {
            match e.kind {
                K_T_ANIM => {
                    self.tall.set_anim(e.a as u8);
                    self.tall.anim_t = self.tall.sched.t - e.t;
                }
                K_T_FIREFLY => self.spawn_firefly(e.a as usize),
                K_T_MOVE_X => {
                    self.tall.move_t0 = e.t;
                    self.tall.move_dx = e.a;
                    self.tall.move_dur = e.b;
                    self.tall.move_x0 = self.tall.x;
                }
                _ => {}
            }
        }
        if self.tall.move_dx != 0.0 {
            let v = ((self.tall.sched.t - self.tall.move_t0) / self.tall.move_dur).clamp(0.0, 1.0);
            self.tall.x = self.tall.move_x0 + self.tall.move_dx * (1.0 - cosf(v * core::f32::consts::FRAC_PI_2));
            if v >= 1.0 {
                self.tall.move_dx = 0.0;
            }
        }
        self.fan_force = if self.tall.fan_on { fan_force(self.tall.sched.t, self.tall.fan_t_end) } else { 0.0 };
        if self.tall.fan_on && !self.tall.sched.running() && self.tall.sched.t > self.tall.fan_t_end + FAN_DECEL_TIME {
            self.tall.fan_on = false;
        }
    }

    pub(super) fn step_bullets(&mut self, dt: f32, px: f32, py: f32) {
        for f in self.fireballs.iter_mut().filter(|f| f.alive) {
            f.x += f.vx * dt;
            if f.x.abs() > 900.0 {
                f.alive = false;
            }
        }
        for c in self.claps.iter_mut().filter(|c| c.alive) {
            c.x += c.vx * dt;
            c.y += c.vy * dt;
            if (c.vy > 0.0 && c.y >= CEILING_Y) || (c.vy < 0.0 && c.y <= GROUND_Y) {
                c.vy = -c.vy;
                c.bounced += 1;
            }
            if c.x > 740.0 || c.x < -1000.0 {
                c.alive = false;
            }
        }
        for f in self.fireflies.iter_mut().filter(|f| f.alive) {
            f.step(dt, px, py);
            if f.collidable() && (f.y <= GROUND_Y || f.y >= CEILING_Y) {
                f.kill();
            }
        }
    }
}
