//! El pirata (`PirateLevelPirate`): silbato, pistola y sus balas; y el canon del barco (`cannon_cr`).
use super::defs::Cannon;
use super::fx;
use super::*;

pub(super) const N_BULLETS: usize = 8;
pub(super) const N_BALLS: usize = 4;

/// `Pirate` (603.9, -44.08) + collider (-97.8, 218.17) 195.2x237.0; `y` sin el balanceo.
pub(super) const PIRATE_BOX: (f32, f32, f32, f32) = (506.08, 174.09, 97.6, 118.5);
const GUN_ROOT: (f32, f32) = (253.9, 22.92);
const CANNON_ROOT: (f32, f32) = (205.0, -244.86);
const BALL_R: f32 = 42.0;
const BULLET_R: f32 = 15.0;
/// `Shoot` (cuadro 6 de `gun_shoot`); Steam 223312: animacion f281, disparo f297.
const SHOOT_AT: u16 = 17;
/// `FireCannon`: cuadro 35 de `boat_cannon` (24 fps).
const CANNON_AT: u16 = 88;
/// Eventos `Whistle` de `whistle_loop_1` (cuadro del clip de silbar) y `Whistle_Root` sin balanceo.
const WHISTLE_AT: [u16; 3] = [75, 88, 98];
const WHISTLE_ROOT: (f32, f32) = (393.9, 227.9);

/// Animaciones del pirata (`PirateView::pirate_clip`).
pub(super) const P_IDLE: u8 = 0;
pub(super) const P_LAUGH: u8 = 1;
pub(super) const P_GUN_START: u8 = 2;
pub(super) const P_GUN: u8 = 3;
pub(super) const P_SHOOT: u8 = 4;
pub(super) const P_GUN_END: u8 = 5;
pub(super) const P_WHISTLE: u8 = 6;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Gunner {
    pub clip: u8,
    pub clip_t: u16,
    /// Cuadros para que la pistola dispare (0 = no hay tiro en camino).
    shoot_in: u16,
    shot: u8,
    /// `OnGunEnd` espera a que acabe el disparo.
    ending: bool,
    /// Ondas que lanza el silbido en curso.
    whistles: u8,
    pub bullets: Pool<Proj, N_BULLETS>,
    /// Cuadros para el proximo canonazo (0 = canon parado) y su periodo.
    cannon_in: u16,
    cannon_every: u16,
    pub cannon_anim: u16,
    pub balls: Pool<Proj, N_BALLS>,
}

impl Gunner {
    pub fn new() -> Self {
        Gunner { clip: P_LAUGH, ..Gunner::default() }
    }

    fn play(&mut self, clip: u8) {
        (self.clip, self.clip_t) = (clip, 0);
    }

    pub fn whistle(&mut self, waves: u8) {
        (self.whistles, self.ending) = (waves, false);
        self.play(P_WHISTLE);
    }

    pub fn start_gun(&mut self, shot: u8) {
        (self.shot, self.ending) = (shot, false);
        self.play(P_GUN_START);
    }

    pub fn fire_gun(&mut self) {
        self.shoot_in = SHOOT_AT;
        self.play(P_SHOOT);
    }

    pub fn end_gun(&mut self) {
        self.ending = true;
    }

    fn step_clip(&mut self) {
        self.clip_t = self.clip_t.saturating_add(1);
        let (len, next) = match self.clip {
            P_LAUGH => (193, P_IDLE),
            P_GUN_START => (70, P_GUN),
            P_SHOOT => (25, P_GUN),
            // Steam 223312: el ultimo tiro termina su animacion (f502) y la pistola se guarda en f530
            P_GUN if self.ending => (2, P_GUN_END),
            P_GUN_END => (50, P_IDLE),
            // whistle_start, una vuelta de whistle_loop y whistle_end (Steam 223312: f701 a f851)
            P_WHISTLE => (150, P_IDLE),
            _ => return,
        };
        if self.clip_t >= len {
            self.ending &= next != P_GUN_END;
            self.play(next);
        }
    }

    /// `OnStateChange` del barco: corta todo y reinicia el canon con un retardo nuevo.
    pub fn restart_cannon(&mut self, cannon: Option<&Cannon>, rng: &mut u32) {
        self.cannon_anim = 0;
        self.cannon_every = cannon.map_or(0, |c| frames(rand_range(rng, c.delay.0, c.delay.1).max(1.0)));
        self.cannon_in = self.cannon_every;
    }

    pub fn stop_cannon(&mut self) {
        (self.cannon_in, self.cannon_every, self.cannon_anim) = (0, 0, 0);
    }
}

impl PirateState {
    /// `player` es el centro del collider del jugador (`AbstractPlayerController.center`).
    pub(super) fn step_gunner(&mut self, player: (f32, f32), dt: f32) {
        let bob = self.bob();
        let props = self.props();
        let gun = &props.states[self.dir.held as usize].gun;
        let cannon = props.states[self.dir.state as usize].cannon.as_ref();
        let g = &mut self.gunner;
        g.step_clip();
        let mut born = [None; 3];
        if g.clip == P_WHISTLE && WHISTLE_AT.iter().take(g.whistles as usize).any(|&at| at == g.clip_t) {
            born[0] = Some((fx::FX_WHISTLE, WHISTLE_ROOT.0, WHISTLE_ROOT.1 + bob));
        }
        for b in g.bullets.active_mut().iter_mut().filter(|b| b.kind != 0) {
            b.step(&Motion::Linear, player, 0.0, dt);
            if b.x < -700.0 || b.x > 700.0 || b.y < -420.0 || b.y > 420.0 {
                b.kind = 0;
            }
        }
        g.bullets.trim();
        if g.shoot_in > 0 {
            g.shoot_in -= 1;
            if g.shoot_in == 0 {
                let (x, y) = (GUN_ROOT.0, GUN_ROOT.1 + bob);
                let (ux, uy) = unit_to(x, y, player.0, player.1);
                let kind = if gun.shots[g.shot as usize % gun.shots.len()] == b'P' { 2 } else { 1 };
                g.shot = (g.shot + 1) % gun.shots.len() as u8;
                let (vx, vy) = (ux * gun.speed, uy * gun.speed);
                // `Variant` del animador: tres dibujos al azar
                let tag = (fx::scramble(self.frame, 3) % 3) as u8;
                g.bullets.add(Proj { kind, tag, x, y, vx, vy, r: BULLET_R, ttl: 8.0, ..Proj::default() });
                born[1] = Some((fx::FX_MUZZLE, x, y));
            }
        }
        for b in g.balls.active_mut().iter_mut().filter(|b| b.kind != 0) {
            b.step(&Motion::Linear, player, 0.0, dt);
            if b.x < -900.0 {
                b.kind = 0;
            }
        }
        g.balls.trim();
        if g.cannon_in > 0 {
            g.cannon_in -= 1;
            if g.cannon_in == 0 {
                g.cannon_in = g.cannon_every;
                g.cannon_anim = 1;
            }
        }
        if g.cannon_anim > 0 {
            g.cannon_anim += 1;
            if let Some(c) = cannon.filter(|_| g.cannon_anim == CANNON_AT + 2) {
                let (x, y) = (CANNON_ROOT.0, CANNON_ROOT.1 + bob + 2.0);
                g.balls.add(Proj { kind: 1, x, y, vx: -c.speed, r: BALL_R, ttl: 8.0, ..Proj::default() });
                born[2] = Some((fx::FX_CANNON_SMOKE, x + 50.0, y));
            }
            if g.cannon_anim > 113 {
                g.cannon_anim = 0;
            }
        }
        for (kind, x, y) in born.into_iter().flatten() {
            self.add_fx(kind, x, y);
        }
    }
}
