//! Proyectiles de la flor: boomerang, balas de semilla, nube bomba, polen y balas de la mini flor.
use super::anim_man_gen as am;
use super::consts::*;
use super::sim::*;
use super::state::*;
use crate::levels::common::*;
use crate::math::*;

// Unity spit_projectile: claves locales a 24 Hz y tangentes en unidades/s.
pub(super) fn pollen_anchor(t: f32) -> (f32, f32) {
    const K: [(f32, f32, f32, f32); 4] = [
        (-73., 286., -1392., -96.), (-131., 282., -1416., -108.),
        (-191., 277., -1548., -216.), (-260., 264., -1656., -312.),
    ];
    let frame = (t * 24.).clamp(0., 3.);
    let i = (frame as usize).min(2);
    let u = frame - i as f32;
    let (a,b) = (K[i],K[i+1]);
    let curve = |x,y,m,n| x + (y-x)*u*u*(3.-2.*u)
        + (m*(1.-u)-n*u)*u*(1.-u)/24.;
    (FLOWER_POS.0 + curve(a.0,b.0,a.2,b.2), FLOWER_POS.1 + curve(a.1,b.1,a.3,b.3))
}

fn absf(v: f32) -> f32 {
    if v < 0.0 { -v } else { v }
}

pub const BULLET_BOX: (f32, f32, f32, f32) = (6.9, -6.3, 72.5, 24.9);
pub const BOOM_BOX: (f32, f32) = (180.0, 100.0);
pub const POLLEN_R: f32 = 25.267721;
pub const MBUL_BOX: (f32, f32) = (34.82017, 27.6);
// Die se dispara en el ultimo fotograma, antes del fin del clip.
pub const CLOUD_EXPLODE_LEN: f32 = 11.0 / 24.0;

/// Flower_Mini_Flower_Bullet.prefab: transform.up = -targetDirection.
pub fn mini_bullet_obb(b: &MBul) -> (f32, f32, f32) {
    let (c, s) = if b.dx == 0.0 && b.dy == 0.0 { (1.0, 0.0) } else { (-b.dy, b.dx) };
    (b.x - 0.9985657 * c - 0.1 * s, b.y - 0.9985657 * s + 0.1 * c, atan2f(s, c))
}
/// Flower_Bullet_Poof (anim_level_flower_man_projectiles_acorn_poof): OnDieAnimationComplete a los 0.4167 s.
pub const BULLET_POOF_LEN: f32 = 0.41666666;
/// Flower_Puff (anim_level_flower_man_projectiles_acorn_puff): el Effect se quita en su evento de 0.4167 s.
pub const PUFF_LEN: f32 = 0.41666666;
/// PuffRoot dentro de Flower_Bullet_Seed.prefab
const PUFF_ROOT: (f32, f32) = (29.800003, -10.8);

/// Giro de la bellota en Unity: LookAt2D(jugador) y Rotate(180): `right` apunta lejos del jugador.
pub fn bullet_rot(b: &Bul) -> f32 {
    atan2f(b.dy, b.dx) + core::f32::consts::PI
}

/// Collider de la bellota (BoxCollider2D offset/size de BULLET_BOX girado con `bullet_rot`): centro y giro.
pub fn bullet_obb(b: &Bul) -> (f32, f32, f32) {
    let (ox, oy, _, _) = BULLET_BOX;
    let a = bullet_rot(b);
    let (sn, cs) = (sinf(a), cosf(a));
    (b.x + ox * cs - oy * sn, b.y + ox * sn + oy * cs, a)
}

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
            // OnBulletSeedStart: ya nace girada hacia el jugador (LookAt2D + 180)
            let (dx, dy) = norm(self.px - x, self.feet_y - y);
            if let Some(b) = self.buls.iter_mut().find(|b| !b.alive) {
                *b = Bul { alive: true, launched: false, x, y, dx, dy, t: 0.0, spin_t: 0.0, dead_t: 0.0 };
            }
        }
        self.timers.add_arg(K_BUL, self.state().bullets.delay_next_shot, 0);
    }

    /// Lanza una de las balas que aun no salieron (al azar), apuntada al jugador.
    pub fn bullet_step(&mut self, j: i16) {
        let waiting = self.buls.iter().filter(|b| b.alive && !b.launched).count() as i32;
        if waiting > 0 {
            let mut k = rand_int(&mut self.rng, 0, waiting);
            let mut puff_at: Option<(f32, f32)> = None;
            for b in self.buls.iter_mut().filter(|b| b.alive && !b.launched) {
                if k == 0 {
                    let (dx, dy) = norm(self.px - b.x, self.feet_y - b.y);
                    b.dx = dx;
                    b.dy = dy;
                    b.launched = true;
                    let a = bullet_rot(b);
                    let (sn, cs) = (sinf(a), cosf(a));
                    puff_at =
                        Some((b.x + PUFF_ROOT.0 * cs - PUFF_ROOT.1 * sn, b.y + PUFF_ROOT.0 * sn + PUFF_ROOT.1 * cs));
                    break;
                }
                k -= 1;
            }
            if let Some((x, y)) = puff_at {
                self.spawn_puff(x, y);
            }
        }
        let n = self.state().bullets.number_of_projectiles as i16;
        if j + 1 < n {
            self.timers.add_arg(K_BUL, self.state().bullets.delay_next_shot, j + 1);
        } else {
            self.pot_complete();
        }
    }

    /// spawn_effect_cr: Flower_Puff en PuffRoot, LookAt2D(jugador), espejo Y al azar (Effect.randomMirrorY).
    fn spawn_puff(&mut self, x: f32, y: f32) {
        self.puff_flip = self.puff_flip.wrapping_mul(1_664_525).wrapping_add(1_013_904_223);
        let flip_y = self.puff_flip >> 31 != 0;
        let ang = atan2f(self.feet_y - y, self.px - x);
        if let Some(p) = self.puffs.iter_mut().find(|p| !p.alive) {
            *p = Puff { alive: true, flip_y, x, y, ang, t: 0.0 };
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
        for b in self.buls.iter_mut().filter(|b| b.alive && !b.launched && b.dead_t <= 0.0) {
            b.spin_t += dt;
        }
        for b in self.buls.iter_mut().filter(|b| b.alive && b.dead_t > 0.0) {
            b.dead_t += dt;
            if b.dead_t >= BULLET_POOF_LEN {
                b.alive = false;
            }
        }
        for b in self.buls.iter_mut().filter(|b| b.alive && b.launched && b.dead_t <= 0.0) {
            if b.t < bl.acceleration {
                b.t += dt;
            }
            let sp = bl.speed_min_max.0 + (bl.speed_min_max.1 - bl.speed_min_max.0) * b.t;
            b.x += b.dx * sp * dt;
            b.y += b.dy * sp * dt;
            // OnCollisionGround -> Die: el collider girado toca Level_Ground; se queda quieta con Flower_Bullet_Poof
            let (_, cy, a) = bullet_obb(b);
            let low = cy - (absf(sinf(a)) * BULLET_BOX.2 + absf(cosf(a)) * BULLET_BOX.3) * 0.5;
            if low <= GROUND_Y {
                b.dead_t = 0.0001;
                self.sfx |= SFXF_BULLET_POOF;
            } else if b.x < LEFT - 100.0 || b.y > CEILING_Y + 100.0 || b.x > RIGHT + 300.0 {
                b.alive = false;
            }
        }
        for p in self.puffs.iter_mut().filter(|p| p.alive) {
            p.t += dt;
            if p.t >= PUFF_LEN {
                p.alive = false;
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
            } else if c.t == 0.0 {
                c.x = c.tx;
                c.y = c.ty;
                c.t = 1e-6;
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
        let fx = &mut self.fx_pollen;
        fx.remaining = (fx.remaining - dt).max(0.);
        for petal in &mut fx.petals {
            if petal.variant != 0 {
                let (life, speed) = FALLERS[petal.variant as usize];
                petal.age += dt;
                petal.y -= speed * dt;
                if petal.age >= life { petal.variant = 0; }
            }
        }
        for (i,p) in self.pollen.iter_mut().enumerate().filter(|(_,p)| p.alive) {
            p.age += dt;
            if p.moving {
                p.x -= ps.pollen_speed as f32 * dt;
                p.y = p.y0 + sinf(p.time * 6.0) * (ps.pollen_up_down_strength * p.pct);
                p.pct = (p.pct + dt * 2.0).min(1.0);
                if p.x < LEFT - 100.0 {
                    p.alive = false;
                }
            } else if self.man.state == am::S_POLLENATTACKEND {
                (p.x,p.y) = pollen_anchor(self.man.t);
            }
            self.petal_delay[i] -= dt;
            if p.alive && self.petal_delay[i] <= 0. {
                self.petal_delay[i] = crate::levels::rand::rand_range(&mut self.petal_rng, 0.2, 1.0);
                if let Some(slot) = fx.petals.iter_mut().find(|a| a.variant == 0) {
                    let side = crate::levels::rand::rand_int(&mut self.petal_rng, 0, 2) as u32;
                    *slot = Petal { x:p.x, y:p.y, age:0., variant:1+side+2*p.pink as u32 };
                }
            }
            p.time += dt;
        }
        let ep = &st.enemy_plants;
        for b in self.mbuls.iter_mut().filter(|b| b.alive) {
            b.age += dt;
            let sp = ep.mini_flower_projectile_speed as f32;
            b.x += b.dx * sp * dt;
            b.y += b.dy * sp * dt;
            if b.x < LEFT - 200.0 || b.x > RIGHT + 300.0 || b.y > CEILING_Y + 200.0 || b.y <= GROUND_Y {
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

/// `Petal::variant`: vida y velocidad de caida. 1 a 4 son del polen; 5 y 6, las hojas de la venus y el chomper; de 7 a 10,
/// los petalos A y B de la mini flor roja y de la azul. Se apagan de opacos a nada en toda su vida (`fade_cr`).
const FALLERS: [(f32, f32); 11] = [
    (0.0, 0.0), (3.5, 100.0), (3.5, 100.0), (3.5, 100.0), (3.5, 100.0), (0.8, 125.0), (1.0, 100.0), (0.8, 100.0),
    (1.0, 100.0), (0.8, 100.0), (1.0, 100.0),
];

/// `SpawnPetals` de las plantas: la A en su sitio y la B 50 px mas abajo.
pub fn drop_petals(fx: &mut PollenFx, rng: &mut u32, x: f32, y: f32, first: u32) {
    let y = y + crate::levels::rand::rand_int(rng, -10, 10) as f32;
    for (variant, y) in [(first, y), (first + 1, y - 50.0)] {
        if let Some(slot) = fx.petals.iter_mut().find(|a| a.variant == 0) {
            *slot = Petal { x, y, age: 0.0, variant };
        }
    }
}

pub const SFXF_EXPLODE: u32 = 1;
/// FlowerLevelSeedBullet.DeathAudio: "flower_bullet_seed_poof" al chocar con el suelo; es el mismo clip que la
/// ranura 24 de flower_sfx_table.h (sfx_flower_bullet_seed_poof), asi que comparte el bit.
pub const SFXF_BULLET_POOF: u32 = SFXF_EXPLODE;

#[test]
fn pollen_follows_spit_curve_and_releases_at_last_key() {
    assert_eq!(POLLEN_SPAWN, (341.,85.));
    for (i,xy) in [(285.,78.),(227.,74.),(167.,69.),(98.,56.)].into_iter().enumerate() {
        assert_eq!(pollen_anchor(i as f32/24.),xy);
    }
    let mut sim = FlowerSim::new(42);
    sim.launch_pollen();
    sim.step_shots(1./60.);
    assert_eq!(sim.fx_pollen.petals[0].x,341.);
    sim.start_pollen_moving();
    assert_eq!((sim.pollen[0].x,sim.pollen[0].y0),(98.,56.));
}
