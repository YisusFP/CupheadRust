//! CircusPlatformingLevelHotdog: baila desde que el jugador sube a las plataformas (StartHotdog) y lanza hot dogs.
use super::*;

const X: f32 = 26627.0;
const Y: f32 = 834.0;
const HP: f32 = 135.0;
/// HotdogStartTrigger (BoxCollider2D trigger): centro y semiejes.
const TRIGGER: (f32, f32, f32, f32) = (19814.0, 504.931_76, 89.17, 924.172);
/// projectilesSpawnPoints: ocho alturas por lado.
const LEFT_X: f32 = 26607.0;
const RIGHT_X: f32 = 26742.0;
const POINTS_Y: [f32; 8] = [885.0, 844.0, 807.0, 766.0, 725.0, 678.0, 647.0, 618.0];
const SPAWN: [u8; 26] = [0, 1, 3, 6, 7, 5, 0, 4, 2, 6, 1, 5, 3, 0, 7, 2, 4, 0, 5, 2, 6, 0, 3, 7, 1, 6];
/// condimentPatternString: 0 ketchup, 1 mostaza, 2 pepinillo.
const CONDIMENT: [u8; 7] = [2, 1, 0, 1, 0, 2, 1];
/// sidePatternString: true = 'R'.
const SIDE: [bool; 8] = [false, true, false, false, true, false, true, true];
const SHOT_DELAY: [u8; 15] = [3, 4, 5, 3, 4, 6, 3, 5, 3, 3, 4, 5, 3, 6, 4];
const SHOT_SPEED: f32 = 705.0;
/// Clip Dance (1 s): m_Offset y m_Size del BoxCollider2D, tangentes planas; claves en segundos.
const DANCE_X: [(f32, f32); 5] =
    [(0.0, 1.219_574), (0.25, 26.541_168), (0.5, 14.440_033), (0.75, 20.030_03), (0.958_333, 12.071_014)];
const DANCE_Y: [(f32, f32); 5] =
    [(0.0, -114.417_39), (0.25, -74.240_265), (0.5, -125.752_686), (0.75, -79.642_76), (0.958_333, -110.683_81)];
const DANCE_H: [(f32, f32); 5] =
    [(0.0, 452.388_12), (0.25, 537.002_6), (0.5, 433.232_54), (0.75, 524.662), (0.958_333, 468.082_34)];
const EV_SHOOT: [f32; 2] = [0.25, 0.75];
/// DeathAnimationEnd.
const DEATH_END: f32 = 2.333_33;

pub const H_WAIT: u8 = 0;
pub const H_DANCE: u8 = 1;
pub const H_DEATH: u8 = 2;
pub const H_GONE: u8 = 3;

#[derive(Clone, Copy)]
pub struct Hotdog {
    pub hp: f32,
    pub t: f32,
    pub anim: u8,
    /// StartHotdog ya se uso.
    triggered: bool,
    spawn: u8,
    condiment: u8,
    side: u8,
    delay: u8,
    left: u8,
}

pub fn init(rng: &mut u32) -> Hotdog {
    let mut pick = |n: usize| util::rnd_int(rng, 0, n as i32) as u8;
    let (spawn, condiment, side) = (pick(SPAWN.len()), pick(CONDIMENT.len()), pick(SIDE.len()));
    let delay = pick(SHOT_DELAY.len());
    let left = SHOT_DELAY[delay as usize];
    Hotdog { hp: HP, t: 0.0, anim: H_WAIT, triggered: false, spawn, condiment, side, delay, left }
}

fn curve(k: &[(f32, f32); 5], t: f32) -> f32 {
    let Some(i) = k.iter().position(|e| e.0 > t) else { return k[4].1 };
    let (a, b) = (k[i.max(1) - 1], k[i.max(1)]);
    let u = (t - a.0) / (b.0 - a.0);
    a.1 + (b.1 - a.1) * u * u * (3.0 - 2.0 * u)
}

impl Hotdog {
    pub fn pos(&self) -> (f32, f32) {
        (X, Y)
    }
    pub fn body(&self) -> Option<(f32, f32, f32, f32)> {
        if self.hp <= 0.0 {
            return None;
        }
        if self.anim == H_WAIT {
            return Some((X + 1.219_574, Y - 111.295_62, 115.0, 223.072_3));
        }
        let t = self.t;
        Some((X + curve(&DANCE_X, t), Y + curve(&DANCE_Y, t), 100.0, curve(&DANCE_H, t) * 0.5))
    }
}

pub fn gone(h: &mut Hotdog) {
    h.hp = 0.0;
    h.anim = H_GONE;
}

/// Die(): el trigger Death solo sale de Dance; si aun no baila, muere al empezar a bailar.
pub fn die(h: &mut Hotdog, sfx: &mut u32) {
    if h.anim == H_DANCE {
        h.anim = H_DEATH;
        h.t = 0.0;
        *sfx |= SFX_HOTDOG_DEATH;
    }
}

/// StartHotdog.OnTriggerEnter2D: ProjectilesCanHit = true -> animator.Play("Dance").
pub fn trigger(state: &mut GameState) {
    if game_ref(state).en.hotdog.triggered {
        return;
    }
    let (cy, hw, hh) = player_combat_box(state);
    if util::box_box(TRIGGER.0, TRIGGER.1, TRIGGER.2, TRIGGER.3, state.x, cy, hw, hh) {
        let h = &mut game(state).en.hotdog;
        h.triggered = true;
        if h.anim == H_WAIT {
            h.anim = H_DANCE;
            h.t = -1.0 / 60.0; // el Animator de este cuadro lo deja en 0
            if h.hp <= 0.0 {
                die(h, &mut 0);
            }
        }
    }
}

pub fn update(en: &mut Enemies, dt: f32) {
    let h = &mut en.hotdog;
    match h.anim {
        H_DANCE => {
            let t0 = h.t;
            h.t += dt;
            if t0 < 0.0 {
                h.t = 0.0;
                en.sfx |= SFX_HOTDOG_DANCE;
                return;
            }
            if EV_SHOOT.iter().any(|&e| crossed(t0, h.t, e)) {
                shoot(en);
            }
            let h = &mut en.hotdog;
            if h.t >= 1.0 - EPS {
                h.t = (h.t - 1.0).max(0.0);
                en.sfx |= SFX_HOTDOG_DANCE;
            }
        }
        H_DEATH => {
            h.t += dt;
            if h.t >= DEATH_END {
                h.anim = H_GONE;
            }
        }
        _ => {}
    }
}

/// ShootProjectile (dos veces por baile): dispara cuando se agota shotDelayPattern.
fn shoot(en: &mut Enemies) {
    let h = &mut en.hotdog;
    h.left -= 1;
    if h.left > 0 {
        return;
    }
    h.delay = (h.delay + 1) % SHOT_DELAY.len() as u8;
    h.left = SHOT_DELAY[h.delay as usize];
    let right = SIDE[h.side as usize];
    let k = SPAWN[h.spawn as usize] as usize;
    // el primer punto de la izquierda esta 1 px mas a la derecha
    let x = if right { RIGHT_X } else { LEFT_X + if k == 0 { 1.0 } else { 0.0 } };
    let var = CONDIMENT[h.condiment as usize] | u8::from(right) << 4;
    h.spawn = (h.spawn + 1) % SPAWN.len() as u8;
    h.condiment = (h.condiment + 1) % CONDIMENT.len() as u8;
    h.side = (h.side + 1) % SIDE.len() as u8;
    shots::spawn(&mut en.shots, shots::K_HOTDOG, var, false, (x, POINTS_Y[k]), (-SHOT_SPEED, 0.0));
    en.sfx |= SFX_HOTDOG_SHOOT;
}
