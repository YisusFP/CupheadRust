//! Semillas, plantas enemigas (venus, chomper, mini flor) y manos de enredadera (fase 2).
use super::anim_mini_gen as mg;
use super::colliders::*;
use super::colliders_plants::*;
use super::consts::*;
use super::shots::drop_petals;
use crate::levels::hit_flash::HitFlash;
use super::sim::*;
use super::state::*;
use crate::levels::common::*;
use crate::math::*;

/// Retraso del brote de enredadera: TriggerVine (0.4167 s tras aterrizar) y duracion del clip de brote.
// OnSeedLand waits for Landing, then Ground_Burst_Start emits TriggerVine.
// triggerVine_cr waits for two ends of frame before enabling the vine layer.
const VINE_TRIGGER_T: f32 = CHOMPER_LANDING_LEN + 10.0 / 24.0 + 2.0 / 60.0;
const SPROUT_RELEASE: [f32; 3] = [0.8333, 0.8333, 1.0];
/// SpawnPoint de la planta al terminar el brote (ver clips *_sprout): (dx, dy) sobre el suelo.
const SPROUT_SPAWN: [(f32, f32); 3] = [(-12.3, 222.9), (5.7, 280.9), (-45.7, 349.7)];
const CHOMPER_LANDING_LEN: f32 = 20.0 / 24.0;
const VENUS_MOVE_START: f32 = 10.0 / 24.0;
/// Lo que se ve morir cada planta. La venus, su clip; el chomper, 0,0625 s y un cuadro y luego la explosion (1 s); la mini
/// flor, la explosion (1,1667 s), que empieza con el clip del cuerpo (0,25 s). Las hojas caen a los 0,25 s, 0,33 s y 0,1667 s.
pub const VENUS_DEATH: f32 = 1.0;
pub const CHOMP_DEATH: f32 = CHOMP_BLAST + 1.0;
pub const CHOMP_BLAST: f32 = 0.0625 + 1.0 / 60.0;
pub const MINI_DEATH: f32 = 14.0 / 12.0;
const MINI_BODY: f32 = 0.25;
const PETALS_AT: [f32; 3] = [0.25, CHOMP_BLAST + 0.25, 2.0 / 12.0];

/// Descuenta la muerte `left` de una planta que dura `len`. `true` en el cuadro en que suelta los petalos.
fn wilt(left: &mut f32, len: f32, petals_at: f32, dt: f32) -> bool {
    let before = len - *left;
    *left -= dt;
    before < petals_at && len - *left >= petals_at
}

pub fn hand_len(stage: usize) -> f32 {
    VINE_HAND_COLS[stage].len() as f32 / 24.0
}

/// Caja (cx, cy, semieje x, semieje y) de un Col respecto a una posicion.
pub fn col_box(c: Col, x: f32, y: f32) -> (f32, f32, f32, f32) {
    (x + c.0, y + c.1, c.2 * 0.5, c.3 * 0.5)
}

#[test]
fn seed_landing_precedes_ground_burst_and_vine() {
    let mut sim = FlowerSim::new(17);
    sim.spawn_seed(100., b'A');
    sim.seeds[0].y = GROUND_Y;
    let dt = 1.0 / 60.0;
    sim.step_plants(dt);
    for _ in 0..76 { sim.step_plants(dt); }
    assert!(!sim.sprouts[0].alive);
    sim.step_plants(dt);
    assert!(sim.sprouts[0].alive);
    for _ in 0..51 { sim.step_plants(dt); }
    assert!(sim.venus[0].alive && sim.sprouts[0].alive);
    for _ in 0..140 { sim.step_plants(dt); }
    assert!(!sim.sprouts[0].alive);
}

/// Hueco para otra planta. Si todos estan ocupados, el de la que lleva mas tiempo muriendo: Steam no tiene tope, y una que ya
/// solo se despide no puede impedir que salga la siguiente. `look`: (viva, lo que le queda muriendo).
fn room<T>(list: &mut [T], look: impl Fn(&T) -> (bool, f32)) -> Option<&mut T> {
    let free = list.iter().position(|q| !look(q).0);
    let oldest = || {
        let fading = list.iter().enumerate().filter(|(_, q)| look(q).1 > 0.0);
        fading.min_by(|a, b| look(a.1).1.total_cmp(&look(b.1).1)).map(|(i, _)| i)
    };
    free.or_else(oldest).map(move |i| &mut list[i])
}

impl Mini {
    /// Segundos desde que murio, o `None` si sigue viva. `body`: aun se ve su cuerpo.
    pub fn dead_for(&self) -> Option<(f32, bool)> {
        self.dead.then(|| (MINI_DEATH - self.dying, MINI_DEATH - self.dying < MINI_BODY))
    }
}

impl FlowerSim {
    pub fn spawn_seed(&mut self, x: f32, t: u8) {
        let kind = match t {
            b'B' => 1,
            b'C' => 2,
            _ => 0,
        };
        let look = crate::levels::rand::rand_int(&mut self.petal_rng, 0, 3) as u8;
        if let Some(s) = self.seeds.iter_mut().find(|s| !s.alive) {
            *s = Seed { alive: true, kind, x, y: HEIGHT, age: 0.0, landed: false, land_t: 0.0, spawned: false, look };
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
                if s.land_t + 1e-6 >= CHOMPER_LANDING_LEN {
                    new_chomp = Some((s.x, GROUND_Y + 26.4));
                    s.alive = false;
                }
            } else if !s.spawned && s.land_t + 1e-6 >= VINE_TRIGGER_T && ns < 2 {
                s.spawned = true;
                let kind = if s.kind == 2 { 2 } else { crate::levels::rand::rand_int(&mut self.petal_rng, 0, 2) as u8 };
                new_sprout[ns] = Some((kind, s.x));
                ns += 1;
            } else if s.land_t >= CHOMPER_LANDING_LEN + 16.0 / 24.0 {
                s.alive = false;
            }
        }
        for sp in new_sprout.iter().flatten() {
            if let Some(q) = self.sprouts.iter_mut().find(|q| !q.alive) {
                *q = Sprout { alive: true, kind: sp.0, x: sp.1, t: 0.0 };
            }
        }
        for q in self.sprouts.iter_mut().filter(|q| q.alive) {
            let previous = q.t;
            q.t += dt;
            let release = SPROUT_RELEASE[q.kind as usize];
            // La planta sale una vez. El tallo termina su clip de 12 fps por separado.
            let frames = if q.kind == 2 { 36.0 } else { 34.0 };
            if q.t >= frames / 12.0 + 0.25 {
                q.alive = false;
            }
            if previous < release && q.t >= release {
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
            if let Some(q) = room(&mut self.venus, |q| (q.alive, q.dying)) {
                *q = Venus {
                    variant: crate::levels::rand::rand_int(&mut self.petal_rng, 0, 6) as u8,
                    alive: true,
                    x: v.0,
                    y: v.1,
                    ang: core::f32::consts::PI,
                    hp: ep.venus_plant_hp as f32,
                    t: 0.0,
                    dying: 0.0,
                    flash: HitFlash::NEW,
                    lock: false,
                    off: 0.0,
                };
            }
        }
        if let Some((x, y)) = new_chomp {
            if let Some(q) = room(&mut self.chomps, |q| (q.alive, q.dying)) {
                let variant = crate::levels::rand::rand_int(&mut self.petal_rng, 0, 3) as u8;
                *q = Chomp { variant, alive: true, x, y, hp: ep.chomper_plant_hp as f32, t: 0.0, dying: 0.0, flash: HitFlash::NEW };
            }
        }
        self.step_venus(dt);
        let vine_hit = if self.vine.state != 0 {
            let v = crate::coltab::frame(VINE_COLS[self.vine.state as usize], 24.0, self.vine.t, true);
            v.0.then_some((VINE_POS.0 + v.1, VINE_POS.1 + v.2, v.3 * 0.5, v.4 * 0.5))
        } else {
            None
        };
        if let Some(vb) = vine_hit {
            for s in self.seeds.iter_mut().filter(|s| s.alive) {
                let sb = super::hits::seed_box(s);
                if box_box(vb.0, vb.1, vb.2, vb.3, sb.0, sb.1, sb.2, sb.3) {
                    s.alive = false;
                }
            }
        }
        for c in self.chomps.iter_mut().filter(|c| c.alive) {
            c.t += dt;
            c.flash.step(c.hp, dt);
            if c.dying <= 0.0
                && let Some(vb) = vine_hit
            {
                let cb = col_box(CHOMPER_COLS[0][0], c.x, c.y);
                if box_box(vb.0, vb.1, vb.2, vb.3, cb.0, cb.1, cb.2, cb.3) {
                    c.hp -= 1.0;
                    if c.hp <= 0.0 {
                        c.dying = CHOMP_DEATH;
                    }
                }
            }
            if c.dying > 0.0 {
                if wilt(&mut c.dying, CHOMP_DEATH, PETALS_AT[1], dt) {
                    drop_petals(&mut self.fx_pollen, &mut self.petal_rng, c.x, c.y + 70.0, 5);
                }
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
            v.flash.step(v.hp, dt);
            if v.dying > 0.0 {
                if wilt(&mut v.dying, VENUS_DEATH, PETALS_AT[0], dt) {
                    drop_petals(&mut self.fx_pollen, &mut self.petal_rng, v.x, v.y, 5);
                }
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
                v.dying = VENUS_DEATH; // OnCollisionGround -> Die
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
        m.flash.step(m.hp, dt);
        if m.dying > 0.0 {
            if wilt(&mut m.dying, MINI_DEATH, PETALS_AT[2], dt) {
                let first = if m.friendly { 9 } else { 7 };
                drop_petals(&mut self.fx_pollen, &mut self.petal_rng, m.x, m.y, first);
            }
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
            let v = sinf(m.fly_t * spd / 3.0).clamp(-2.0, 2.0);
            let (tx, ty) = (pivot.0 + m.dir * spd * v * 4000.0 / 60.0, pivot.1);
            m.fly_t += dt;
            let k = (0.03 * 60.0 * dt).min(1.0);
            m.x += (tx - m.x) * k;
            m.y += (ty - m.y) * k;
            // move_cr: se inclina 15*sin(value) grados contra el sentido del vuelo (RotateTowards 8 grados por cuadro)
            let z = 15.0 * sinf(v) * -(if m.dir < 0.0 { -1.0 } else { 1.0 });
            m.rot = rotate_towards(m.rot, z, 8.0);
        }
        if !(m.active && !m.attacking) {
            m.rot = rotate_towards(m.rot, 0.0, 10.0); // en el vuelo inicial y al disparar vuelve a 0 (10 grados)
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
        self.mini.dying = MINI_DEATH;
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

/// Quaternion.RotateTowards en z (grados): avanza hacia `to` como mucho `max` grados.
fn rotate_towards(from: f32, to: f32, max: f32) -> f32 {
    let d = to - from;
    if d.abs() <= max { to } else { from + max * d.signum() }
}
