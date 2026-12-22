//! Fase 3: tres cabezas. Bolas de fuego que se parten en cuatro (`DragonLevelPotion`) y el lanzallamas del centro
//! (`blow_torch_cr`), que detiene las bolas mientras dura.
use super::*;
use crate::math::{cosf, sinf};

/// `HeadTopRoot` y `HeadBottomRoot` con el dragon en x = -350.
const HEAD_TOP: (f32, f32) = (-67.0, 121.0);
const HEAD_LOW: (f32, f32) = (-81.0, -186.0);
/// `Dragon_Potion_Bullet`: radio 50.85 a `explosionBulletScale` 0.6.
pub const SPIT_R: f32 = 30.5;
pub const N_BALLS: usize = 6;
pub const N_SPITS: usize = 20;
/// `SpawnPotion` dentro del clip de ataque y lo que le queda al clip.
const SPAWN_AT: f32 = 0.25;
const ATTACK_REST: f32 = 0.333;
/// Vuelta de `heads_idle` en cuadros, donde caen sus marcas `PotionAttack` y en que punto de la vuelta empieza la
/// fase (215844: `three_dragon_idle` f3899, ataques en f3942, f4060, f4182... ).
const IDLE_LOOP: f32 = 90.0;
const IDLE_PHASE: f32 = 29.0;

/// `T`/`B` + `A`/`C`: el cuadro de la vuelta en que esa cabeza puede atacar.
fn attack_mark(token: &str) -> u8 {
    match (token.starts_with('B'), token.ends_with('C')) {
        (false, true) => 12,
        (false, false) | (true, true) => 42,
        (true, false) => 72,
    }
}

/// Caja completa de la llamarada a `fireSize` 0.8 (`pose::torch_box`).
const TORCH_X: f32 = -76.75;
const TORCH_Y: f32 = 19.0;
const TORCH_LEN: f32 = 877.1;
const TORCH_WIDTH: f32 = 95.42;
/// Lo que dana cada llamarada (215844: del estallido al aviso siguiente).
const FIRE_SECS: f32 = 1.0;
/// Clips de la antorcha.
const WARN_ONE_START: f32 = 1.708;
const WARN_TWO_START: f32 = 0.667;
const FIRE_ONE_AT: f32 = 0.25;
const FIRE_TWO_AT: f32 = 0.083;
const TORCH_END: f32 = 1.458;

/// Una bola: `foe` es su vida y `body` su vuelo.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ball {
    pub body: Proj,
    pub foe: Minion,
}

impl Slot for Ball {
    fn is_free(&self) -> bool {
        !self.foe.alive
    }
}

#[repr(u8)]
#[derive(Clone, Copy, Default, PartialEq, Eq)]
pub enum TorchStep {
    #[default]
    Wait,
    One,
    Two,
    End,
}

/// Las listas de las cabezas y en que van.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct HeadsState {
    shots: Cue,
    counts: Cue,
    delays: Cue,
    /// Tiros que faltan de la tanda.
    left: u8,
    /// Segundos para soltar la bola que se esta preparando y para empezar la siguiente.
    pub windup: f32,
    pub wait: f32,
    /// La bola que se prepara sale de la cabeza de abajo.
    pub low: bool,
    /// Marca que espera la cabeza elegida (0 = todavia no hay cabeza).
    mark: u8,
    pub torch: TorchStep,
    pub torch_wait: f32,
    pub beam: Beam,
}

/// Aviso y duracion de cada llamarada (`n` = 1 o 2).
pub fn torch_spec(p: &props::Heads, n: u8) -> BeamSpec {
    // cada contador tarda un cuadro mas de 24 Hz
    let warn = if n == 1 {
        WARN_ONE_START + f32::from(p.warn_one + 1) / 24.0 + FIRE_ONE_AT
    } else {
        WARN_TWO_START + f32::from(p.warn_two + 1) / 24.0 + FIRE_TWO_AT
    };
    BeamSpec {
        ox: TORCH_X,
        oy: TORCH_Y,
        length: TORCH_LEN,
        width: TORCH_WIDTH,
        telegraph_secs: warn,
        active_secs: FIRE_SECS,
        phase_mask: 1 << HEADS_STAGE,
        anchor: BeamAnchor::Arena,
        ..BeamSpec::NONE
    }
}

impl GrimState {
    pub(super) fn enter_heads(&mut self, rng: &mut u32) {
        let Some(p) = self.props().heads else { return };
        let mut h = HeadsState {
            shots: Cue::start(p.shots, rng),
            counts: Cue::start(&[p.counts], rng),
            delays: Cue::start(&[p.torch_delays], rng),
            ..HeadsState::default()
        };
        h.left = h.counts.next_num(&[p.counts]) as u8;
        h.torch_wait = uwait(h.delays.next_num(&[p.torch_delays]));
        self.heads = h;
    }

    pub(super) fn step_heads(&mut self, player: (f32, f32), dt: f32) {
        let Some(p) = self.props().heads else { return };
        self.step_torch(&p, dt);
        let mut h = self.heads;
        if h.windup > 0.0 {
            h.windup -= dt;
            if h.windup <= 0.0 {
                self.spawn_ball(&p, if h.low { HEAD_LOW } else { HEAD_TOP }, player);
                h.wait = ATTACK_REST + p.repeat_delay;
                h.left = h.left.saturating_sub(1);
                if h.left == 0 {
                    h.left = h.counts.next_num(&[p.counts]) as u8;
                    h.wait += uwait(p.main_delay);
                }
            }
        } else if h.wait > 0.0 {
            h.wait -= dt;
        } else if h.torch == TorchStep::Wait {
            if h.mark == 0 {
                let token = h.shots.next(p.shots);
                (h.low, h.mark) = (token.starts_with('B'), attack_mark(token));
            }
            // la marca cayo en este cuadro de la vuelta de `heads_idle`
            let at = self.t * 60.0 + IDLE_PHASE - f32::from(h.mark);
            let since = at - crate::math::floorf(at / IDLE_LOOP) * IDLE_LOOP;
            if since < dt * 60.0 - 1e-3 {
                (h.windup, h.mark) = (SPAWN_AT, 0);
            }
        }
        self.heads = h;
    }

    fn step_torch(&mut self, p: &props::Heads, dt: f32) {
        let h = &mut self.heads;
        let boss = (self.x, self.y);
        match h.torch {
            TorchStep::Wait => {
                h.torch_wait -= dt;
                if h.torch_wait <= 0.0 && h.windup <= 0.0 {
                    h.torch = TorchStep::One;
                    h.beam = Beam::start(&torch_spec(p, 1), boss, boss);
                }
            }
            TorchStep::One => {
                h.beam.step(&torch_spec(p, 1), dt);
                if !h.beam.on {
                    h.torch = TorchStep::Two;
                    h.beam = Beam::start(&torch_spec(p, 2), boss, boss);
                }
            }
            TorchStep::Two => {
                h.beam.step(&torch_spec(p, 2), dt);
                if !h.beam.on {
                    (h.torch, h.torch_wait) = (TorchStep::End, TORCH_END);
                }
            }
            TorchStep::End => {
                h.torch_wait -= dt;
                if h.torch_wait <= 0.0 {
                    h.torch = TorchStep::Wait;
                    h.torch_wait = uwait(h.delays.next_num(&[p.torch_delays]));
                }
            }
        }
    }

    /// El aviso o la llama que hay ahora.
    pub(super) fn torch_pose(&self) -> Option<BeamPose> {
        let p = self.props().heads?;
        let n = match self.heads.torch {
            TorchStep::One => 1,
            TorchStep::Two => 2,
            _ => return None,
        };
        self.heads.beam.pose(&torch_spec(&p, n), (self.x, self.y))
    }

    /// El collider de la llamarada ahora mismo: crece al estallar y se retira al apagarse.
    pub(super) fn flame(&self) -> Option<(f32, f32, f32, f32)> {
        let p = self.props().heads?;
        let tail = |t: f32| (t < pose::TORCH_TAIL_SECS).then_some(pose::TORCH_TAIL);
        match self.heads.torch {
            TorchStep::One | TorchStep::Two => {
                let n = if self.heads.torch == TorchStep::One { 1 } else { 2 };
                let t = self.heads.beam.t - torch_spec(&p, n).telegraph_secs;
                if t >= 0.0 { Some(pose::torch_box(t)) } else { tail(self.heads.beam.t).filter(|_| n == 2) }
            }
            TorchStep::End => tail(TORCH_END - self.heads.torch_wait),
            TorchStep::Wait => None,
        }
    }

    /// `SpawnPotion`: apunta al jugador si esta a la derecha del dragon; si no, hacia arriba.
    pub(super) fn spawn_ball(&mut self, p: &props::Heads, from: (f32, f32), player: (f32, f32)) {
        let deg = if player.0 > self.x { angle_of(player.0 - from.0, player.1 - from.1) } else { 90.0 };
        let rad = deg * (core::f32::consts::PI / 180.0);
        let (vx, vy) = (cosf(rad) * p.ball_speed, sinf(rad) * p.ball_speed);
        let body = Proj { kind: 1, x: from.0, y: from.1, vx, vy, ttl: 8.0, ..Proj::default() };
        let foe = Minion { alive: true, x: from.0, y: from.1, hp: p.ball_hp, ..Minion::default() };
        self.balls.add(Ball { body, foe });
    }

    /// `handle_die_cr` de `Dragon_Potion_Both`: cuatro balas en cruz.
    pub(super) fn split_ball(&mut self, state: &mut GameState, i: usize) {
        let Some(p) = self.props().heads else { return };
        let (x, y) = (self.balls[i].body.x, self.balls[i].body.y);
        self.balls[i].foe.alive = false;
        for (ux, uy) in [(1.0, 0.0), (-1.0, 0.0), (0.0, 1.0), (0.0, -1.0)] {
            let (vx, vy) = (ux * p.spit_speed, uy * p.spit_speed);
            self.spits.add(Proj { kind: 1, x, y, vx, vy, r: SPIT_R, ttl: 4.0, ..Proj::default() });
        }
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
    }

    pub(super) fn step_balls(&mut self, player: (f32, f32), dt: f32) {
        let gone = |p: &Proj| p.ttl <= 0.0 || p.x.abs() > 780.0 || p.y.abs() > 480.0;
        for b in self.balls.active_mut().iter_mut().filter(|b| b.foe.alive) {
            b.foe.fly(&mut b.body, &Motion::Linear, player, 0.0, dt);
            b.foe.alive = !gone(&b.body);
        }
        for s in self.spits.active_mut().iter_mut().filter(|s| s.kind != 0) {
            s.step(&Motion::Linear, player, 0.0, dt);
            if gone(s) {
                s.kind = 0;
            }
        }
    }
}
