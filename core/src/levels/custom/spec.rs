//! Especificacion declarativa de un nivel: arena, jefe y sus cajas de golpe, plataformas, interruptores y las lineas de
//! tiempo (disparadores, haces, movimientos, esbirros y avisos). Las piezas estan en `spec_parts.rs`.
//! Todo es `#[repr(C)]`, `Copy` y sin punteros, asi que un editor puede guardarlo o leerlo tal cual de un archivo.
//! El tamano de cada tipo queda fijado con un `const assert`: si cambia, hay que versionar el formato.
use super::super::beam::BeamSpec;
use super::super::boss::MAX_PHASES;
use super::super::hitbox::{HitKey, HitTable, Hitbox};
use super::super::minion::MinionSpec;
pub use super::difficulty::DifficultySpec;
pub use super::flight::FlightSpec;
pub use super::groups::GroupSpec;
pub use super::routes::RouteSpec;
pub use super::spec_parts::{
    ArenaSpec, BossSpec, CueSpec, EmitterKind, MoveSpec, PlatDir, PlatSpec, SwitchAction, SwitchAnchor, SwitchSpec,
    TriggerSpec,
};
pub use super::waves::{GunSpec, RideSpec, WaveSpec};
use super::{
    MAX_BEAMS, MAX_CUES, MAX_CUSTOM_PLATS, MAX_GROUPS, MAX_GUNS, MAX_HIT_KEYS, MAX_HITBOXES, MAX_MINION_SPECS,
    MAX_MOVES, MAX_RIDES, MAX_ROUTES, MAX_SWITCHES, MAX_TRIGGERS, MAX_WAVES, MIN_REPEAT,
};

/// Tabla de cajas de golpe de un nivel.
pub type HitSpec = HitTable<MAX_HITBOXES, MAX_HIT_KEYS>;

/// Un nivel completo.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct LevelSpec {
    pub arena: ArenaSpec,
    pub boss: BossSpec,
    /// Que cambia en Simple y en Expert (Regular es el nivel tal cual).
    pub simple: DifficultySpec,
    pub expert: DifficultySpec,
    pub triggers: [TriggerSpec; MAX_TRIGGERS],
    pub plats: [PlatSpec; MAX_CUSTOM_PLATS],
    /// Movimientos del jefe (la posicion de `boss` es donde empieza).
    pub moves: [MoveSpec; MAX_MOVES],
    /// Cajas de golpe del jefe, relativas a su posicion actual (vacia = solo el cuerpo de `boss`).
    pub hit: HitSpec,
    /// Laseres con aviso.
    pub beams: [BeamSpec; MAX_BEAMS],
    /// Fichas de esbirros.
    pub minions: [MinionSpec; MAX_MINION_SPECS],
    /// Interruptores que se activan con un parry.
    pub switches: [SwitchSpec; MAX_SWITCHES],
    /// Sacudidas y sonidos de aviso.
    pub cues: [CueSpec; MAX_CUES],
    /// Grupos que eligen entre disparadores `manual`.
    pub groups: [GroupSpec; MAX_GROUPS],
    /// Nivel de avion.
    pub flight: FlightSpec,
    /// Rutas de vuelo, y quien las usa: formaciones de esbirros y el jefe.
    pub routes: [RouteSpec; MAX_ROUTES],
    pub waves: [WaveSpec; MAX_WAVES],
    pub rides: [RideSpec; MAX_RIDES],
    /// Esbirros que disparan.
    pub guns: [GunSpec; MAX_GUNS],
    /// Semilla del azar del nivel (carriles de lluvia): el mismo nivel siempre se juega igual.
    pub seed: u32,
    pub n_triggers: u8,
    pub n_plats: u8,
    pub n_moves: u8,
    pub n_beams: u8,
    pub n_minions: u8,
    pub n_switches: u8,
    pub n_cues: u8,
    pub n_groups: u8,
    pub n_routes: u8,
    pub n_waves: u8,
    pub n_rides: u8,
    pub n_guns: u8,
}

// Tamano fijado para que, si un tipo crece, sea a proposito: el archivo se escribe campo por campo (`codec.rs`).
// No ocupa `level_data`: el estado del nivel solo guarda una referencia.
const _: () = assert!(core::mem::size_of::<HitSpec>() == 32 * MAX_HITBOXES + 24 * MAX_HIT_KEYS + 4);

/// Copia `src` al principio de `dst` (lo que no cabe se descarta) y devuelve cuantos entraron.
pub(super) const fn fill<T: Copy, const N: usize>(mut dst: [T; N], src: &[T]) -> ([T; N], u8) {
    let mut i = 0;
    while i < src.len() && i < N {
        dst[i] = src[i];
        i += 1;
    }
    (dst, i as u8)
}

impl LevelSpec {
    /// Arma un nivel desde listas (lo que no cabe en su tabla se descarta).
    pub const fn new(
        arena: ArenaSpec,
        boss: BossSpec,
        triggers: &[TriggerSpec],
        plats: &[PlatSpec],
        seed: u32,
    ) -> Self {
        let (triggers, n_triggers) = fill([TriggerSpec::NONE; MAX_TRIGGERS], triggers);
        let (plats, n_plats) = fill([PlatSpec::NONE; MAX_CUSTOM_PLATS], plats);
        LevelSpec {
            arena,
            boss,
            simple: DifficultySpec::SAME,
            expert: DifficultySpec::SAME,
            triggers,
            plats,
            moves: [MoveSpec::NONE; MAX_MOVES],
            hit: HitSpec::new(),
            beams: [BeamSpec::NONE; MAX_BEAMS],
            minions: [MinionSpec::NONE; MAX_MINION_SPECS],
            switches: [SwitchSpec::NONE; MAX_SWITCHES],
            cues: [CueSpec::NONE; MAX_CUES],
            groups: [GroupSpec::NONE; MAX_GROUPS],
            flight: FlightSpec::GROUND,
            routes: [RouteSpec::NONE; MAX_ROUTES],
            waves: [WaveSpec::NONE; MAX_WAVES],
            rides: [RideSpec::NONE; MAX_RIDES],
            guns: [GunSpec::NONE; MAX_GUNS],
            seed,
            n_triggers,
            n_plats,
            n_moves: 0,
            n_beams: 0,
            n_minions: 0,
            n_switches: 0,
            n_cues: 0,
            n_groups: 0,
            n_routes: 0,
            n_waves: 0,
            n_rides: 0,
            n_guns: 0,
        }
    }

    /// Le suma los movimientos del jefe (lo que no cabe se descarta).
    pub const fn with_moves(mut self, moves: &[MoveSpec]) -> Self {
        (self.moves, self.n_moves) = fill([MoveSpec::NONE; MAX_MOVES], moves);
        self
    }

    /// Le suma los haces (lo que no cabe se descarta).
    pub const fn with_beams(mut self, beams: &[BeamSpec]) -> Self {
        (self.beams, self.n_beams) = fill([BeamSpec::NONE; MAX_BEAMS], beams);
        self
    }

    /// Le suma las fichas de esbirros (lo que no cabe se descarta).
    pub const fn with_minions(mut self, minions: &[MinionSpec]) -> Self {
        (self.minions, self.n_minions) = fill([MinionSpec::NONE; MAX_MINION_SPECS], minions);
        self
    }

    /// Le suma los interruptores (lo que no cabe se descarta).
    pub const fn with_switches(mut self, switches: &[SwitchSpec]) -> Self {
        (self.switches, self.n_switches) = fill([SwitchSpec::NONE; MAX_SWITCHES], switches);
        self
    }

    /// Le suma los avisos (lo que no cabe se descarta).
    pub const fn with_cues(mut self, cues: &[CueSpec]) -> Self {
        (self.cues, self.n_cues) = fill([CueSpec::NONE; MAX_CUES], cues);
        self
    }

    /// Le suma los grupos de ataques (lo que no cabe se descarta).
    pub const fn with_groups(mut self, groups: &[GroupSpec]) -> Self {
        (self.groups, self.n_groups) = fill([GroupSpec::NONE; MAX_GROUPS], groups);
        self
    }

    /// Lo vuelve un nivel de avion.
    pub const fn with_flight(mut self, flight: FlightSpec) -> Self {
        self.flight = flight;
        self
    }

    /// Le suma las rutas (lo que no cabe se descarta).
    pub const fn with_routes(mut self, routes: &[RouteSpec]) -> Self {
        (self.routes, self.n_routes) = fill([RouteSpec::NONE; MAX_ROUTES], routes);
        self
    }

    /// Le suma las oleadas (lo que no cabe se descarta).
    pub const fn with_waves(mut self, waves: &[WaveSpec]) -> Self {
        (self.waves, self.n_waves) = fill([WaveSpec::NONE; MAX_WAVES], waves);
        self
    }

    /// Le suma los recorridos del jefe (lo que no cabe se descarta).
    pub const fn with_rides(mut self, rides: &[RideSpec]) -> Self {
        (self.rides, self.n_rides) = fill([RideSpec::NONE; MAX_RIDES], rides);
        self
    }

    /// Le suma las armas de los esbirros (lo que no cabe se descarta).
    pub const fn with_guns(mut self, guns: &[GunSpec]) -> Self {
        (self.guns, self.n_guns) = fill([GunSpec::NONE; MAX_GUNS], guns);
        self
    }

    /// Le pone sus ajustes de Simple y de Expert.
    pub const fn with_difficulty(mut self, simple: DifficultySpec, expert: DifficultySpec) -> Self {
        (self.simple, self.expert) = (simple, expert);
        self
    }

    /// Le suma una caja de golpe fija (si ya hay 12 se descarta).
    pub const fn with_box(mut self, b: Hitbox) -> Self {
        self.hit = self.hit.with(b);
        self
    }

    /// Le suma una caja de golpe animada con sus claves (si no cabe entera se descarta). Su reloj es el de la fase.
    pub const fn with_clip(mut self, b: Hitbox, clip: &[HitKey]) -> Self {
        self.hit = self.hit.with_clip(b, clip);
        self
    }

    /// Disparadores en uso (una cuenta danada nunca sale de la tabla).
    pub fn active_triggers(&self) -> &[TriggerSpec] {
        &self.triggers[..(self.n_triggers as usize).min(MAX_TRIGGERS)]
    }

    pub fn active_plats(&self) -> &[PlatSpec] {
        &self.plats[..(self.n_plats as usize).min(MAX_CUSTOM_PLATS)]
    }

    pub fn active_moves(&self) -> &[MoveSpec] {
        &self.moves[..(self.n_moves as usize).min(MAX_MOVES)]
    }

    pub fn active_beams(&self) -> &[BeamSpec] {
        &self.beams[..(self.n_beams as usize).min(MAX_BEAMS)]
    }

    pub fn active_minions(&self) -> &[MinionSpec] {
        &self.minions[..(self.n_minions as usize).min(MAX_MINION_SPECS)]
    }

    pub fn active_switches(&self) -> &[SwitchSpec] {
        &self.switches[..(self.n_switches as usize).min(MAX_SWITCHES)]
    }

    pub fn active_cues(&self) -> &[CueSpec] {
        &self.cues[..(self.n_cues as usize).min(MAX_CUES)]
    }

    pub fn active_groups(&self) -> &[GroupSpec] {
        &self.groups[..(self.n_groups as usize).min(MAX_GROUPS)]
    }

    pub fn active_routes(&self) -> &[RouteSpec] {
        &self.routes[..(self.n_routes as usize).min(MAX_ROUTES)]
    }

    pub fn active_waves(&self) -> &[WaveSpec] {
        &self.waves[..(self.n_waves as usize).min(MAX_WAVES)]
    }

    pub fn active_rides(&self) -> &[RideSpec] {
        &self.rides[..(self.n_rides as usize).min(MAX_RIDES)]
    }

    pub fn active_guns(&self) -> &[GunSpec] {
        &self.guns[..(self.n_guns as usize).min(MAX_GUNS)]
    }

    /// Deja valores con sentido. El nivel se juega por referencia, asi que quien lo carga de un archivo o lo edita
    /// llama a esto antes de `init`; sin hacerlo la simulacion no se sale de ninguna tabla, pero puede jugarse raro.
    pub fn sanitized(mut self) -> Self {
        self.n_triggers = self.n_triggers.min(MAX_TRIGGERS as u8);
        self.n_plats = self.n_plats.min(MAX_CUSTOM_PLATS as u8);
        self.n_moves = self.n_moves.min(MAX_MOVES as u8);
        self.n_beams = self.n_beams.min(MAX_BEAMS as u8);
        self.n_minions = self.n_minions.min(MAX_MINION_SPECS as u8);
        self.n_switches = self.n_switches.min(MAX_SWITCHES as u8);
        self.n_cues = self.n_cues.min(MAX_CUES as u8);
        self.n_groups = self.n_groups.min(MAX_GROUPS as u8);
        self.n_routes = self.n_routes.min(MAX_ROUTES as u8);
        self.n_waves = self.n_waves.min(MAX_WAVES as u8);
        self.n_rides = self.n_rides.min(MAX_RIDES as u8);
        self.n_guns = self.n_guns.min(MAX_GUNS as u8);
        self.routes = self.routes.map(RouteSpec::sanitized);
        self.waves = self.waves.map(WaveSpec::sanitized);
        self.rides = self.rides.map(RideSpec::sanitized);
        self.guns = self.guns.map(GunSpec::sanitized);
        self.groups = self.groups.map(GroupSpec::sanitized);
        (self.simple, self.expert) = (self.simple.sanitized(), self.expert.sanitized());
        self.beams = self.beams.map(BeamSpec::sanitized);
        self.minions = self.minions.map(MinionSpec::sanitized);
        self.boss.n_phases = self.boss.n_phases.clamp(1, MAX_PHASES as u8);
        self.boss.transition_secs = self.boss.transition_secs.map(|t| t.max(0.0));
        self.hit = self.hit.sanitized();
        if self.arena.max_x < self.arena.min_x {
            core::mem::swap(&mut self.arena.min_x, &mut self.arena.max_x);
        }
        for t in self.triggers.iter_mut() {
            t.count = t.count.max(1);
            t.motion = t.motion.sanitized();
            t.at_time = t.at_time.max(0.0);
            t.repeat_every = if t.repeat_every <= 0.0 { 0.0 } else { t.repeat_every.max(MIN_REPEAT) };
        }
        for m in self.moves.iter_mut() {
            m.at_time = m.at_time.max(0.0);
            m.secs = m.secs.max(0.0);
            m.repeat_every = if m.repeat_every <= 0.0 { 0.0 } else { m.repeat_every.max(MIN_REPEAT) };
        }
        self
    }
}
