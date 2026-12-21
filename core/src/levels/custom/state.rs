//! Estado y simulacion de un nivel `LevelSpec`: linea de tiempo de disparadores, proyectiles, plataformas y vida
//! del jefe. Es un valor `Copy` que vive en `GameState.level_data` y solo guarda lo que cambia al jugar: el nivel
//! (solo lectura) se queda fuera, detras de una referencia. Con todos los bytes en cero es un estado valido (sin
//! nivel) que no hace nada hasta que `init` lo arma.
use super::super::beam::Beam;
use super::super::boss::{BossLife, DamageOutcome, MAX_PHASES};
use super::super::minion::Minion;
use super::super::pattern::{DeckMode, PatternDeck};
use super::super::platform::MovingPlatform;
use super::super::pool::Pool;
use super::super::proj::Proj;
use super::difficulty::Difficulty;
use super::minions::TARGET_BOSS;
use super::spec::{ArenaSpec, BossSpec, LevelSpec, TriggerSpec};
use super::timeline::Timeline;
use super::{
    MAX_BEAMS, MAX_CUES, MAX_CUSTOM_PLATS, MAX_GROUPS, MAX_HITBOXES, MAX_MINION_SPECS, MAX_MINIONS, MAX_MOVES,
    MAX_PROJS, MAX_SWITCHES, MAX_TRIGGERS, PLAT_SAG_SPEED, RAIN_LANES,
};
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
    pub(super) next_fire: Timeline<MAX_TRIGGERS>,
    pub(super) next_move: Timeline<MAX_MOVES>,
    pub(super) spiral: [f32; MAX_TRIGGERS],
    /// Haz vivo de cada `BeamSpec` y cuando vuelve a empezar.
    pub beams: [Beam; MAX_BEAMS],
    pub(super) next_beam: Timeline<MAX_BEAMS>,
    pub minions: Pool<Minion, MAX_MINIONS>,
    pub(super) next_minion: Timeline<MAX_MINION_SPECS>,
    pub(super) next_cue: Timeline<MAX_CUES>,
    pub(super) next_group: Timeline<MAX_GROUPS>,
    /// Mazo de cada grupo de ataques.
    pub(super) group_decks: [PatternDeck; MAX_GROUPS],
    /// Multiplica la velocidad de los proyectiles (dificultad).
    pub(super) speed_scale: f32,
    /// Segundos que le faltan a cada interruptor para volver a servir.
    pub cooldown: [f32; MAX_SWITCHES],
    /// Segundos que le quedan abierta a cada caja `gated`.
    pub open: [f32; MAX_HITBOXES],
    /// Destello del jefe antes de la ultima bala (el de un golpe a un esbirro no es suyo).
    pub(super) boss_flash: f32,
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
    /// Esbirro que toco la ultima bala (`TARGET_BOSS` = ninguno). Vale para un
    /// golpe y, si no lo hay, hasta el siguiente cuadro.
    pub(super) target: i8,
    /// Fase que termina durante la pausa de transicion (sus plataformas siguen ahi).
    pub(super) old_phase: u8,
    pub difficulty: Difficulty,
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
    /// El nivel al empezar, en Regular.
    pub fn new(spec: &'static LevelSpec) -> Self {
        Self::with_difficulty(spec, Difficulty::Regular)
    }

    pub fn with_difficulty(spec: &'static LevelSpec, difficulty: Difficulty) -> Self {
        let (b, tuning) = (&spec.boss, spec.difficulty(difficulty));
        let mut plats = [MovingPlatform::new(0.0, 0.0, 0.0); MAX_CUSTOM_PLATS];
        for (p, s) in plats.iter_mut().zip(spec.active_plats()) {
            *p = MovingPlatform::new(s.x0, s.y0, s.half_w).with_sag(s.sag_depth, PLAT_SAG_SPEED);
        }
        let mut g = CustomState {
            level: Some(spec),
            life: tuning.boss_life(b),
            deck: PatternDeck::new(RAIN_LANES, DeckMode::Bag),
            projs: Pool::default(),
            plats,
            to_end: [false; MAX_CUSTOM_PLATS],
            body: MovingPlatform::new(b.x, b.y, 0.0),
            next_fire: Timeline::OFF,
            next_move: Timeline::OFF,
            spiral: [0.0; MAX_TRIGGERS],
            beams: [Beam::default(); MAX_BEAMS],
            next_beam: Timeline::OFF,
            minions: Pool::default(),
            next_minion: Timeline::OFF,
            next_cue: Timeline::OFF,
            next_group: Timeline::OFF,
            group_decks: [PatternDeck::new(1, DeckMode::Sequential); MAX_GROUPS],
            speed_scale: tuning.speed_scale,
            cooldown: [0.0; MAX_SWITCHES],
            open: [0.0; MAX_HITBOXES],
            boss_flash: 0.0,
            phase_t: 0.0,
            transition: 0.0,
            time: 0.0,
            fired: 0,
            rng: spec.seed.max(1),
            ride: -1,
            ignore_plat: -1,
            pit_check: true,
            target: TARGET_BOSS,
            old_phase: 0,
            difficulty,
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

    /// Reinicia el reloj de la fase y arma todo lo que le toca (lo de otras fases queda apagado).
    fn arm_phase(&mut self) {
        let (spec, ph) = (self.spec(), self.life.phase);
        self.phase_t = 0.0;
        let clock = |t: &TriggerSpec| (if t.manual { 0 } else { t.phase_mask }, t.at_time);
        self.next_fire.arm(ph, spec.active_triggers().iter().map(clock));
        self.next_move.arm(ph, spec.active_moves().iter().map(|m| (m.phase_mask, m.at_time)));
        self.next_beam.arm(ph, spec.active_beams().iter().map(|b| (b.phase_mask, b.at_time)));
        self.next_minion.arm(ph, spec.active_minions().iter().map(|m| (m.phase_mask, m.at_time)));
        self.next_cue.arm(ph, spec.active_cues().iter().map(|c| (c.phase_mask, c.at_time)));
        for (s, t) in self.spiral.iter_mut().zip(spec.active_triggers()) {
            *s = t.angle;
        }
        self.deck.reset();
        self.arm_groups();
    }

    /// Quita todo ataque en curso o pendiente: proyectiles, haces (tambien en aviso), lineas de tiempo y cajas
    /// abiertas por un interruptor.
    fn clear_attacks(&mut self) {
        self.projs.clear();
        self.beams = [Beam::default(); MAX_BEAMS];
        self.next_fire = Timeline::OFF;
        self.next_move = Timeline::OFF;
        self.next_beam = Timeline::OFF;
        self.next_minion = Timeline::OFF;
        self.next_cue = Timeline::OFF;
        self.next_group = Timeline::OFF;
        self.open = [0.0; MAX_HITBOXES];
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
            if s.secs > 0.0 && !s.manual && !self.plats[i].moving() {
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
        (self.boss_flash, self.target) = (state.enemy.hit_flash, TARGET_BOSS);
        self.move_projectiles(dt, px, py);
        self.step_beams(dt);
        self.step_minions(dt, (px, py));
        self.step_switches(dt);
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
        self.fire_groups(px, py);
        self.fire_beams(px, py);
        self.spawn_minions();
        self.fire_cues(state);
    }

    /// El jefe recibe dano (si no esta en una pausa invulnerable). Devuelve lo que paso.
    /// En una pausa que si recibe dano puede cruzar otro umbral: empieza entonces la pausa de esa fase.
    pub(super) fn damage(&mut self, state: &mut GameState, dmg: f32) -> DamageOutcome {
        if self.invulnerable() {
            return DamageOutcome::Ignored;
        }
        let phase = self.life.phase;
        let out = self.life.hit(state, dmg);
        self.boss_flash = state.enemy.hit_flash;
        match out {
            DamageOutcome::PhaseChanged(_) => {
                self.clear_attacks();
                self.retire_minions(state, out);
                self.old_phase = phase;
                self.transition = self.spec().boss.transition_secs[self.transition_index()];
                self.phase_t = 0.0;
                if self.transition <= 0.0 {
                    self.arm_phase();
                }
            }
            DamageOutcome::Knockout => {
                self.clear_attacks();
                self.retire_minions(state, out);
                self.freeze_boss();
            }
            _ => {}
        }
        out
    }
}
