//! Especificacion declarativa de un nivel: arena, jefe, linea de tiempo de disparadores y haces, movimientos y cajas de
//! golpe del jefe, y plataformas.
//! Todo es `#[repr(C)]`, `Copy` y sin punteros, asi que un editor puede guardarlo o leerlo tal cual de un archivo.
//! El tamano de cada tipo queda fijado con un `const assert`: si cambia, hay que versionar el formato.
use super::super::beam::BeamSpec;
use super::super::boss::MAX_PHASES;
use super::super::hitbox::{HitKey, HitTable, Hitbox};
use super::super::platform::Ease;
use super::super::proj::Motion;
use super::{MAX_BEAMS, MAX_CUSTOM_PLATS, MAX_HIT_KEYS, MAX_HITBOXES, MAX_MOVES, MAX_TRIGGERS, MIN_REPEAT};

/// Tabla de cajas de golpe de un nivel.
pub type HitSpec = HitTable<MAX_HITBOXES, MAX_HIT_KEYS>;

/// Limites del jugador y alturas de la arena.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ArenaSpec {
    /// Limites horizontales del jugador (los carriles de `Rain` se reparten entre ambos).
    pub min_x: f32,
    pub max_x: f32,
    /// Suelo del jugador (`GROUND_Y` en los niveles de la isla 1).
    pub ground_y: f32,
    /// Techo: de aqui caen las gotas de `Rain`.
    pub ceiling_y: f32,
    /// El suelo es un foso: tocar `ground_y` quita un golpe y lanza al jugador hacia arriba (`levels::pit`). Solo se
    /// puede estar parado en las plataformas y el jugador empieza sobre la 0.
    pub hazard_floor: bool,
}

/// Cuerpo y vida del jefe.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BossSpec {
    /// Centro del cuerpo y sus semiejes. El cuerpo es la caja que recibe las balas mientras `LevelSpec::hit` no tenga
    /// ninguna `Hurt`; con cajas `Hurt` propias solo queda como tamano para la vista (`state.enemy`).
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    pub max_hp: f32,
    /// Fraccion de vida a la que empiezan las fases 1, 2 y 3 (descendente).
    pub thresholds: [f32; MAX_PHASES - 1],
    /// Pausa (s) al entrar a las fases 1, 2 y 3: la casilla `i` es el cambio `i -> i + 1` (0 = sin pausa). Si un golpe
    /// se salta fases cuenta la pausa de la fase a la que llega. Los proyectiles desaparecen al cruzar el umbral.
    pub transition_secs: [f32; MAX_PHASES - 1],
    /// Numero de fases (1..=4).
    pub n_phases: u8,
    /// Bit `i` encendido = el jefe es invulnerable durante la pausa `i -> i + 1` (`ALL_INVULN`: todas).
    pub transition_invuln_mask: u8,
}

impl BossSpec {
    /// Las tres transiciones son invulnerables.
    pub const ALL_INVULN: u8 = 0b111;
}

/// Que dispara un `TriggerSpec`.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum EmitterKind {
    /// Un tiro hacia el jugador (`angle` lo desvia).
    Aimed = 0,
    /// `count` tiros repartidos en un arco de `spread` grados (centrado en el jugador si `aim`, o en `angle`).
    Fan = 1,
    /// `count` brazos a 360/count grados; el angulo base avanza `spin` grados en cada descarga, empezando en `angle`.
    Spiral = 2,
    /// `count` gotas que caen del techo en carriles distintos (mazo en bolsa, sin repetir carril hasta agotarlos).
    Rain = 3,
}

/// Un evento de la linea de tiempo.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct TriggerSpec {
    /// Primer disparo, en segundos desde el inicio de la fase.
    pub at_time: f32,
    /// Cada cuantos segundos se repite (0 = una sola vez; minimo un cuadro).
    pub repeat_every: f32,
    /// Velocidad de los proyectiles (px/s).
    pub speed: f32,
    /// Grados: desvio de `Aimed`, direccion de `Fan` (sumada al jugador si `aim`) o angulo inicial de `Spiral`.
    pub angle: f32,
    /// Grados de arco total de `Fan`.
    pub spread: f32,
    /// Grados que avanza el angulo base de `Spiral` en cada descarga.
    pub spin: f32,
    /// Radio del proyectil.
    pub radius: f32,
    /// Desplazamiento del punto de salida (desde el jefe, o desde el carril/techo en `Rain`).
    pub spawn_dx: f32,
    pub spawn_dy: f32,
    /// Como se mueven los proyectiles una vez lanzados.
    pub motion: Motion,
    pub kind: EmitterKind,
    /// Tiros por descarga (`Fan`, `Spiral`) o gotas (`Rain`, hasta 8). Minimo 1.
    pub count: u8,
    /// Bit `i` encendido = activo en la fase `i`.
    pub phase_mask: u8,
    /// Los proyectiles rosas se pueden parrear.
    pub parryable: bool,
    /// `Fan`: apunta al jugador en vez de a `angle` absoluto.
    pub aim: bool,
}

impl TriggerSpec {
    /// Casilla vacia (no se usa si `n_triggers` no la cuenta).
    pub const NONE: TriggerSpec = TriggerSpec {
        at_time: 0.0,
        repeat_every: 0.0,
        speed: 0.0,
        angle: 0.0,
        spread: 0.0,
        spin: 0.0,
        radius: 0.0,
        spawn_dx: 0.0,
        spawn_dy: 0.0,
        motion: Motion::Linear,
        kind: EmitterKind::Aimed,
        count: 1,
        phase_mask: 0,
        parryable: false,
        aim: false,
    };
}

/// Plataforma que patrulla entre dos puntos.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct PlatSpec {
    /// Punto de inicio y de fin de la tapa.
    pub x0: f32,
    pub y0: f32,
    pub x1: f32,
    pub y1: f32,
    pub half_w: f32,
    /// Segundos de cada trayecto (0 = quieta en el inicio).
    pub secs: f32,
    /// Hundimiento con el jugador encima (0 = firme).
    pub sag_depth: f32,
    pub ease: Ease,
}

impl PlatSpec {
    pub const NONE: PlatSpec =
        PlatSpec { x0: 0.0, y0: 0.0, x1: 0.0, y1: 0.0, half_w: 0.0, secs: 0.0, sag_depth: 0.0, ease: Ease::Linear };
}

/// Un movimiento del jefe (como un Move Trigger de GD): a `at_time` segundos de la fase viaja hasta el punto
/// absoluto (`x`, `y`) en `secs` con la curva `ease`. Un movimiento nuevo reemplaza al que este en curso y parte
/// de la posicion actual; con varios debidos en el mismo cuadro gana el de indice mayor. Para un vaiven se
/// escalonan dos movimientos con el mismo `repeat_every` (ida y vuelta).
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct MoveSpec {
    /// Primer inicio, en segundos desde el inicio de la fase.
    pub at_time: f32,
    /// Cada cuantos segundos se repite (0 = una sola vez; minimo un cuadro).
    pub repeat_every: f32,
    /// Destino absoluto del centro del cuerpo del jefe.
    pub x: f32,
    pub y: f32,
    /// Duracion del trayecto (0 = aparece ahi de golpe, sin barrido).
    pub secs: f32,
    pub ease: Ease,
    /// Bit `i` encendido = activo en la fase `i`.
    pub phase_mask: u8,
}

impl MoveSpec {
    /// Casilla vacia (no se usa si `n_moves` no la cuenta).
    pub const NONE: MoveSpec =
        MoveSpec { at_time: 0.0, repeat_every: 0.0, x: 0.0, y: 0.0, secs: 0.0, ease: Ease::Linear, phase_mask: 0 };
}

/// Un nivel completo.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct LevelSpec {
    pub arena: ArenaSpec,
    pub boss: BossSpec,
    pub triggers: [TriggerSpec; MAX_TRIGGERS],
    pub plats: [PlatSpec; MAX_CUSTOM_PLATS],
    /// Movimientos del jefe (la posicion de `boss` es donde empieza).
    pub moves: [MoveSpec; MAX_MOVES],
    /// Cajas de golpe del jefe, relativas a su posicion actual (vacia = solo el cuerpo de `boss`).
    pub hit: HitSpec,
    /// Laseres con aviso.
    pub beams: [BeamSpec; MAX_BEAMS],
    /// Semilla del azar del nivel (carriles de lluvia): el mismo nivel siempre se juega igual.
    pub seed: u32,
    pub n_triggers: u8,
    pub n_plats: u8,
    pub n_moves: u8,
    pub n_beams: u8,
}

// Formato estable para guardar niveles: si cambia, hay que versionar el archivo del editor.
const _: () = assert!(core::mem::size_of::<ArenaSpec>() == 20);
const _: () = assert!(core::mem::size_of::<BossSpec>() == 48);
const _: () = assert!(core::mem::size_of::<TriggerSpec>() == 60);
const _: () = assert!(core::mem::size_of::<PlatSpec>() == 32);
const _: () = assert!(core::mem::size_of::<MoveSpec>() == 24);
// 12 cajas de 32 + 64 claves de 24 + 2 cuentas.
const _: () = assert!(core::mem::size_of::<HitSpec>() == 1924);
// 20 + 48 + 16 * 60 + 6 * 32 + 8 * 24 + 1924 + 8 * 40 + 4 + 4 (antes de `Motion`, `BeamSpec` y el foso era 3084).
// No ocupa `level_data`: el estado del nivel solo guarda una referencia.
const _: () = assert!(core::mem::size_of::<LevelSpec>() == 3664);

impl LevelSpec {
    /// Arma un nivel desde listas (las que sobren de 16 disparadores o 6 plataformas se descartan).
    pub const fn new(
        arena: ArenaSpec,
        boss: BossSpec,
        triggers: &[TriggerSpec],
        plats: &[PlatSpec],
        seed: u32,
    ) -> Self {
        let mut t = [TriggerSpec::NONE; MAX_TRIGGERS];
        let mut i = 0;
        while i < triggers.len() && i < MAX_TRIGGERS {
            t[i] = triggers[i];
            i += 1;
        }
        let n_triggers = i as u8;
        let mut p = [PlatSpec::NONE; MAX_CUSTOM_PLATS];
        let mut j = 0;
        while j < plats.len() && j < MAX_CUSTOM_PLATS {
            p[j] = plats[j];
            j += 1;
        }
        LevelSpec {
            arena,
            boss,
            triggers: t,
            plats: p,
            moves: [MoveSpec::NONE; MAX_MOVES],
            hit: HitSpec::new(),
            beams: [BeamSpec::NONE; MAX_BEAMS],
            seed,
            n_triggers,
            n_plats: j as u8,
            n_moves: 0,
            n_beams: 0,
        }
    }

    /// Le suma los movimientos del jefe (los que sobren de 8 se descartan).
    pub const fn with_moves(mut self, moves: &[MoveSpec]) -> Self {
        let mut i = 0;
        while i < moves.len() && i < MAX_MOVES {
            self.moves[i] = moves[i];
            i += 1;
        }
        self.n_moves = i as u8;
        self
    }

    /// Le suma los haces (los que sobren de 8 se descartan).
    pub const fn with_beams(mut self, beams: &[BeamSpec]) -> Self {
        let mut i = 0;
        while i < beams.len() && i < MAX_BEAMS {
            self.beams[i] = beams[i];
            i += 1;
        }
        self.n_beams = i as u8;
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

    /// Deja valores con sentido. El nivel se juega por referencia, asi que quien lo carga de un archivo o lo edita
    /// llama a esto antes de `init`; sin hacerlo la simulacion no se sale de ninguna tabla, pero puede jugarse raro.
    pub fn sanitized(mut self) -> Self {
        self.n_triggers = self.n_triggers.min(MAX_TRIGGERS as u8);
        self.n_plats = self.n_plats.min(MAX_CUSTOM_PLATS as u8);
        self.n_moves = self.n_moves.min(MAX_MOVES as u8);
        self.n_beams = self.n_beams.min(MAX_BEAMS as u8);
        self.beams = self.beams.map(BeamSpec::sanitized);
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
