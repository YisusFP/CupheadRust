//! Ataques del cuerpo de la flor (FlowerLevelFlower.cs): laser, manos de maceta, ametralladora de semillas,
//! manos de enredadera y polen de la fase 2. Cada corrutina del original es un temporizador de `Timers`.
use super::anim_man_gen as am;
use super::consts::*;
use super::props_gen::*;
use super::sim::*;
use super::state::*;
use crate::levels::common::*;

/// Cuadros entre el callback de un ataque y el inicio del hesitate del siguiente (ver next_pattern).
const PATTERN_LAG: f32 = 2.0 / 60.0;

impl FlowerSim {
    /// FlowerLevel.nextPattern_cr: elige el patron, espera su titubeo y ataca.
    pub fn next_pattern(&mut self) {
        if !self.dir_on || self.dead {
            return;
        }
        let st = self.state();
        let group = st.patterns[0];
        #[cfg(test)]
        if let Some(k) = super::sync::next_attack() {
            // Golden Master: el patron que Steam ataco despues (patternIndex sorteado en AbstractLevelState)
            let want = match k {
                0 | 1 => Pattern::Laser,
                2 => Pattern::PodHands,
                _ => Pattern::GattlingGun,
            };
            let n = group.len();
            if let Some(j) = (0..n).map(|j| (self.pat_idx as usize + j) % n).find(|&j| group[j] == want) {
                self.pat_idx = j as u8;
            }
            super::sync::set_laser(if k < 2 { Some(k == 0) } else { None });
        }
        let p = group[self.pat_idx as usize % group.len()];
        self.pat_idx = ((self.pat_idx as usize + 1) % group.len()) as u8;
        let (id, hes) = match p {
            Pattern::Laser => (PAT_LASER, st.laser.hesitate_after_attack),
            Pattern::PodHands => (PAT_POD, st.pod_hands.hesitate_after_attack),
            Pattern::GattlingGun => (PAT_GAT, st.gattling_gun.hesitate_after_attack),
            _ => (0, 1.0),
        };
        // FlowerLevel: el callback del ataque pone attacking = false; el `while (attacking) yield return null` lo ve
        // un cuadro despues y flowerPattern_cr hace `yield return null` antes de NextPattern: el hesitate empieza
        // 2 cuadros despues del callback.
        let hes = hes + PATTERN_LAG;
        if id == 0 {
            self.timers.add(K_DIR, hes);
        } else {
            self.timers.add_arg(K_ATTACK, hes, id as i16);
        }
    }

    pub fn start_attack(&mut self, pat: u8) {
        if !self.dir_on || self.dead {
            return;
        }
        self.atk_active = true;
        let st = self.state();
        match pat {
            PAT_LASER => {
                let n = count(st.laser.attack_type);
                let c = nth(st.laser.attack_type, self.laser_idx as i32 % n).as_bytes()[0];
                self.laser_top = c == b'T';
                #[cfg(test)]
                if let Some(t) = super::sync::take_laser() {
                    self.laser_top = t; // Golden Master: currentLaserAttack sorteado en LevelInit
                }
                self.man.set_bool(if self.laser_top { am::P_TOPLASER } else { am::P_BOTTOMLASER }, true);
            }
            PAT_POD => {
                self.atk_count = 0;
                let n = count(st.pod_hands.attack_amount);
                if self.pod_target_idx as i32 >= n {
                    self.pod_target_idx = 0;
                }
                self.pod_target = nth(st.pod_hands.attack_amount, self.pod_target_idx as i32).parse().unwrap_or(2);
                let m = count(st.pod_hands.attacktype);
                self.atk_type = nth(st.pod_hands.attacktype, self.pod_idx as i32 % m).as_bytes()[0];
                #[cfg(test)]
                if let Some(n) = super::sync::pod_target() {
                    self.pod_target = n as i8; // Golden Master: aperturas de Steam
                }
                self.pod_started(st.pod_hands.attack_hold);
            }
            _ => {
                self.atk_type = b'G';
                self.man.set_bool(am::P_GATTLINGGUNATTACK, true);
            }
        }
    }

    /// El callback del ataque: el director elige el siguiente patron.
    pub fn attack_done(&mut self) {
        if !self.atk_active {
            return;
        }
        self.atk_active = false;
        self.next_pattern();
    }

    pub fn pod_started(&mut self, hold: f32) {
        self.man.set_bool(am::P_POTHANDSATTACK, true);
        self.timers.add(K_POD_HOLD, hold);
        self.atk_count += 1;
    }

    /// OnPotHandsComplete: termina la apertura; si se cumplio el numero de disparos acaba el ataque.
    pub fn pot_complete(&mut self) {
        if self.atk_count >= self.pod_target {
            self.atk_count = 0;
            self.pod_target_idx += 1;
            if self.pod_target_idx as i32 >= count(self.state().pod_hands.attack_amount) {
                self.pod_target_idx = 0;
            }
            self.man.set_trigger(am::P_ONATTACKCOMPLETE);
            self.attack_done();
        }
        self.man.set_bool(am::P_POTHANDSATTACK, false);
    }

    /// SpawnProjectile (evento del animator): segun `atk_type`; despues avanza el indice de proyectiles.
    pub fn spawn_projectile(&mut self) {
        #[cfg(test)]
        if self.atk_type != b'G' {
            if let Some(t) = super::sync::pod_type() {
                self.atk_type = t; // Golden Master: proyectil de Steam en esta apertura
            }
        }
        match self.atk_type {
            b'B' => self.spawn_boomerang(),
            b'S' => self.spawn_bullets(),
            b'R' => self.spawn_cloud(),
            _ => {
                self.gat_start();
            }
        }
        let st = self.state();
        let m = count(st.pod_hands.attacktype);
        self.pod_idx = ((self.pod_idx as i32 + 1) % m) as u8;
        self.atk_type = nth(st.pod_hands.attacktype, self.pod_idx as i32).as_bytes()[0];
    }

    // ---- ametralladora de semillas ----
    fn gat_start(&mut self) {
        self.timers.add_arg(K_GAT, self.state().gattling_gun.initial_seed_delay, 0);
    }

    pub fn gat_step(&mut self, i: i16) {
        let g = &self.state().gattling_gun;
        let s = g.seed_spawn_string[self.gat_idx as usize % g.seed_spawn_string.len()];
        let n = count(s) as i16;
        if i < n {
            for sub in nth(s, i as i32).split('-') {
                let b = sub.as_bytes();
                if b.is_empty() {
                    continue;
                }
                let x: i32 = sub[1..].parse().unwrap_or(0);
                self.spawn_seed(-600.0 + x as f32, b[0]);
            }
            self.timers.add_arg(K_GAT, g.falling_seed_delay, i + 1);
        } else if i == n {
            self.timers.add_arg(K_GAT, g.falling_seed_delay, i + 1);
        } else {
            self.gat_idx = ((self.gat_idx as usize + 1) % g.seed_spawn_string.len()) as u8;
            self.man.set_bool(am::P_GATTLINGGUNATTACK, false);
            self.attack_done();
        }
    }

    // ---- manos de enredadera (vineHands_cr; `lane` distingue los dos bucles que corren a la vez) ----
    pub fn vine_step(&mut self, lane: i16) {
        if self.dead {
            return;
        }
        let v = &self.state().vine_hands;
        let n = count(v.hand_attack_string);
        let tok = nth(v.hand_attack_string, self.vine_idx as i32 % n);
        let mut extra_delay = 0.0f32;
        if let Some(d) = tok.strip_prefix('D') {
            extra_delay = d.parse().unwrap_or(0.0);
        } else {
            let mut it = tok.split('-');
            let a: usize = it.next().and_then(|s| s.parse().ok()).unwrap_or(1);
            self.spawn_hand(a);
            if let Some(b) = it.next().and_then(|s| s.parse::<usize>().ok()) {
                self.vine_idx += 2;
                self.spawn_hand(b);
            } else {
                self.vine_idx += 1;
            }
        }
        if self.vine_idx as i32 >= n {
            self.vine_idx = 0;
        }
        let d = extra_delay + rand_range(&mut self.rng, v.attack_delay.0, v.attack_delay.1);
        self.timers.add_arg(K_VINE, d, lane);
    }

    fn spawn_hand(&mut self, pos: usize) {
        if pos == 0 || pos > 3 {
            return;
        }
        if let Some(h) = self.hands.iter_mut().find(|h| !h.alive) {
            *h = Hand { alive: true, x: VINE_X[pos - 1], stage: 0, t: 0.0 };
        }
    }

    // ---- polen de la fase 2 (pollenAttack_cr) ----
    pub fn pollen_arm(&mut self) {
        if self.dead || !self.phase2 {
            return;
        }
        let p = &self.state().pollen_spit;
        if self.pol_spawned {
            self.timers.add_arg(K_POLLEN, p.consecutive_attack_hold, 1);
        } else {
            self.timers.add_arg(K_POLLEN, p.pollen_comma_delay, 0);
        }
    }

    pub fn pollen_step(&mut self, branch: i16) {
        if branch == 1 {
            self.man.set_trigger(am::P_ONATTACKCHARGECOMPLETE);
            self.pollen_arm();
            return;
        }
        let p = &self.state().pollen_spit;
        let n = count(p.pollen_attack_count);
        let tok = nth(p.pollen_attack_count, self.pol_idx as i32 % n);
        if let Some(d) = tok.strip_prefix('D') {
            self.timers.add(K_POLLEN2, d.parse().unwrap_or(0.5));
        } else {
            self.pod_target = tok.parse().unwrap_or(1);
            self.pollen_finish();
        }
    }

    pub fn pollen_finish(&mut self) {
        #[cfg(test)]
        if let Some(w) = super::sync::first_spits() {
            // Golden Master: launchPollen hace attackCount++ y para cuando attackCount > attackCountTarget; el
            // primer episodio arrastra attackCount (y con un token D tambien el objetivo) de las manos de la fase 1.
            self.atk_count = self.pod_target + 1 - w as i8;
        }
        let n = count(self.state().pollen_spit.pollen_attack_count);
        self.pol_idx = ((self.pol_idx as i32 + 1) % n) as u8;
        self.pol_spawned = true;
        self.man.set_bool(am::P_ONPOLLENATTACK, true);
        self.pollen_arm();
    }

    pub fn launch_pollen(&mut self) {
        let p = &self.state().pollen_spit;
        let m = count(p.pollen_type);
        let pink = nth(p.pollen_type, self.pol_type as i32 % m).as_bytes()[0] != b'R';
        self.pol_type = ((self.pol_type as i32 + 1) % m) as u8;
        self.last_pollen = MAX_POLLEN as u8;
        if let Some(i) = self.pollen.iter().position(|q| !q.alive) {
            self.petal_delay[i] = 0.0;
            self.pollen[i] = Pollen {
                alive: true,
                pink,
                moving: false,
                x: POLLEN_SPAWN.0,
                y: POLLEN_SPAWN.1,
                y0: POLLEN_SPAWN.1,
                time: 0.7795515,
                pct: 0.0,
                age: 0.0,
            };
            self.last_pollen = i as u8;
        }
        self.atk_count += 1;
        if self.atk_count > self.pod_target {
            self.man.set_bool(am::P_ONPOLLENATTACK, false);
            self.atk_count = 1;
            self.pol_spawned = false;
        } else {
            self.pol_spawned = true;
        }
    }

    pub fn start_pollen_moving(&mut self) {
        let Some(q) = self.pollen.get_mut(self.last_pollen as usize) else { return };
        if q.alive && !q.moving {
            (q.x, q.y) = super::shots::pollen_anchor(0.125);
            q.y0 = q.y;
            q.moving = true;
        }
    }
}
