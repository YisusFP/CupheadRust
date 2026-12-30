//! Simulacion de Cagney Carnation (FlowerLevel*.cs): director de patrones, animator del cuerpo y objetos.
//! Los ataques y proyectiles viven en body.rs, shots.rs y plants.rs (impl de FlowerSim).
use super::anim_man_gen as am;
use super::props_gen::*;
use super::state::*;
use crate::animctl::Animator;
use crate::levels::common::*;
mod modes;
pub use self::modes::{max_hp, states, timeline_health};

pub const K_DIR: u8 = 1; // empieza el siguiente patron
pub const K_ATTACK: u8 = 2; // arg = patron (1 laser, 2 pod, 3 gattling)
pub const K_LASER_CHARGE: u8 = 3;
pub const K_LASER_HOLD: u8 = 4;
pub const K_POD_HOLD: u8 = 5;
pub const K_BOOM: u8 = 6; // arg = indice del boomerang
pub const K_BUL: u8 = 7; // arg = bala que se lanza
pub const K_GAT: u8 = 8; // arg = ficha de semillas
pub const K_VINE: u8 = 9;
pub const K_POLLEN: u8 = 10; // arg 0 espera de coma, 1 espera consecutiva
pub const K_POLLEN2: u8 = 11; // tras la ficha D
pub const K_INTRO: u8 = 12;

pub const PAT_LASER: u8 = 1;
pub const PAT_POD: u8 = 2;
pub const PAT_GAT: u8 = 3;

#[derive(Clone, Copy)]
pub struct FlowerSim {
    pub rng: u32,
    pub timers: Timers,
    pub hp: f32,
    pub st: usize,
    pub man: Animator,
    pub vine: Animator,
    pub twinkle: Animator,
    pub plats: [Plat; 3],
    pub dir_on: bool,
    pub phase2: bool,
    pub dead: bool,
    pub pat_idx: u8,
    /// Level.Mode (DIFF_EASY/NORMAL/HARD): elige la tabla de LevelProperties.Flower.GetMode.
    pub mode: u8,
    pub atk_active: bool,
    pub last_state: u8,
    pub blink_left: i8,
    pub laser_idx: u8,
    pub laser_top: bool,
    pub pod_idx: u8,
    pub pod_target_idx: u8,
    pub pod_target: i8,
    pub atk_count: i8,
    pub atk_type: u8,
    pub gat_idx: u8,
    pub vine_idx: u8,
    pub pol_idx: u8,
    pub pol_type: u8,
    pub pol_spawned: bool,
    pub mini_alive: bool,
    /// hit_pause.rs: Animator del cuerpo (con su enredadera y su brillo) apagado por una super
    pub held: u8,
    pub intro_done: bool,
    pub shake: f32,
    pub px: f32,
    pub py: f32,
    pub feet_y: f32,
    pub last_pollen: u8,
    pub fx_pollen: PollenFx,
    pub petal_rng: u32,
    pub petal_delay: [f32; MAX_POLLEN],
    pub seeds: [Seed; MAX_SEEDS],
    pub booms: [Boom; MAX_BOOM],
    pub buls: [Bul; MAX_BUL],
    pub puffs: [Puff; MAX_PUFF],
    /// Effect.randomMirrorY del soplo (solo visual: no toca el azar del jefe)
    pub puff_flip: u32,
    pub clouds: [Cloud; MAX_CLOUD],
    pub pollen: [Pollen; MAX_POLLEN],
    pub mbuls: [MBul; MAX_MBUL],
    pub venus: [Venus; MAX_VENUS],
    pub chomps: [Chomp; MAX_CHOMP],
    pub mini: Mini,
    pub hands: [Hand; MAX_HANDS],
    pub sprouts: [Sprout; MAX_SPROUT],
    /// eventos de audio del cuadro (bits EV_* de anim_man_gen) y de plantas
    pub ev: u64,
    pub sfx: u32,
}

impl FlowerSim {
    pub fn new(seed: u32) -> Self {
        Self::new_mode(seed, crate::types::DIFF_NORMAL)
    }

    pub fn new_mode(seed: u32, mode: u8) -> Self {
        let mut s = FlowerSim {
            mode,
            rng: seed | 1,
            timers: Timers::new(),
            hp: max_hp(mode),
            st: 0,
            man: Animator::new(&am::TABLE),
            vine: Animator::new(&am::TABLE_L1),
            twinkle: Animator::new(&am::TABLE_L2),
            plats: super::plats::init(),
            dir_on: false,
            phase2: false,
            dead: false,
            pat_idx: 0,
            atk_active: false,
            last_state: am::S_INTRO_START,
            blink_left: 3,
            laser_idx: 0,
            laser_top: false,
            pod_idx: 0,
            pod_target_idx: 0,
            pod_target: 0,
            atk_count: 0,
            atk_type: b'S',
            gat_idx: 0,
            vine_idx: 0,
            pol_idx: 0,
            pol_type: 0,
            pol_spawned: false,
            mini_alive: false,
            held: 0,
            intro_done: false,
            shake: 0.0,
            px: 0.0,
            py: 0.0,
            feet_y: 0.0,
            last_pollen: MAX_POLLEN as u8,
            fx_pollen: PollenFx::default(),
            petal_rng: seed ^ 0x219dc42b,
            petal_delay: [0.0; MAX_POLLEN],
            seeds: [SEED0; MAX_SEEDS],
            booms: [BOOM0; MAX_BOOM],
            buls: [BUL0; MAX_BUL],
            puffs: [PUFF0; MAX_PUFF],
            puff_flip: 0x9e37_79b9,
            clouds: [CLOUD0; MAX_CLOUD],
            pollen: [POLLEN0; MAX_POLLEN],
            mbuls: [MBUL0; MAX_MBUL],
            venus: [VENUS0; MAX_VENUS],
            chomps: [CHOMP0; MAX_CHOMP],
            mini: Mini::empty(),
            hands: [HAND0; MAX_HANDS],
            sprouts: [SPROUT0; MAX_SPROUT],
            ev: 0,
            sfx: 0,
        };
        // Unity: Has Exit Time < 1 en Idle (bucle) solo sale al cruzar n + exitTime (PotHandsStart 0.65,
        // GattlingGunStart 0.61): si la orden llega despues del punto espera la vuelta siguiente.
        s.man.exit_cross = true;
        s.init_indices();
        s.pat_idx = rand_int(&mut s.rng, 0, states(mode)[0].patterns[0].len() as i32) as u8;
        s
    }

    pub fn state(&self) -> &'static State {
        &states(self.mode)[self.st]
    }

    /// FlowerLevelFlower.LevelInit: indices iniciales al azar para las rotaciones de cada ataque.
    fn init_indices(&mut self) {
        let st = self.state();
        self.laser_idx = rand_int(&mut self.rng, 0, count(st.laser.attack_type)) as u8;
        self.gat_idx = rand_int(&mut self.rng, 0, st.gattling_gun.seed_spawn_string.len() as i32) as u8;
        self.vine_idx = rand_int(&mut self.rng, 0, count(st.vine_hands.hand_attack_string)) as u8;
        self.pol_idx = rand_int(&mut self.rng, 0, count(st.pollen_spit.pollen_attack_count)) as u8;
        self.pol_type = rand_int(&mut self.rng, 0, count(st.pollen_spit.pollen_type)) as u8;
        // find_s_cr: el primer proyectil de manos debe ser de balas ('S')
        let n = count(st.pod_hands.attacktype);
        for _ in 0..64 {
            if nth(st.pod_hands.attacktype, self.pod_idx as i32).as_bytes()[0] == b'S' {
                break;
            }
            self.pod_idx = rand_int(&mut self.rng, 0, n) as u8;
        }
        self.atk_type = b'S';
        self.pod_target_idx = rand_int(&mut self.rng, 0, count(st.pod_hands.attack_amount)) as u8;
    }

    /// Cuadros de la intro: Level.OnIntroEvent dispara OnIntroEnded.
    pub fn intro_event(&mut self) {
        self.man.set_trigger(am::P_ONINTROENDED);
        self.intro_done = true;
    }

    /// OnLevelStart: flowerPattern_cr espera 1 s.
    pub fn start_fight(&mut self) {
        self.dir_on = true;
        self.timers.add(K_DIR, 1.0);
    }

    /// Durante las tarjetas de intro solo corre el animator (el director aun no empieza).
    pub fn step_intro(&mut self, dt: f32, landed: i8) {
        super::plats::step(&mut self.plats, landed, dt);
        self.ev = self.man.step(&am::TABLE, dt);
        // las capas del Animator corren desde que carga la escena (la fase de Main_Vine Off decide cuanto tarda
        // en salir la enredadera de la fase 2)
        self.vine.step(&am::TABLE_L1, dt);
        self.twinkle.step(&am::TABLE_L2, dt);
    }

    pub fn step(&mut self, dt: f32, px: f32, py: f32, feet_y: f32, landed: i8) {
        self.ev = 0;
        self.sfx = 0;
        self.px = px;
        self.py = py;
        self.feet_y = feet_y;
        super::plats::step(&mut self.plats, landed, dt);
        if self.dead {
            self.man.step(&am::TABLE, dt);
            self.vine.step(&am::TABLE_L1, dt);
            self.twinkle.step(&am::TABLE_L2, dt);
            self.step_shots(dt);
            self.step_plants(dt);
            return;
        }
        let (mut e0, mut e1) = (0, 0);
        if !crate::levels::hit_pause::step(&mut self.held) {
            e0 = self.man.step(&am::TABLE, dt);
            e1 = self.vine.step(&am::TABLE_L1, dt);
            self.twinkle.step(&am::TABLE_L2, dt);
        }
        self.ev = e0 | e1;
        self.on_events(e0, e1);
        self.track_state();
        while let Some((k, a)) = self.timers.pop(dt) {
            self.on_timer(k, a);
        }
        self.step_shots(dt);
        self.step_plants(dt);
        self.check_state_change();
    }

    fn track_state(&mut self) {
        let s = self.man.state;
        if s != self.last_state {
            if s == am::S_TOPLASERATTACKPAUSE || s == am::S_BOTTOMLASERATTACKPAUSE {
                // El segundo de anticHold acaba justo en el cambio de vuelta del clip (60 cuadros): si llega un cuadro
                // tarde espera otra vuelta (67). Con el Delta real de Steam entra a tiempo en 18 de 26 laseres.
                let early = 1.0 / 60.0;
                #[cfg(test)] // En el replay, cada laser carga lo que cargo en su traza.
                let early = if super::sync::late_laser() { 0.0 } else { early };
                self.timers.add(K_LASER_CHARGE, self.state().laser.antic_hold - early);
            }
            if s == am::S_BLINK {
                // Idle -> Blink tiene m_TransitionOffset 0.19393907: el parpadeo entra ya empezado y dura 15 cuadros,
                // no 18 (animator_level_flower_man.controller; en las trazas de Steam los 59 parpadeos duran 15).
                self.man.t += 0.19393907 * am::TABLE.states[s as usize].len;
            }
            self.last_state = s;
        }
    }

    fn on_events(&mut self, e0: u64, e1: u64) {
        let ev = |m: u64, id: u8| m & (1 << id) != 0;
        if ev(e0, am::EV_ONIDLEEND) && self.man.state == am::S_IDLE {
            self.blink_left -= 1;
            if self.blink_left <= 0 {
                self.man.set_trigger(am::P_ONBLINK);
                // OnIdleEnd() cuenta 0..=max (max en 2..5) => 3, 4 o 5 loops hasta el siguiente parpadeo.
                self.blink_left = rand_int(&mut self.rng, 2, 5) as i8 + 1;
            }
        }
        if ev(e0, am::EV_ONHOLDCOMPLETE) {
            self.timers.add(K_LASER_HOLD, self.state().laser.attack_hold);
        }
        if ev(e0, am::EV_ONLASERCOMPLETE) {
            self.laser_idx = (self.laser_idx + 1) % count(self.state().laser.attack_type) as u8;
            self.attack_done();
        }
        if ev(e0, am::EV_ONPOTHANDSSTARTED) {
            self.pod_started(self.state().pod_hands.attack_delay);
        }
        if ev(e0, am::EV_SPAWNPROJECTILE) {
            self.spawn_projectile();
        }
        if ev(e0, am::EV_SPAWNMAINVINE) {
            self.vine.set_trigger(am::P_SPAWNMAINVINE);
            self.shake = 8.0;
        }
        // FlowerLevelFlower: StartVineHandsAttack (evento de la transicion) y MainVineSpawned (evento de la
        // enredadera) arrancan cada uno su propio vineHands_cr: en la fase 2 corren DOS bucles de manos a la vez
        // (Steam 221244/221420: manos separadas 54-114 cuadros con attackDelay minimo de 3.9 s).
        if ev(e0, am::EV_STARTVINEHANDSATTACK) {
            self.timers.add_arg(K_VINE, 0.0, 1);
        }
        if ev(e0 | e1, am::EV_MAINVINESPAWNED) {
            self.pol_spawned = false;
            self.atk_count = 1;
            self.timers.add_arg(K_VINE, 0.0, 0);
            self.pollen_arm();
        }
        if ev(e0, am::EV_LAUNCHPOLLEN) {
            self.launch_pollen();
        }
        if ev(e0, am::EV_POLLENSHOTEND) {
            self.start_pollen_moving();
        }
    }

    fn on_timer(&mut self, k: u8, a: i16) {
        match k {
            K_DIR => self.next_pattern(),
            K_ATTACK => self.start_attack(a as u8),
            K_LASER_CHARGE => self.man.set_trigger(am::P_ONATTACKCHARGECOMPLETE),
            K_LASER_HOLD => {
                self.man.set_bool(if self.laser_top { am::P_TOPLASER } else { am::P_BOTTOMLASER }, false);
            }
            K_POD_HOLD => self.man.set_trigger(am::P_ONATTACKCHARGECOMPLETE),
            K_BOOM => self.boom_go(a as usize),
            K_BUL => self.bullet_step(a),
            K_GAT => self.gat_step(a),
            K_VINE => self.vine_step(a),
            K_POLLEN => self.pollen_step(a),
            K_POLLEN2 => self.pollen_finish(),
            _ => {}
        }
    }

    /// Cambio de estado por vida (LevelProperties.Timeline): reinicia indices y entra a la fase 2.
    fn check_state_change(&mut self) {
        let tab = states(self.mode);
        let frac = self.hp / timeline_health(self.mode);
        let mut next = self.st;
        while next + 1 < tab.len() && frac < tab[next + 1].health_trigger {
            next += 1;
        }
        if next == self.st {
            return;
        }
        self.st = next;
        let plen = tab[next].patterns[0].len();
        self.pat_idx = if plen == 0 { 0 } else { rand_int(&mut self.rng, 0, plen as i32) as u8 };
        // Simple no tiene PhaseTwo en su linea de tiempo (FlowerLevel.OnStateChanged: WinInstantly).
        if tab[next].name == States::PhaseTwo {
            #[cfg(test)]
            if let Some(i) = super::sync::pollen_start(tab[next].pollen_spit.pollen_attack_count, self.pol_idx) {
                self.pol_idx = i; // Golden Master: pollenAttackCount sorteado en LevelInit
            }
            self.phase2 = true;
            self.dir_on = false;
            self.timers.cancel(K_DIR);
            self.timers.cancel(K_ATTACK);
            self.man.set_trigger(am::P_PHASETWOTRANSITION);
        }
    }
}

pub fn count(s: &str) -> i32 {
    s.split(',').count() as i32
}

pub fn nth(s: &'static str, i: i32) -> &'static str {
    s.split(',').nth(i as usize).unwrap_or("")
}
