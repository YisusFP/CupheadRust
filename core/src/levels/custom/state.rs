//! Estado y simulacion de un nivel `LevelSpec`: linea de tiempo de disparadores, proyectiles, plataformas y vida
//! del jefe. Es un valor `Copy` que vive en `GameState.level_data` y solo guarda lo que cambia al jugar: el nivel
//! (solo lectura) se queda fuera, detras de una referencia. Con todos los bytes en cero es un estado valido (sin
//! nivel) que no hace nada hasta que `init` lo arma.
use super::super::beam::Beam;
use super::super::boss::{BossLife, DamageOutcome, MAX_PHASES};
use super::super::pattern::{DeckMode, PatternDeck};
use super::super::platform::MovingPlatform;
use super::super::pool::Pool;
use super::super::proj::{Motion, Proj, rotate, unit_to};
use super::spec::{ArenaSpec, BossSpec, EmitterKind, LevelSpec, TriggerSpec};
use super::{
    CULL_MARGIN, MAX_BEAMS, MAX_CUSTOM_PLATS, MAX_MOVES, MAX_PROJS, MAX_TRIGGERS, PLAT_SAG_SPEED, PROJ_TTL, RAIN_LANES,
};
use crate::math::wrap_degrees;
use crate::types::*;

/// Proyectil del jefe: `tag` es el disparador que lo lanzo (de ahi sale su `Motion`).
pub type CustomProj = Proj;

/// Todo lo que el nivel guarda en `GameState.level_data`. El patron de otros niveles: copiar fuera, simular y
/// escribir de vuelta, porque la simulacion necesita `&mut GameState` a la vez.
/// Con todos los bytes en cero es un estado valido (nada dispara hasta llamar a `init`).
#[repr(C)]
#[derive(Clone, Copy)]
pub struct CustomState {
    /// Nivel que se juega (`None` = buffer en ceros). Es una direccion de este proceso: no guardar el estado en disco.
    level: Option<&'static LevelSpec>,
    pub life: BossLife,
    pub deck: PatternDeck,
    pub projs: Pool<CustomProj, MAX_PROJS>,
    pub plats: [MovingPlatform; MAX_CUSTOM_PLATS],
    /// La plataforma `i` va hacia su punto final (si no, hacia el inicial).
    pub(super) to_end: [bool; MAX_CUSTOM_PLATS],
    /// Cuerpo del jefe: el tween de las plataformas (`move_to`/`step`) lleva su posicion actual (`boss_pos`).
    pub body: MovingPlatform,
    pub(super) next_fire: [f32; MAX_TRIGGERS],
    pub(super) next_move: [f32; MAX_MOVES],
    pub(super) spiral: [f32; MAX_TRIGGERS],
    /// Haz vivo de cada `BeamSpec` y cuando vuelve a empezar.
    pub beams: [Beam; MAX_BEAMS],
    pub(super) next_beam: [f32; MAX_BEAMS],
    /// Tiempo local de la fase actual.
    pub phase_t: f32,
    /// Pausa que queda tras un cambio de fase (`invulnerable` dice si en ella recibe dano).
    pub transition: f32,
    /// Tiempo total de pelea.
    pub time: f32,
    /// Proyectiles disparados en total (para pruebas y depuracion).
    pub fired: u32,
    pub(super) rng: u32,
    /// Plataforma donde esta parado el jugador (-1 ninguna).
    pub ride: i8,
    /// Plataforma que el jugador acaba de atravesar hacia abajo (-1 ninguna).
    pub ignore_plat: i8,
    /// Suelo de peligro: falta revisar el foso en este cuadro (el motor llama dos veces a `before_player`).
    pub(super) pit_check: bool,
}

/// Nivel vacio: lo que se juega antes de `init`.
static NO_LEVEL: LevelSpec = LevelSpec::new(
    ArenaSpec { min_x: 0.0, max_x: 0.0, ground_y: 0.0, ceiling_y: 0.0, hazard_floor: false },
    BossSpec {
        x: 0.0,
        y: 0.0,
        half_w: 0.0,
        half_h: 0.0,
        max_hp: 0.0,
        thresholds: [0.0; MAX_PHASES - 1],
        transition_secs: [0.0; MAX_PHASES - 1],
        n_phases: 1,
        transition_invuln_mask: 0,
    },
    &[],
    &[],
    0,
);

impl CustomState {
    pub fn new(spec: &'static LevelSpec) -> Self {
        let b = &spec.boss;
        let n_phases = b.n_phases.clamp(1, MAX_PHASES as u8) as usize;
        let mut plats = [MovingPlatform::new(0.0, 0.0, 0.0); MAX_CUSTOM_PLATS];
        for (p, s) in plats.iter_mut().zip(spec.active_plats()) {
            *p = MovingPlatform::new(s.x0, s.y0, s.half_w).with_sag(s.sag_depth, PLAT_SAG_SPEED);
        }
        let mut g = CustomState {
            level: Some(spec),
            life: BossLife::with_thresholds(b.max_hp, &b.thresholds[..n_phases - 1]),
            deck: PatternDeck::new(RAIN_LANES, DeckMode::Bag),
            projs: Pool::default(),
            plats,
            to_end: [false; MAX_CUSTOM_PLATS],
            body: MovingPlatform::new(b.x, b.y, 0.0),
            next_fire: [f32::INFINITY; MAX_TRIGGERS],
            next_move: [f32::INFINITY; MAX_MOVES],
            spiral: [0.0; MAX_TRIGGERS],
            beams: [Beam::default(); MAX_BEAMS],
            next_beam: [f32::INFINITY; MAX_BEAMS],
            phase_t: 0.0,
            transition: 0.0,
            time: 0.0,
            fired: 0,
            rng: spec.seed.max(1),
            ride: -1,
            ignore_plat: -1,
            pit_check: true,
        };
        g.arm_phase();
        g
    }

    /// El nivel que se juega (uno vacio antes de `init`). La referencia no toma prestado el estado.
    pub fn spec(&self) -> &'static LevelSpec {
        self.level.unwrap_or(&NO_LEVEL)
    }

    /// El nivel esta iniciado (con el buffer en ceros no hay jefe) y el jefe sigue en pie.
    pub fn active(&self) -> bool {
        self.life.max_hp > 0.0 && !self.life.dead
    }

    /// Esta en la pausa de un cambio de fase marcado como invulnerable.
    pub fn invulnerable(&self) -> bool {
        self.transition > 0.0 && (self.spec().boss.transition_invuln_mask >> self.transition_index()) & 1 == 1
    }

    /// Casilla de la ultima transicion: la `i` es el cambio `i -> i + 1`.
    fn transition_index(&self) -> usize {
        (self.life.phase as usize).clamp(1, MAX_PHASES - 1) - 1
    }

    /// Reinicia el reloj de la fase y arma los disparadores, movimientos y haces que le tocan (los demas quedan apagados).
    fn arm_phase(&mut self) {
        self.phase_t = 0.0;
        self.arm_moves();
        self.arm_beams();
        let ph = self.life.phase.min(7);
        self.next_fire = [f32::INFINITY; MAX_TRIGGERS];
        for (i, t) in self.spec().active_triggers().iter().enumerate() {
            if (t.phase_mask >> ph) & 1 == 1 {
                self.next_fire[i] = t.at_time;
            }
            self.spiral[i] = t.angle;
        }
        self.deck.reset();
    }

    /// Quita todo ataque en curso o pendiente: proyectiles, haces (tambien en aviso), disparadores y movimientos.
    fn clear_attacks(&mut self) {
        self.projs.clear();
        self.next_fire = [f32::INFINITY; MAX_TRIGGERS];
        self.clear_beams();
        self.disarm_moves();
    }

    fn shoot(&mut self, x: f32, y: f32, vx: f32, vy: f32, i: usize, t: &TriggerSpec) {
        let p = Proj {
            kind: if t.parryable { 2 } else { 1 },
            tag: i as u8,
            bounces: t.motion.bounces(),
            x,
            y,
            vx,
            vy,
            r: t.radius,
            ttl: PROJ_TTL,
            t: 0.0,
        };
        if self.projs.add(p).is_some() {
            self.fired += 1;
        }
    }

    /// Una descarga del disparador `t` (el `i` de la tabla); (`px`, `py`) es el centro del jugador.
    fn emit(&mut self, i: usize, t: &TriggerSpec, px: f32, py: f32) {
        let a = &self.spec().arena;
        let (bx, by) = self.boss_pos();
        let (ox, oy) = (bx + t.spawn_dx, by + t.spawn_dy);
        match t.kind {
            EmitterKind::Aimed => {
                let (ux, uy) = unit_to(ox, oy, px, py);
                let (ux, uy) = rotate(ux, uy, t.angle);
                self.shoot(ox, oy, ux * t.speed, uy * t.speed, i, t);
            }
            EmitterKind::Fan => {
                let (bx, by) = if t.aim { unit_to(ox, oy, px, py) } else { (1.0, 0.0) };
                let (bx, by) = rotate(bx, by, t.angle);
                let n = t.count.max(1) as usize;
                for k in 0..n {
                    let off = if n == 1 { 0.0 } else { -t.spread * 0.5 + t.spread * k as f32 / (n - 1) as f32 };
                    let (ux, uy) = rotate(bx, by, off);
                    self.shoot(ox, oy, ux * t.speed, uy * t.speed, i, t);
                }
            }
            EmitterKind::Spiral => {
                let n = t.count.max(1) as usize;
                let base = self.spiral[i];
                for k in 0..n {
                    let (ux, uy) = rotate(1.0, 0.0, base + 360.0 * k as f32 / n as f32);
                    self.shoot(ox, oy, ux * t.speed, uy * t.speed, i, t);
                }
                self.spiral[i] = wrap_degrees(base + t.spin);
            }
            EmitterKind::Rain => {
                let lane_w = (a.max_x - a.min_x) / RAIN_LANES as f32;
                for _ in 0..t.count.clamp(1, RAIN_LANES) {
                    let lane = self.deck.next(&mut self.rng);
                    let x = a.min_x + (lane as f32 + 0.5) * lane_w + t.spawn_dx;
                    self.shoot(x, a.ceiling_y + t.spawn_dy, 0.0, -t.speed, i, t);
                }
            }
        }
    }

    /// Dispara todo lo que ya toca en la linea de tiempo de la fase.
    fn fire_due(&mut self, px: f32, py: f32) {
        for (i, t) in self.spec().active_triggers().iter().enumerate() {
            // tope por cuadro: un dt enorme no debe llenar el pool de golpe
            for _ in 0..4 {
                if self.phase_t < self.next_fire[i] {
                    break;
                }
                self.emit(i, t, px, py);
                self.next_fire[i] =
                    if t.repeat_every > 0.0 { self.next_fire[i] + t.repeat_every } else { f32::INFINITY };
            }
        }
    }

    /// (`px`, `py`) es el centro del jugador, para los que lo persiguen.
    fn move_projectiles(&mut self, dt: f32, px: f32, py: f32) {
        let spec = self.spec();
        let a = &spec.arena;
        for p in self.projs.active_mut().iter_mut().filter(|p| p.kind != 0) {
            let motion = spec.active_triggers().get(p.tag as usize).map_or(Motion::Linear, |t| t.motion);
            p.step(&motion, (px, py), a.ground_y, dt);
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

    /// Un cuadro de pelea.
    pub(super) fn tick(&mut self, state: &mut GameState, dt: f32) {
        let (py, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
        let px = state.x;
        self.after_player(state);
        self.pit_check = true;
        self.time += dt;
        // plataformas: patrulla de ida y vuelta, y hundimiento con el jugador encima
        for (i, s) in self.spec().active_plats().iter().enumerate() {
            if s.secs > 0.0 && !self.plats[i].moving() {
                let (tx, ty) = if self.to_end[i] { (s.x0, s.y0) } else { (s.x1, s.y1) };
                self.plats[i].move_to(tx, ty, s.secs, s.ease);
                self.to_end[i] = !self.to_end[i];
            }
            self.plats[i].step(dt);
            self.plats[i].step_sag(dt, self.ride == i as i8 && state.grounded);
        }
        // jefe: cuerpo para las balas, destello y explosiones del K.O., siempre en su posicion actual
        let b = &self.spec().boss;
        self.body.step(dt);
        let (bx, by) = self.boss_pos();
        self.life.sync_enemy(state, bx, by, b.half_w, b.half_h);
        self.life.tick(state, dt, bx, by);
        self.move_projectiles(dt, px, py);
        self.step_beams(dt);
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
        self.fire_moves();
        self.fire_due(px, py);
        self.fire_beams(px, py);
    }

    /// El jefe recibe dano (si no esta en una pausa invulnerable). Devuelve lo que paso.
    /// En una pausa que si recibe dano puede cruzar otro umbral: empieza entonces la pausa de esa fase.
    pub(super) fn damage(&mut self, state: &mut GameState, dmg: f32) -> DamageOutcome {
        if self.invulnerable() {
            return DamageOutcome::Ignored;
        }
        let out = self.life.hit(state, dmg);
        match out {
            DamageOutcome::PhaseChanged(_) => {
                self.clear_attacks();
                self.transition = self.spec().boss.transition_secs[self.transition_index()];
                self.phase_t = 0.0;
                if self.transition <= 0.0 {
                    self.arm_phase();
                }
            }
            DamageOutcome::Knockout => {
                self.clear_attacks();
                self.freeze_boss();
            }
            _ => {}
        }
        out
    }
}
