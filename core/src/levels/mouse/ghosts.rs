//! `MouseLevelGhostMouse` y `manageGhostMice_cr`: dos (o cuatro en Expert) ratones fantasma que disparan por turnos.
use super::*;

pub const MAX_GHOSTS: usize = 4;
/// Posiciones de la escena (f3944: -300,198.9 y 300,196.1; las de cuatro a 231).
const TWO: [(f32, f32); 2] = [(-300.0, 198.9), (300.0, 196.1)];
const FOUR: [(f32, f32); 4] = [(-490.0, 231.0), (-220.0, 231.0), (220.0, 231.0), (490.0, 231.0)];
/// Collider respecto al transform, mirando como el de la derecha: (dx, dy, semiancho, semialto).
pub const BOX: (f32, f32, f32, f32) = (15.0, 14.4, 64.0, 125.6);
/// Entre fantasma y fantasma al salir (0.1 s).
const STAGGER: u16 = 6;
const INTRO: u16 = 65;
const IDLE_CLIP: u16 = 30;
/// `Attack_Start` 12.5, vueltas de `Loop` de 20 hasta `attackAnticipation`, `Fire` en el 5 de 25 y `Idle_B` 10.
const ATTACK_START: u16 = 13;
const ATTACK_LOOP: u16 = 20;
const DYING: u16 = 82;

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
    from_y: f32,
    pub hp: f32,
    pub pink: bool,
    queued: bool,
}

impl Ghost {
    pub fn hittable(&self) -> bool {
        self.wait == 0 && matches!(self.stage, GhostStage::Intro | GhostStage::Idle | GhostStage::Attack)
    }

    pub fn damage(&mut self, dmg: f32) {
        self.hp -= dmg;
        if self.hp <= 0.0 {
            (self.stage, self.t, self.queued) = (GhostStage::Dying, 0, false);
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Ghosts {
    pub list: [Ghost; MAX_GHOSTS],
    order: [u8; MAX_GHOSTS],
    next: u8,
    wait: u16,
    /// Disparos hasta el rosa.
    to_pink: u8,
}

fn count(p: &Props) -> usize {
    if p.four_mice { 4 } else { 2 }
}

fn home(p: &Props, i: usize) -> (f32, f32) {
    if p.four_mice { FOUR[i] } else { TWO[i % 2] }
}

fn shuffle(order: &mut [u8], rng: &mut u32) {
    for i in (1..order.len()).rev() {
        order.swap(i, rand_int(rng, 0, i as i32 + 1) as usize);
    }
}

impl Ghosts {
    pub fn new() -> Self {
        Ghosts { list: [Ghost::default(); MAX_GHOSTS], order: [0, 1, 2, 3], next: 0, wait: 0, to_pink: 0 }
    }

    pub fn clear(&mut self) {
        *self = Ghosts::new();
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
            let (x, y) = home(p, i as usize);
            let from_y = y + rand_range(rng, -35.0, 35.0);
            let stage = GhostStage::Intro;
            *g = Ghost { stage, t: 0, wait, x, y: from_y, from_y, hp: p.ghost_hp, pink: false, queued: false };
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
        let (bx, by) = home(p, i);
        let loop_end = ATTACK_START + frames(0.5).div_ceil(ATTACK_LOOP) * ATTACK_LOOP;
        let g = &mut self.list[i];
        if g.wait > 0 {
            g.wait -= 1;
            return;
        }
        g.t = g.t.saturating_add(1);
        match g.stage {
            GhostStage::Unspawned => {}
            GhostStage::Intro => {
                let k = g.t as f32 / INTRO as f32;
                let start_x = bx * 0.125 + 150.0 * bx.signum();
                (g.x, g.y) = (in_out_sine(start_x, bx, k), in_out_sine(g.from_y, by, k));
                if g.t >= INTRO {
                    (g.stage, g.t) = (GhostStage::Idle, 0);
                }
            }
            GhostStage::Idle => {
                // el ataque pedido sale al acabar la vuelta del reposo
                if g.queued && g.t.is_multiple_of(IDLE_CLIP) {
                    (g.stage, g.t, g.queued) = (GhostStage::Attack, 0, false);
                }
            }
            GhostStage::Attack => {
                if g.t == loop_end + 5 {
                    self.fire(p, i, shots, player_x);
                } else if g.t >= loop_end + 35 {
                    (g.stage, g.t) = (GhostStage::Idle, 0);
                }
            }
            GhostStage::Dying => {
                if g.t >= DYING {
                    *g = Ghost::default();
                }
            }
        }
    }

    fn manage(&mut self, p: &Props, rng: &mut u32) {
        let n = count(p);
        let list = &self.list[..n];
        if list.iter().any(|g| g.stage == GhostStage::Intro) || list.iter().any(|g| g.queued) {
            return;
        }
        if list.iter().any(|g| g.stage == GhostStage::Attack) {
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
            shuffle(&mut self.order[..n], rng);
        }
        let i = self.order[self.next as usize] as usize % n;
        self.next += 1;
        if self.list[i].stage != GhostStage::Idle {
            return;
        }
        if self.to_pink == 0 {
            self.to_pink = rand_int(rng, p.pink_range.0, p.pink_range.1 + 1) as u8;
        }
        self.to_pink -= 1;
        self.list[i].pink = self.to_pink == 0;
        self.list[i].queued = true;
        self.wait = frames(rand_range(rng, p.ghost_delay.0, p.ghost_delay.1));
    }

    pub fn step(&mut self, p: &Props, shots: &mut Pool<Proj, N_SHOTS>, player_x: f32, rng: &mut u32) {
        for i in 0..count(p) {
            self.step_one(p, i, shots, player_x);
        }
        self.manage(p, rng);
    }
}
