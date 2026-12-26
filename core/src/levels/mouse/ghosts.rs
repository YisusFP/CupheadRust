//! `MouseLevelGhostMouse` y `manageGhostMice_cr`: dos (o cuatro en Expert) ratones fantasma que disparan por turnos.
use super::*;

pub const MAX_GHOSTS: usize = 4;
/// `x` de cada uno en la escena; la altura es 231 +- 35 al azar en cada aparicion (3948: 198.9; 4950: 258.5).
const TWO: [f32; 2] = [-300.0, 300.0];
const FOUR: [f32; 4] = [-490.0, -220.0, 220.0, 490.0];
const HOME_Y: f32 = 231.0;
const HOME_SPREAD: f32 = 35.0;
/// Collider respecto al transform, mirando como el de la derecha: (dx, dy, semiancho, semialto).
pub const BOX: (f32, f32, f32, f32) = (15.0, 14.4, 64.0, 125.6);
/// Entre fantasma y fantasma al salir (0.1 s).
const STAGGER: u16 = 6;
const INTRO: u16 = 65;
/// `Idle_A` 30 e `Idle_B` 10: un ataque solo sale al acabar `Idle_A`.
pub const IDLE_A: u16 = 30;
pub const IDLE: u16 = 40;
/// `Attack_Start` 12.5, vueltas de `Loop` de 20 hasta `attackAnticipation` (0.5 s) y `Fire` 25, que suelta la bola en el 5.
pub const ATTACK_START: u16 = 13;
pub const ATTACK_LOOP: u16 = 40;
const ATTACK_BALL: u16 = ATTACK_START + ATTACK_LOOP + 5;
const ATTACK_END: u16 = ATTACK_START + ATTACK_LOOP + 25;
const DYING: u16 = 82;
const FLASH: u8 = 6;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum GhostStage {
    #[default]
    Unspawned,
    Intro,
    Idle,
    Attack,
    Dying,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ghost {
    pub stage: GhostStage,
    pub t: u16,
    /// Cuadros que faltan para salir.
    wait: u16,
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    /// Giro al morir (grados, entero de -16 a 15).
    pub angle: f32,
    pub pink: bool,
    /// Cuadros que le quedan al destello del golpe (`HitFlash`).
    pub flash: u8,
    queued: bool,
}

impl Ghost {
    pub fn hittable(&self) -> bool {
        self.wait == 0 && matches!(self.stage, GhostStage::Intro | GhostStage::Idle | GhostStage::Attack)
    }

    /// Ya salio de la cabeza del gato.
    pub fn visible(&self) -> bool {
        self.stage != GhostStage::Unspawned && self.wait == 0
    }

    pub fn damage(&mut self, dmg: f32, rng: &mut u32) {
        self.hp -= dmg;
        self.flash = FLASH;
        // el C# compara con `<` estricto
        if self.hp < 0.0 {
            self.die(rng);
        }
    }

    fn die(&mut self, rng: &mut u32) {
        (self.stage, self.t, self.queued) = (GhostStage::Dying, 0, false);
        self.angle = rand_int(rng, -16, 16) as f32;
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Ghosts {
    pub list: [Ghost; MAX_GHOSTS],
    order: [u8; MAX_GHOSTS],
    next: u8,
    managing: bool,
    wait: u16,
    /// Disparos desde el ultimo rosa.
    shots: u8,
}

fn count(p: &Props) -> usize {
    if p.four_mice { 4 } else { 2 }
}

fn home(p: &Props, i: usize) -> f32 {
    if p.four_mice { FOUR[i] } else { TWO[i % 2] }
}

fn shuffle(order: &mut [u8], rng: &mut u32) {
    for i in (1..order.len()).rev() {
        order.swap(i, rand_int(rng, 0, i as i32 + 1) as usize);
    }
}

impl Ghosts {
    pub fn new() -> Self {
        Ghosts {
            list: [Ghost::default(); MAX_GHOSTS],
            order: [0, 1, 2, 3],
            next: 0,
            managing: false,
            wait: 0,
            shots: 0,
        }
    }

    /// K.O. del gato: `Die` a los que esten fuera.
    pub fn die(&mut self, rng: &mut u32) {
        for g in self.list.iter_mut() {
            if g.hittable() {
                g.die(rng);
            } else if g.wait > 0 {
                *g = Ghost::default();
            }
        }
    }

    pub fn any_unspawned(&self, p: &Props) -> bool {
        self.list[..count(p)].iter().any(|g| g.stage == GhostStage::Unspawned)
    }

    /// `spawnGhostMice_cr`: salen en orden al azar los que no esten.
    pub fn spawn(&mut self, p: &Props, rng: &mut u32) {
        let n = count(p);
        let mut order = [0, 1, 2, 3];
        shuffle(&mut order[..n], rng);
        let mut wait = 0;
        for &i in &order[..n] {
            let g = &mut self.list[i as usize];
            if g.stage != GhostStage::Unspawned {
                continue;
            }
            let y = HOME_Y + rand_range(rng, -HOME_SPREAD, HOME_SPREAD);
            let x = home(p, i as usize);
            *g = Ghost { stage: GhostStage::Intro, wait, x, y, hp: p.ghost_hp, ..Ghost::default() };
            wait += STAGGER;
        }
    }

    fn fire(&self, p: &Props, i: usize, shots: &mut Pool<Proj, N_SHOTS>, player_x: f32) {
        let g = &self.list[i];
        let (x, y) = (g.x + 7.0 * g.x.signum(), g.y - 30.0);
        let (dx, dy) = (player_x - x, FLOOR - y);
        let len = sqrtf(dx * dx + dy * dy).max(1.0);
        let (vx, vy) = (dx / len * p.ghost_ball, dy / len * p.ghost_ball);
        let (kind, r) = if g.pink { (2, 40.0) } else { (1, 30.0) };
        shots.add(Proj { kind, tag: shots::GHOST_BALL, x, y, vx, vy, r, ..Proj::default() });
    }

    fn step_one(&mut self, p: &Props, i: usize, shots: &mut Pool<Proj, N_SHOTS>, player_x: f32) {
        let home = home(p, i);
        let g = &mut self.list[i];
        if g.wait > 0 {
            g.wait -= 1;
            return;
        }
        g.t = g.t.saturating_add(1);
        g.flash = g.flash.saturating_sub(1);
        match g.stage {
            GhostStage::Unspawned => {}
            GhostStage::Intro => {
                let k = g.t as f32 / INTRO as f32;
                g.x = in_out_sine(home * 0.125 + 150.0 * home.signum(), home, k);
                if g.t >= INTRO {
                    (g.stage, g.t) = (GhostStage::Idle, 0);
                }
            }
            GhostStage::Idle => {
                // el ataque pedido sale al acabar la vuelta del reposo
                if g.queued && g.t % IDLE == IDLE_A {
                    (g.stage, g.t, g.queued) = (GhostStage::Attack, 0, false);
                }
            }
            GhostStage::Attack => {
                if g.t == ATTACK_BALL {
                    self.fire(p, i, shots, player_x);
                } else if g.t >= ATTACK_END {
                    (g.stage, g.t) = (GhostStage::Idle, IDLE_A); // sigue `Idle_B`
                }
            }
            GhostStage::Dying => {
                if g.t >= DYING {
                    *g = Ghost::default();
                }
            }
        }
    }

    /// `manageGhostMice_cr`: de uno en uno y en orden al azar, mientras quede alguno.
    fn manage(&mut self, p: &Props, rng: &mut u32) {
        let n = count(p);
        let list = &self.list[..n];
        let some = |stages: &[GhostStage]| list.iter().any(|g| stages.contains(&g.stage));
        if !self.managing {
            // espera a que salga el ultimo
            self.managing = some(&[GhostStage::Idle]) && !some(&[GhostStage::Intro]);
            (self.next, self.wait, self.shots) = (0, 0, 0);
            return;
        }
        if list.iter().any(|g| g.queued) || some(&[GhostStage::Attack]) {
            return;
        }
        if self.wait > 0 {
            self.wait -= 1;
            return;
        }
        if self.next as usize >= n {
            self.next = 0;
        }
        if self.next == 0 {
            self.managing = some(&[GhostStage::Intro, GhostStage::Idle]);
            shuffle(&mut self.order[..n], rng);
        }
        let g = &mut self.list[self.order[self.next as usize] as usize % n];
        self.next += 1;
        if g.stage == GhostStage::Idle {
            self.shots = (self.shots + 1) % p.pink_every;
            (g.pink, g.queued) = (self.shots == 0, true);
            self.wait = frames(rand_range(rng, p.ghost_delay.0, p.ghost_delay.1));
        }
    }

    /// Tras el K.O. solo acaban de deshacerse.
    pub fn step_dying(&mut self) {
        for g in self.list.iter_mut().filter(|g| g.stage == GhostStage::Dying) {
            g.t += 1;
            g.flash = g.flash.saturating_sub(1);
            if g.t >= DYING {
                *g = Ghost::default();
            }
        }
    }

    pub fn step(&mut self, p: &Props, shots: &mut Pool<Proj, N_SHOTS>, player_x: f32, rng: &mut u32) {
        for i in 0..count(p) {
            self.step_one(p, i, shots, player_x);
        }
        self.manage(p, rng);
    }
}
