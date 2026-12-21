//! Estado y simulacion de un nivel `LevelSpec`: linea de tiempo de disparadores, proyectiles, plataformas y vida
//! del jefe. Es un valor `Copy` sin punteros que vive en `GameState.level_data`; con todos los bytes en cero es
//! un estado valido que no hace nada hasta que `init` lo arma.
use super::super::boss::{BossLife, DamageOutcome};
use super::super::pattern::{DeckMode, PatternDeck};
use super::super::platform::MovingPlatform;
use super::super::pool::{Pool, Slot};
use super::spec::{EmitterKind, LevelSpec, TriggerSpec};
use super::{CULL_MARGIN, MAX_CUSTOM_PLATS, MAX_PROJS, MAX_TRIGGERS, PLAT_SAG_SPEED, PROJ_TTL, RAIN_LANES};
use crate::math::{cosf, sinf, sqrtf, wrap_degrees};
use crate::types::*;

/// Proyectil del jefe. `kind`: 0 = casilla libre, 1 = normal, 2 = rosa (se parrea).
#[derive(Clone, Copy, Default, Debug)]
pub struct CustomProj {
    pub kind: u8,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub r: f32,
    pub ttl: f32,
}

impl Slot for CustomProj {
    fn is_free(&self) -> bool {
        self.kind == 0
    }
}

/// Todo lo que el nivel guarda en `GameState.level_data`. El patron de otros niveles: copiar fuera, simular y
/// escribir de vuelta, porque la simulacion necesita `&mut GameState` a la vez.
/// Con todos los bytes en cero es un estado valido (nada dispara hasta llamar a `init`).
#[derive(Clone, Copy)]
pub struct CustomState {
    pub spec: LevelSpec,
    pub life: BossLife,
    pub deck: PatternDeck,
    pub projs: Pool<CustomProj, MAX_PROJS>,
    pub plats: [MovingPlatform; MAX_CUSTOM_PLATS],
    /// La plataforma `i` va hacia su punto final (si no, hacia el inicial).
    pub(super) to_end: [bool; MAX_CUSTOM_PLATS],
    pub(super) next_fire: [f32; MAX_TRIGGERS],
    pub(super) spiral: [f32; MAX_TRIGGERS],
    /// Tiempo local de la fase actual.
    pub phase_t: f32,
    /// Pausa invulnerable que queda tras un cambio de fase.
    pub transition: f32,
    /// Tiempo total de pelea.
    pub time: f32,
    /// Proyectiles disparados en total (para pruebas y depuracion).
    pub fired: u32,
    pub(super) rng: u32,
    /// Plataforma donde esta parado el jugador (-1 ninguna).
    pub ride: i8,
}

/// Vector unitario de (`ax`, `ay`) a (`bx`, `by`); hacia abajo si coinciden.
fn unit_to(ax: f32, ay: f32, bx: f32, by: f32) -> (f32, f32) {
    let (dx, dy) = (bx - ax, by - ay);
    let len = sqrtf(dx * dx + dy * dy);
    if len < 1.0 { (0.0, -1.0) } else { (dx / len, dy / len) }
}

/// Gira (`ux`, `uy`) `deg` grados contra reloj.
fn rotate(ux: f32, uy: f32, deg: f32) -> (f32, f32) {
    let rad = deg * (core::f32::consts::PI / 180.0);
    let (s, c) = (sinf(rad), cosf(rad));
    (ux * c - uy * s, ux * s + uy * c)
}

impl CustomState {
    pub fn new(spec: &LevelSpec) -> Self {
        let spec = spec.sanitized();
        let b = &spec.boss;
        let mut plats = [MovingPlatform::new(0.0, 0.0, 0.0); MAX_CUSTOM_PLATS];
        for (p, s) in plats.iter_mut().zip(spec.plats.iter()).take(spec.n_plats as usize) {
            *p = MovingPlatform::new(s.x0, s.y0, s.half_w).with_sag(s.sag_depth, PLAT_SAG_SPEED);
        }
        let mut g = CustomState {
            spec,
            life: BossLife::with_thresholds(b.max_hp, &b.thresholds[..b.n_phases as usize - 1]),
            deck: PatternDeck::new(RAIN_LANES, DeckMode::Bag),
            projs: Pool::default(),
            plats,
            to_end: [false; MAX_CUSTOM_PLATS],
            next_fire: [f32::INFINITY; MAX_TRIGGERS],
            spiral: [0.0; MAX_TRIGGERS],
            phase_t: 0.0,
            transition: 0.0,
            time: 0.0,
            fired: 0,
            rng: spec.seed.max(1),
            ride: -1,
        };
        g.arm_phase();
        g
    }

    /// El nivel esta iniciado (con el buffer en ceros no hay jefe) y el jefe sigue en pie.
    pub fn active(&self) -> bool {
        self.life.max_hp > 0.0 && !self.life.dead
    }

    /// Reinicia el reloj de la fase y arma los disparadores que le tocan (los demas quedan apagados).
    fn arm_phase(&mut self) {
        self.phase_t = 0.0;
        let ph = self.life.phase.min(7);
        for i in 0..MAX_TRIGGERS {
            let t = &self.spec.triggers[i];
            let on = i < self.spec.n_triggers as usize && (t.phase_mask >> ph) & 1 == 1;
            self.next_fire[i] = if on { t.at_time } else { f32::INFINITY };
            self.spiral[i] = t.angle;
        }
        self.deck.reset();
    }

    fn clear_projectiles(&mut self) {
        self.projs.clear();
    }

    fn shoot(&mut self, x: f32, y: f32, vx: f32, vy: f32, t: &TriggerSpec) {
        let p = CustomProj { kind: if t.parryable { 2 } else { 1 }, x, y, vx, vy, r: t.radius, ttl: PROJ_TTL };
        if self.projs.add(p).is_some() {
            self.fired += 1;
        }
    }

    /// Una descarga del disparador `i`; (`px`, `py`) es el centro del jugador.
    fn emit(&mut self, i: usize, px: f32, py: f32) {
        let t = self.spec.triggers[i];
        let (a, b) = (self.spec.arena, self.spec.boss);
        let (ox, oy) = (b.x + t.spawn_dx, b.y + t.spawn_dy);
        match t.kind {
            EmitterKind::Aimed => {
                let (ux, uy) = unit_to(ox, oy, px, py);
                let (ux, uy) = rotate(ux, uy, t.angle);
                self.shoot(ox, oy, ux * t.speed, uy * t.speed, &t);
            }
            EmitterKind::Fan => {
                let (bx, by) = if t.aim { unit_to(ox, oy, px, py) } else { (1.0, 0.0) };
                let (bx, by) = rotate(bx, by, t.angle);
                let n = t.count.max(1) as usize;
                for k in 0..n {
                    let off = if n == 1 { 0.0 } else { -t.spread * 0.5 + t.spread * k as f32 / (n - 1) as f32 };
                    let (ux, uy) = rotate(bx, by, off);
                    self.shoot(ox, oy, ux * t.speed, uy * t.speed, &t);
                }
            }
            EmitterKind::Spiral => {
                let n = t.count.max(1) as usize;
                let base = self.spiral[i];
                for k in 0..n {
                    let (ux, uy) = rotate(1.0, 0.0, base + 360.0 * k as f32 / n as f32);
                    self.shoot(ox, oy, ux * t.speed, uy * t.speed, &t);
                }
                self.spiral[i] = wrap_degrees(base + t.spin);
            }
            EmitterKind::Rain => {
                let lane_w = (a.max_x - a.min_x) / RAIN_LANES as f32;
                for _ in 0..t.count.clamp(1, RAIN_LANES) {
                    let lane = self.deck.next(&mut self.rng);
                    let x = a.min_x + (lane as f32 + 0.5) * lane_w + t.spawn_dx;
                    self.shoot(x, a.ceiling_y + t.spawn_dy, 0.0, -t.speed, &t);
                }
            }
        }
    }

    /// Dispara todo lo que ya toca en la linea de tiempo de la fase.
    fn fire_due(&mut self, px: f32, py: f32) {
        for i in 0..self.spec.n_triggers as usize {
            // tope por cuadro: un dt enorme no debe llenar el pool de golpe
            for _ in 0..4 {
                if self.phase_t < self.next_fire[i] {
                    break;
                }
                self.emit(i, px, py);
                let rep = self.spec.triggers[i].repeat_every;
                self.next_fire[i] = if rep > 0.0 { self.next_fire[i] + rep } else { f32::INFINITY };
            }
        }
    }

    fn move_projectiles(&mut self, dt: f32) {
        let a = self.spec.arena;
        for p in self.projs.active_mut().iter_mut().filter(|p| p.kind != 0) {
            p.x += p.vx * dt;
            p.y += p.vy * dt;
            p.ttl -= dt;
            let out = p.x < a.min_x - CULL_MARGIN
                || p.x > a.max_x + CULL_MARGIN
                || p.y < a.ground_y - CULL_MARGIN
                || p.y > a.ceiling_y + CULL_MARGIN;
            if p.ttl <= 0.0 || out {
                p.kind = 0;
            }
        }
        self.projs.trim();
    }

    /// Despues de mover al jugador: anota sobre que plataforma quedo, o si salio por el borde (HandleRaycasts).
    fn after_player(&mut self, state: &mut GameState) {
        let (x, y, ground_y, grounded) = (state.x, state.y, state.ground_y, state.grounded);
        let floor = self.spec.arena.ground_y;
        let prev = self.ride;
        self.ride = -1;
        if !grounded || y <= floor + 1.0 {
            return;
        }
        if prev >= 0 && !self.plats[prev as usize].in_reach(x) {
            crate::player::reset_super_and_ex(state);
            state.grounded = false;
            state.y_norm = 0.0;
            state.ground_y = floor;
            state.jump_timer = -0.0834;
            return;
        }
        for i in 0..self.spec.n_plats as usize {
            if self.plats[i].in_reach(x) && (ground_y - self.plats[i].top_y()).abs() < 0.1 {
                self.ride = i as i8;
                return;
            }
        }
    }

    /// Un cuadro de pelea.
    pub(super) fn tick(&mut self, state: &mut GameState, dt: f32) {
        let (py, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
        let px = state.x;
        self.after_player(state);
        self.time += dt;
        // plataformas: patrulla de ida y vuelta, y hundimiento con el jugador encima
        for i in 0..self.spec.n_plats as usize {
            let s = self.spec.plats[i];
            if s.secs > 0.0 && !self.plats[i].moving() {
                let (tx, ty) = if self.to_end[i] { (s.x0, s.y0) } else { (s.x1, s.y1) };
                self.plats[i].move_to(tx, ty, s.secs, s.ease);
                self.to_end[i] = !self.to_end[i];
            }
            self.plats[i].step(dt);
            self.plats[i].step_sag(dt, self.ride == i as i8 && state.grounded);
        }
        // jefe: cuerpo para las balas, destello y explosiones del K.O.
        let b = self.spec.boss;
        self.life.sync_enemy(state, b.x, b.y, b.half_w, b.half_h);
        self.life.tick(state, dt, b.x, b.y);
        self.move_projectiles(dt);
        if self.life.dead {
            return;
        }
        if self.transition > 0.0 {
            self.transition -= dt;
            if self.transition <= 0.0 {
                self.transition = 0.0;
                self.arm_phase();
            }
            return;
        }
        self.phase_t += dt;
        self.fire_due(px, py);
    }

    /// El jefe recibe dano (si no esta en la pausa de transicion). Devuelve lo que paso.
    pub(super) fn damage(&mut self, state: &mut GameState, dmg: f32) -> DamageOutcome {
        if self.transition > 0.0 {
            return DamageOutcome::Ignored;
        }
        let out = self.life.hit(state, dmg);
        match out {
            DamageOutcome::PhaseChanged(_) => {
                self.clear_projectiles();
                self.transition = self.spec.boss.transition_secs;
                self.phase_t = 0.0;
                self.next_fire = [f32::INFINITY; MAX_TRIGGERS];
                if self.transition <= 0.0 {
                    self.arm_phase();
                }
            }
            DamageOutcome::Knockout => {
                self.clear_projectiles();
                self.next_fire = [f32::INFINITY; MAX_TRIGGERS];
            }
            _ => {}
        }
        out
    }
}
