//! Fase 3: tres cabezas. Bolas de fuego que se parten en cuatro (`DragonLevelPotion`) y el lanzallamas del centro
//! (`blow_torch_cr`), que detiene las bolas mientras dura. Todo va al compas de la vuelta de las cabezas.
use super::anim::FRAME;
use super::*;
use crate::math::{cosf, sinf};

/// `HeadTopRoot` y `HeadBottomRoot` con el dragon en x = -350.
const HEAD_TOP: (f32, f32) = (-67.0, 121.0);
const HEAD_LOW: (f32, f32) = (-81.0, -186.0);
/// La boca de cada clip de ataque (`attack_clip`): los de disparar hacia abajo son los pares.
fn spit_root(clip: u8) -> (f32, f32) {
    if clip.is_multiple_of(2) { HEAD_LOW } else { HEAD_TOP }
}
/// `Dragon_Potion_Bullet`: radio 50.85 a `explosionBulletScale` 0.6.
pub const SPIT_R: f32 = 30.5;
pub const N_BALLS: usize = 6;
pub const N_SPITS: usize = 20;
/// `SpawnPotion` dentro del clip de ataque y lo que le queda al clip.
const SPAWN_AT: f32 = 0.25;
const ATTACK_REST: f32 = 0.333;
/// `SpawnPotion` crea tambien la saliva (`fireorb_spittle`).
const SPIT_FX_SECS: f32 = 17.0 * FRAME;
/// `fireorb_explode`.
pub const POP_SECS: f32 = 8.0 * FRAME;
/// Vuelta de `heads_idle` (y su cuadro suelto) en cuadros de 60 Hz. La fase empieza justo con una vuelta.
const IDLE_LOOP: f32 = 90.0;
/// Fin del clip dentro de la vuelta: ahi arranca el lanzallamas.
const TORCH_MARK: f32 = 87.5;

/// Que cabeza dispara y hacia donde, en el orden de sus clips: `c` arriba, `c` abajo, `a` arriba, `a` abajo.
/// Ojo: el `A` de las listas mueve la cabeza de los clips `c`, y al reves (`potion_cr`).
fn attack_clip(token: &str) -> u8 {
    1 + u8::from(token.starts_with('B')) + 2 * u8::from(token.ends_with('C'))
}

/// Cuadro de la vuelta en que esa cabeza puede atacar: sus eventos `PotionAttack` (cuadros 5, 17, 17 y 28 del clip).
fn attack_mark(clip: u8) -> f32 {
    [42.5, 70.0, 12.5, 42.5][clip as usize - 1]
}

/// `Torch`: medidas de la llamarada completa a `fireSize` 0.8 (`pose::torch_box`).
const FIRE_ONE_AT: f32 = 6.0 * FRAME;
const FIRE_TWO_AT: f32 = 2.0 * FRAME;

/// Una bola: `foe` es su vida y `body` su vuelo.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Ball {
    pub body: Proj,
    pub foe: Minion,
    /// Segundos que le quedan a la explosion; ya no choca con nadie.
    pub pop: f32,
}

impl Slot for Ball {
    fn is_free(&self) -> bool {
        !self.foe.alive && self.pop <= 0.0
    }
}

/// Clips de la cabeza de en medio (`blow_torch_cr`). El orden es el de los clips en `render_grim_boss.h`.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum TorchStep {
    #[default]
    Wait,
    WarnOneIn,
    WarnOne,
    FireOneIn,
    FireOne,
    WarnTwoIn,
    WarnTwo,
    FireTwoIn,
    FireTwo,
    End,
}

impl TorchStep {
    /// Cuadros de 24 Hz que dura. Las esperas cuentan eventos (`Torch1Counter`...): uno por cuadro, y se van en el que
    /// llega al tope.
    fn frames(self, p: &props::Heads) -> u8 {
        let burn = 36 - (p.warn_one + p.warn_two); // `AttackFrames`
        match self {
            TorchStep::Wait => 0,
            TorchStep::WarnOneIn => 41,
            TorchStep::WarnOne => p.warn_one + 1,
            TorchStep::FireOneIn => 28,
            TorchStep::FireOne => burn.div_ceil(2) + 1,
            TorchStep::WarnTwoIn => 16,
            TorchStep::WarnTwo => p.warn_two + 1,
            TorchStep::FireTwoIn => 24,
            TorchStep::FireTwo => burn / 2 + 1,
            TorchStep::End => 35,
        }
    }

    fn next(self) -> Self {
        match self {
            TorchStep::Wait => TorchStep::WarnOneIn,
            TorchStep::WarnOneIn => TorchStep::WarnOne,
            TorchStep::WarnOne => TorchStep::FireOneIn,
            TorchStep::FireOneIn => TorchStep::FireOne,
            TorchStep::FireOne => TorchStep::WarnTwoIn,
            TorchStep::WarnTwoIn => TorchStep::WarnTwo,
            TorchStep::WarnTwo => TorchStep::FireTwoIn,
            TorchStep::FireTwoIn => TorchStep::FireTwo,
            TorchStep::FireTwo => TorchStep::End,
            TorchStep::End => TorchStep::Wait,
        }
    }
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
    /// Cabeza elegida que espera su marca (`attack_clip`; 0 = todavia no hay).
    picked: u8,
    /// Ultimo clip de ataque y cuanto hace que empezo.
    pub shot: u8,
    pub shot_t: f32,
    pub torch: TorchStep,
    pub torch_t: f32,
    /// Segundos para el siguiente lanzallamas; vencida, espera el fin de la vuelta.
    pub torch_wait: f32,
}

/// `now` acaba de pasar por `mark` (cuadros de la vuelta de las cabezas).
/// Usa cambio de vuelta con floorf para que marcas enteras (como B:A = 70.0) no se salten por redondeo f32.
fn crossed(now: f32, mark: f32, dt: f32) -> bool {
    let lap = |t: f32| crate::math::floorf((t * 60.0 - mark) / IDLE_LOOP);
    lap(now) > lap(now - dt)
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
        // `blow_torch_cr` empieza con `Three_Intro`, antes de que las cabezas se muevan
        h.torch_wait = uwait(h.delays.next_num(&[p.torch_delays])) - (exit::HEADS_AT - exit::FOLD);
        self.heads = h;
    }

    pub(super) fn step_heads(&mut self, player: (f32, f32), dt: f32) {
        let Some(p) = self.props().heads else { return };
        self.step_torch(&p, dt);
        let mut h = self.heads;
        h.shot_t += dt;
        if h.windup > 0.0 {
            h.windup -= dt;
            if h.windup <= 0.0 {
                self.spawn_ball(&p, spit_root(h.shot), player);
                h.wait = ATTACK_REST + p.repeat_delay;
                h.left = h.left.saturating_sub(1);
                if h.left == 0 {
                    h.left = h.counts.next_num(&[p.counts]) as u8;
                    h.wait += uwait(p.main_delay);
                }
            }
        } else if h.wait > 0.0 {
            h.wait -= dt;
        } else {
            // `torch` solo impide elegir otra cabeza; la que ya espera su marca ataca igual
            if h.picked == 0 && h.torch == TorchStep::Wait && h.torch_wait > 0.0 {
                h.picked = attack_clip(h.shots.next(p.shots));
            }
            if h.picked != 0 && crossed(self.t, attack_mark(h.picked), dt) {
                (h.shot, h.shot_t, h.windup, h.picked) = (h.picked, 0.0, SPAWN_AT, 0);
            }
        }
        self.heads = h;
    }

    fn step_torch(&mut self, p: &props::Heads, dt: f32) {
        let h = &mut self.heads;
        if h.torch == TorchStep::Wait {
            h.torch_wait -= dt;
            if h.torch_wait <= 0.0 && crossed(self.t, TORCH_MARK, dt) {
                (h.torch, h.torch_t) = (TorchStep::WarnOneIn, 0.0);
            }
            return;
        }
        h.torch_t += dt;
        let secs = f32::from(h.torch.frames(p)) * FRAME;
        if h.torch_t >= secs - 1e-4 {
            (h.torch, h.torch_t) = (h.torch.next(), h.torch_t - secs);
            if h.torch == TorchStep::Wait {
                h.torch_wait = uwait(h.delays.next_num(&[p.torch_delays]));
            }
        }
    }

    /// `TorchOn`: segundos desde `ActivateTorch` (true) o desde `DeactivateTorch` (false).
    pub(super) fn torch_clock(&self) -> Option<(bool, f32)> {
        let p = self.props().heads?;
        let (h, secs) = (&self.heads, |s: TorchStep| f32::from(s.frames(&p)) * FRAME);
        match h.torch {
            TorchStep::FireOneIn if h.torch_t >= FIRE_ONE_AT => Some((true, h.torch_t - FIRE_ONE_AT)),
            TorchStep::FireOne => Some((true, h.torch_t + secs(TorchStep::FireOneIn) - FIRE_ONE_AT)),
            TorchStep::FireTwoIn if h.torch_t >= FIRE_TWO_AT => Some((true, h.torch_t - FIRE_TWO_AT)),
            TorchStep::FireTwo => Some((true, h.torch_t + secs(TorchStep::FireTwoIn) - FIRE_TWO_AT)),
            TorchStep::WarnTwoIn | TorchStep::End => Some((false, h.torch_t)),
            _ => None,
        }
    }

    /// El collider de la llamarada ahora mismo: crece al estallar y se retira al apagarse.
    pub(super) fn flame(&self) -> Option<(f32, f32, f32, f32)> {
        match self.torch_clock()? {
            (true, t) => Some(pose::torch_box(t)),
            (false, t) => (t < pose::TORCH_TAIL_SECS).then_some(pose::TORCH_TAIL),
        }
    }

    /// Saliva en la boca que acaba de disparar: donde y hace cuanto.
    pub(super) fn spittle(&self) -> Option<(f32, f32, f32)> {
        let t = self.heads.shot_t - SPAWN_AT;
        let (x, y) = spit_root(self.heads.shot);
        (self.heads.shot != 0 && (0.0..SPIT_FX_SECS).contains(&t)).then_some((x, y, t))
    }

    /// `SpawnPotion`: apunta al jugador si esta a la derecha del dragon; si no, hacia arriba.
    pub(super) fn spawn_ball(&mut self, p: &props::Heads, from: (f32, f32), player: (f32, f32)) {
        let deg = if player.0 > self.x { angle_of(player.0 - from.0, player.1 - from.1) } else { 90.0 };
        let rad = deg * (core::f32::consts::PI / 180.0);
        let (vx, vy) = (cosf(rad) * p.ball_speed, sinf(rad) * p.ball_speed);
        let body = Proj { kind: 1, x: from.0, y: from.1, vx, vy, ttl: 8.0, ..Proj::default() };
        let foe = Minion { alive: true, x: from.0, y: from.1, hp: p.ball_hp, ..Minion::default() };
        self.balls.add(Ball { body, foe, pop: 0.0 });
    }

    /// `handle_die_cr` de `Dragon_Potion_Both`: cuatro balas en cruz.
    pub(super) fn split_ball(&mut self, i: usize) {
        let Some(p) = self.props().heads else { return };
        let (x, y) = (self.balls[i].body.x, self.balls[i].body.y);
        (self.balls[i].foe.alive, self.balls[i].pop) = (false, POP_SECS);
        for (ux, uy) in [(1.0, 0.0), (-1.0, 0.0), (0.0, 1.0), (0.0, -1.0)] {
            let (vx, vy) = (ux * p.spit_speed, uy * p.spit_speed);
            self.spits.add(Proj { kind: 1, x, y, vx, vy, r: SPIT_R, ttl: 4.0, ..Proj::default() });
        }
    }

    pub(super) fn step_balls(&mut self, player: (f32, f32), dt: f32) {
        let gone = |p: &Proj| p.ttl <= 0.0 || p.x.abs() > 780.0 || p.y.abs() > 480.0;
        for b in self.balls.active_mut() {
            b.pop = (b.pop - dt).max(0.0);
        }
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
