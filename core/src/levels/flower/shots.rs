//! Proyectiles de la flor: boomerang, balas de semilla, nube bomba, polen y balas de la mini flor.
use super::anim_man_gen as am;
use super::consts::*;
use super::sim::*;
use super::state::*;
use crate::levels::common::*;
use crate::math::*;

pub const BULLET_BOX: (f32, f32, f32, f32) = (6.9, -6.3, 72.5, 24.9);
pub const BOOM_BOX: (f32, f32) = (180.0, 100.0);
pub const POLLEN_R: f32 = 25.27;
pub const MBUL_BOX: (f32, f32) = (34.8, 27.6);
pub const CLOUD_EXPLODE_LEN: f32 = 0.5;

fn mid_spawn() -> (f32, f32) {
    ((TOP_SPAWN.0 + BOTTOM_SPAWN.0) / 2.0, (TOP_SPAWN.1 + BOTTOM_SPAWN.1) / 2.0)
}

fn norm(dx: f32, dy: f32) -> (f32, f32) {
    let l = sqrtf(dx * dx + dy * dy).max(0.0001);
    (dx / l, dy / l)
}

impl FlowerSim {
    pub fn spawn_boomerang(&mut self) {
        let Some(i) = self.booms.iter().position(|b| !b.alive) else { return };
        let (x, y) = mid_spawn();
        self.booms[i] = Boom { alive: true, x, y, vx: 0.0, stage: 0, t: 0.0 };
        self.timers.add_arg(K_BOOM, self.state().boomerang.initial_movement_delay, i as i16);
    }

    pub fn boom_go(&mut self, i: usize) {
        self.booms[i].vx = -(self.state().boomerang.speed as f32);
        self.booms[i].stage = 1;
        self.pot_complete();
    }

    pub fn spawn_bullets(&mut self) {
        let n = self.state().bullets.number_of_projectiles.clamp(1, MAX_BUL as i32) as usize;
        for k in 0..n {
            let f = if n > 1 { k as f32 / (n - 1) as f32 } else { 0.0 };
            let (x, y) = (
                BOTTOM_SPAWN.0 + (TOP_SPAWN.0 - BOTTOM_SPAWN.0) * f,
                BOTTOM_SPAWN.1 + (TOP_SPAWN.1 - BOTTOM_SPAWN.1) * f,
            );
            if let Some(b) = self.buls.iter_mut().find(|b| !b.alive) {
                *b = Bul { alive: true, launched: false, x, y, dx: -1.0, dy: 0.0, t: 0.0 };
            }
        }
        self.timers.add_arg(K_BUL, self.state().bullets.delay_next_shot, 0);
    }

    /// Lanza una de las balas que aun no salieron (al azar), apuntada al jugador.
    pub fn bullet_step(&mut self, j: i16) {
        let waiting = self.buls.iter().filter(|b| b.alive && !b.launched).count() as i32;
        if waiting > 0 {
            let mut k = rand_int(&mut self.rng, 0, waiting);
            for b in self.buls.iter_mut().filter(|b| b.alive && !b.launched) {
                if k == 0 {
                    let (dx, dy) = norm(self.px - b.x, self.py - b.y);
                    b.dx = dx;
                    b.dy = dy;
                    b.launched = true;
                    break;
                }
                k -= 1;
            }
        }
        let n = self.state().bullets.number_of_projectiles as i16;
        if j + 1 < n {
            self.timers.add_arg(K_BUL, self.state().bullets.delay_next_shot, j + 1);
        } else {
            self.pot_complete();
        }
    }

    pub fn spawn_cloud(&mut self) {
        let (x, y) = mid_spawn();
        if let Some(c) = self.clouds.iter_mut().find(|c| !c.alive) {
            *c = Cloud { alive: true, x, y, tx: self.px, ty: self.py, t: 0.0, exploding: false };
        }
        self.pot_complete();
    }

    pub fn spawn_mini_bullet(&mut self, x: f32, y: f32, tx: f32, ty: f32, friendly: bool) {
        let (dx, dy) = norm(tx - x, ty - y);
        if let Some(b) = self.mbuls.iter_mut().find(|b| !b.alive) {
            *b = MBul { alive: true, friendly, x, y, dx, dy, age: 0.0 };
        }
    }

    pub fn step_shots(&mut self, dt: f32) {
        let st = self.state();
        for b in self.booms.iter_mut().filter(|b| b.alive) {
            b.t += dt;
            match b.stage {
                1 => {
                    b.x += b.vx * dt;
                    if b.x < LEFT - 100.0 {
                        b.stage = 2;
                        b.t = 0.0;
                    }
                }
                2 => {
                    if b.t >= st.boomerang.off_screen_delay {
                        b.stage = 3;
                        b.y = GROUND_Y + HEIGHT / 6.0;
                        b.vx = st.boomerang.speed as f32;
                    }
                }
                3 => {
                    b.x += b.vx * dt;
                    if b.x > RIGHT + 500.0 {
                        b.alive = false;
                    }
                }
                _ => {}
            }
        }
        let bl = &st.bullets;
        for b in self.buls.iter_mut().filter(|b| b.alive && b.launched) {
            b.t += dt;
            let pct = (b.t / bl.acceleration).clamp(0.0, 1.0);
            let sp = bl.speed_min_max.0 + (bl.speed_min_max.1 - bl.speed_min_max.0) * pct;
            b.x += b.dx * sp * dt;
            b.y += b.dy * sp * dt;
            if b.x < LEFT - 100.0 || b.y > CEILING_Y + 100.0 || b.y < GROUND_Y - 300.0 || b.x > RIGHT + 300.0 {
                b.alive = false;
            }
        }
        for c in self.clouds.iter_mut().filter(|c| c.alive) {
            if c.exploding {
                c.t += dt;
                if c.t >= CLOUD_EXPLODE_LEN {
                    c.alive = false;
                }
                continue;
            }
            let (dx, dy) = (c.tx - c.x, c.ty - c.y);
            let d = sqrtf(dx * dx + dy * dy);
            let step = st.puff_up.speed as f32 * dt;
            if d > step && c.t == 0.0 {
                c.x += dx / d * step;
                c.y += dy / d * step;
            } else {
                c.t += dt; // espera delay_explosion junto al objetivo
                if c.t >= st.puff_up.delay_explosion {
                    c.exploding = true;
                    c.t = 0.0;
                    self.sfx |= SFXF_EXPLODE;
                }
            }
        }
        let ps = &st.pollen_spit;
        for p in self.pollen.iter_mut().filter(|p| p.alive) {
            p.age += dt;
            if p.moving {
                p.x -= ps.pollen_speed as f32 * dt;
                p.y = p.y0 + sinf(p.time * 6.0) * (ps.pollen_up_down_strength * p.pct);
                p.pct = (p.pct + dt * 2.0).min(1.0);
                p.time += dt;
                if p.x < LEFT - 100.0 {
                    p.alive = false;
                }
            } else {
                p.x = TOP_SPAWN.0;
                p.y = TOP_SPAWN.1;
            }
        }
        let ep = &st.enemy_plants;
        for b in self.mbuls.iter_mut().filter(|b| b.alive) {
            b.age += dt;
            let sp = ep.mini_flower_projectile_speed as f32;
            b.x += b.dx * sp * dt;
            b.y += b.dy * sp * dt;
            if b.x < LEFT - 200.0 || b.x > RIGHT + 300.0 || b.y > CEILING_Y + 200.0 || b.y < GROUND_Y - 300.0 {
                b.alive = false;
            }
        }
        // balas amigas de la mini flor que llegan a la flor le hacen dano
        for b in self.mbuls.iter_mut().filter(|b| b.alive && b.friendly) {
            if (b.x - ATTACK_POINT.0).abs() < 60.0 && (b.y - ATTACK_POINT.1).abs() < 120.0 {
                b.alive = false;
                self.hp -= ep.mini_flower_projectile_damage as f32;
            }
        }
        let _ = am::S_IDLE;
    }
}

pub const SFXF_EXPLODE: u32 = 1;
