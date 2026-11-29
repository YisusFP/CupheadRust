//! Semillas, plantas enemigas (venus, chomper, mini flor) y manos de enredadera (fase 2).
use super::anim_mini_gen as mg;
use super::colliders::*;
use super::colliders_plants::*;
use super::consts::*;
use super::sim::*;
use super::state::*;
use crate::levels::common::*;
use crate::math::*;

/// Retraso del brote de enredadera: TriggerVine (0.4167 s tras aterrizar) y duracion del clip de brote.
const VINE_TRIGGER_T: f32 = 0.4167;
const SPROUT_LEN: [f32; 3] = [0.8333, 0.8333, 1.0];
/// SpawnPoint de la planta al terminar el brote (ver clips *_sprout): (dx, dy) sobre el suelo.
const SPROUT_SPAWN: [(f32, f32); 3] = [(-12.3, 222.9), (5.7, 280.9), (-45.7, 349.7)];
const CHOMPER_LANDING_LEN: f32 = 0.5;
const VENUS_MOVE_START: f32 = 0.4167;

pub fn hand_len(stage: usize) -> f32 {
    VINE_HAND_COLS[stage].len() as f32 / 24.0
}

/// Caja (cx, cy, semieje x, semieje y) de un Col respecto a una posicion.
pub fn col_box(c: Col, x: f32, y: f32) -> (f32, f32, f32, f32) {
    (x + c.0, y + c.1, c.2 * 0.5, c.3 * 0.5)
}

impl FlowerSim {
    pub fn spawn_seed(&mut self, x: f32, t: u8) {
        let kind = match t {
            b'B' => 1,
            b'C' => 2,
            _ => 0,
        };
        if let Some(s) = self.seeds.iter_mut().find(|s| !s.alive) {
            *s = Seed { alive: true, kind, x, y: HEIGHT, age: 0.0, landed: false, land_t: 0.0, spawned: false };
        }
    }

    pub fn step_plants(&mut self, dt: f32) {
        let ep = &self.state().enemy_plants;
        let fall = ep.falling_seed_speed as f32 * dt;
        let mut new_venus: [(f32, f32); 2] = [(0.0, 0.0); 2];
        let mut nv = 0;
        let mut new_chomp: Option<(f32, f32)> = None;
        let mut new_sprout: [Option<(u8, f32)>; 2] = [None; 2];
        let mut ns = 0;
        let mut mini_claimed = self.mini_alive;
        for s in self.seeds.iter_mut().filter(|s| s.alive) {
            s.age += dt;
            if !s.landed {
                s.y -= fall;
                if s.y <= GROUND_Y {
                    s.y = GROUND_Y;
                    s.landed = true;
                    if s.kind == 2 {
                        if mini_claimed {
                            s.kind = 0; // ya hay mini flor: al aterrizar se vuelve venus
                        } else {
                            mini_claimed = true;
                            self.mini_alive = true;
                        }
                    }
                }
                continue;
            }
            s.land_t += dt;
            if s.kind == 1 {
                if s.land_t >= CHOMPER_LANDING_LEN {
                    new_chomp = Some((s.x, GROUND_Y));
                    s.alive = false;
                }
            } else if !s.spawned && s.land_t >= VINE_TRIGGER_T && ns < 2 {
                s.spawned = true;
                new_sprout[ns] = Some((if s.kind == 2 { 2 } else { 0 }, s.x));
                ns += 1;
            } else if s.land_t > 1.0 {
                s.alive = false;
            }
        }
        for sp in new_sprout.iter().flatten() {
            if let Some(q) = self.sprouts.iter_mut().find(|q| !q.alive) {
                *q = Sprout { alive: true, kind: sp.0, x: sp.1, t: 0.0 };
            }
        }
        for q in self.sprouts.iter_mut().filter(|q| q.alive) {
            q.t += dt;
            if q.t >= SPROUT_LEN[q.kind as usize] {
                q.alive = false;
                let (dx, dy) = SPROUT_SPAWN[q.kind as usize];
                if q.kind == 2 {
                    self.mini = Mini::empty();
                    self.mini.alive = true;
                    self.mini.hp = ep.mini_flower_plant_hp as f32;
                    self.mini.x = q.x + dx;
                    self.mini.y = GROUND_Y + dy;
                    self.mini.anim.play(mg::S_SPROUT);
                    mg::init_params(&mut self.mini.anim);
                } else if nv < 2 {
                    new_venus[nv] = (q.x + dx, GROUND_Y + dy);
                    nv += 1;
                }
            }
        }
        for v in new_venus.iter().take(nv) {
            if let Some(q) = self.venus.iter_mut().find(|q| !q.alive) {
                *q = Venus {
                    alive: true,
                    x: v.0,
                    y: v.1,
                    ang: core::f32::consts::PI,
                    hp: ep.venus_plant_hp as f32,
                    t: 0.0,
                    dying: 0.0,
                    lock: false,
                    off: 0.0,
                };
            }
        }
        if let Some((x, y)) = new_chomp {
            if let Some(q) = self.chomps.iter_mut().find(|q| !q.alive) {
                *q = Chomp { alive: true, x, y, hp: ep.chomper_plant_hp as f32, t: 0.0, dying: 0.0 };
            }
        }
        self.step_venus(dt);
        for c in self.chomps.iter_mut().filter(|c| c.alive) {
            c.t += dt;
            if c.dying > 0.0 {
                c.dying -= dt;
                if c.dying <= 0.0 {
                    c.alive = false;
                }
            }
        }
        self.step_mini(dt);
        self.step_hands(dt);
    }

    fn step_venus(&mut self, dt: f32) {
        let ep = &self.state().enemy_plants;
        let (px, py) = (self.px, self.py);
        for v in self.venus.iter_mut().filter(|v| v.alive) {
            v.t += dt;
            if v.dying > 0.0 {
                v.dying -= dt;
                if v.dying <= 0.0 {
                    v.alive = false;
                }
                continue;
            }
            // move_cr arranca al terminar el brote (Spawn 0.25 s + Path_Start 0.167 s)
            if v.t < VENUS_MOVE_START {
                continue;
            }
            // right gira hacia -vector al jugador a rotationSpeed rad/s; avanza por -right (hacia el jugador).
            // Al quedar a menos de 5 grados, lockRotation fija el rumbo para siempre.
            if !v.lock && v.t >= ep.venus_turning_delay {
                let want = atan2f(py - v.y, px - v.x);
                let mut d = want - v.ang;
                while d > core::f32::consts::PI {
                    d -= 2.0 * core::f32::consts::PI;
                }
                while d < -core::f32::consts::PI {
                    d += 2.0 * core::f32::consts::PI;
                }
                let m = ep.venus_turning_speed as f32 * dt;
                let step = d.clamp(-m, m);
                v.ang += step;
                if (d - step).abs() < 5.0f32.to_radians() {
                    v.lock = true;
                }
            }
            let sp = ep.venus_movment_speed as f32 * dt;
            v.x += cosf(v.ang) * sp;
            v.y += sinf(v.ang) * sp;
            if v.y <= GROUND_Y {
                v.dying = 0.5; // OnCollisionGround -> Die
            } else if v.x < LEFT || v.x > RIGHT || v.y > CEILING_Y {
                v.off += dt; // paredes y techo: offScreenDeath_cr destruye a los 0.5 s
                if v.off >= 0.5 {
                    v.alive = false;
                }
            }
        }
    }

    fn step_mini(&mut self, dt: f32) {
        if !self.mini.alive {
            return;
        }
        let ep = &self.state().enemy_plants;
        let spd = ep.mini_flower_movment_speed as f32;
        let (px, py) = (self.px, self.py);
        let m = &mut self.mini;
        let ev = m.anim.step(&mg::TABLE, dt);
        if m.dying > 0.0 {
            m.dying -= dt;
            if m.dying <= 0.0 {
                m.alive = false;
            }
            return;
        }
        let pivot = (LEFT + WIDTH / 2.5, CEILING_Y - HEIGHT / 8.0);
        if ev & (1 << mg::EV_ONINTROEND) != 0 && !m.active && m.fly_t == 0.0 {
            m.fly_t = 0.001; // empieza el vuelo inicial hacia el pivote
        }
        if m.fly_t > 0.0 && !m.active {
            m.y += spd * 60.0 * dt;
            if m.y >= pivot.1 {
                m.active = true;
                m.fly_t = 0.0;
                m.dir = if m.x < pivot.0 { 1.0 } else { -1.0 };
                m.shoot_in = rand_range(&mut self.rng, ep.mini_flower_shoot_delay.0, ep.mini_flower_shoot_delay.1);
            }
        } else if m.active && !m.attacking {
            m.fly_t += dt;
            let v = sinf(m.fly_t * spd / 3.0).clamp(-2.0, 2.0);
            let (tx, ty) = (pivot.0 + m.dir * spd * v * 4000.0 / 60.0, pivot.1);
            let k = (0.03 * 60.0 * dt).min(1.0);
            m.x += (tx - m.x) * k;
            m.y += (ty - m.y) * k;
        }
        if m.active {
            m.shoot_in -= dt;
            if m.shoot_in <= 0.0 {
                m.shoot_in = rand_range(&mut self.rng, ep.mini_flower_shoot_delay.0, ep.mini_flower_shoot_delay.1);
                if !m.attacking {
                    m.attacking = true;
                    m.anim.set_trigger(mg::P_ONATTACK);
                }
            }
        }
        if ev & (1 << mg::EV_STARTEDSHOOTING) != 0 {
            let (x, y, fr) = (m.x, m.y + 10.0, m.friendly);
            let (tx, ty) = if fr { ATTACK_POINT } else { (px, py) };
            self.spawn_mini_bullet(x, y, tx, ty, fr);
        }
        if ev & (1 << mg::EV_ENDEDSHOOTING) != 0 {
            self.mini.attacking = false;
        }
    }

    /// Mini flor amiga (parry de su bala): pasa a azul y dispara a la flor.
    pub fn make_mini_friendly(&mut self) {
        if self.mini.alive && !self.mini.friendly {
            self.mini.friendly = true;
            self.mini.anim.set_trigger(mg::P_ONFRIENDLY);
            self.mini.anim.set_int(mg::P_VARIANT, 2);
        }
    }

    pub fn kill_mini(&mut self) {
        self.mini.dead = true;
        self.mini.dying = 0.6;
        self.mini.anim.set_trigger(mg::P_ONDEATH);
        self.mini_alive = false;
    }

    fn step_hands(&mut self, dt: f32) {
        let v = &self.state().vine_hands;
        for h in self.hands.iter_mut().filter(|h| h.alive) {
            h.t += dt;
            let len = match h.stage {
                0 => hand_len(0),
                1 => v.first_position_hold,
                2 => hand_len(2),
                3 => v.second_position_hold,
                _ => hand_len(4),
            };
            if h.t >= len {
                h.t -= len;
                if h.stage >= 4 {
                    h.alive = false;
                } else {
                    h.stage += 1;
                }
            }
        }
    }
}
