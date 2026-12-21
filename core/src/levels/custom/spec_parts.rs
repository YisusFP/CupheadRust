//! Las piezas de un `LevelSpec`: arena, jefe, disparadores, plataformas, movimientos, interruptores y avisos.
use super::super::boss::MAX_PHASES;
use super::super::platform::Ease;
use super::super::proj::Motion;
use super::CULL_MARGIN;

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

impl ArenaSpec {
    /// Tan lejos de la arena que un proyectil o un esbirro ya no cuenta.
    pub fn is_far_out(&self, x: f32, y: f32) -> bool {
        x < self.min_x - CULL_MARGIN
            || x > self.max_x + CULL_MARGIN
            || y < self.ground_y - CULL_MARGIN
            || y > self.ceiling_y + CULL_MARGIN
    }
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
    /// No dispara a su hora: solo cuando lo elige un `GroupSpec`.
    pub manual: bool,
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
        manual: false,
    };
}

/// Plataforma que patrulla entre dos puntos, o que espera a que un interruptor la mueva (`manual`).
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
    /// Bit `i` encendido = existe en la fase `i`. Durante la pausa de transicion siguen las de la fase que termina y
    /// ya estan las de la nueva, para que el jugador alcance a cambiarse; al apagarse suelta a quien este encima.
    pub phase_mask: u8,
    /// No patrulla sola: solo la mueve `SwitchAction::MovePlatform`.
    pub manual: bool,
}

impl PlatSpec {
    /// Base para `..PlatSpec::NONE`: quieta, firme y en todas las fases.
    pub const NONE: PlatSpec = PlatSpec {
        x0: 0.0,
        y0: 0.0,
        x1: 0.0,
        y1: 0.0,
        half_w: 0.0,
        secs: 0.0,
        sag_depth: 0.0,
        ease: Ease::Linear,
        phase_mask: 0xFF,
        manual: false,
    };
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

/// Extremo de una plataforma.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PlatDir {
    /// Hacia (`x0`, `y0`).
    Start,
    /// Hacia (`x1`, `y1`).
    End,
}

/// Que hace un interruptor al recibir un parry.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum SwitchAction {
    /// Manda la plataforma a un extremo, a la velocidad de su recorrido completo en `secs` (el carrito del Tren).
    MovePlatform { plat_idx: u8, dir: PlatDir },
    /// Abre `secs` segundos la caja `gated` de `LevelSpec::hit` con ese indice (el corazon del Tren).
    OpenHurtbox { box_idx: u8, secs: f32 },
}

/// Respecto de que se mide la posicion de un interruptor.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum SwitchAnchor {
    Arena,
    Boss,
    /// Centro de la tapa de esa plataforma: viaja con ella y solo existe mientras ella exista.
    Plat(u8),
}

/// Interruptor rosa: un parry lo activa y tarda `cooldown` segundos en volver a servir.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct SwitchSpec {
    pub x: f32,
    pub y: f32,
    pub radius: f32,
    pub cooldown: f32,
    pub action: SwitchAction,
    pub anchor: SwitchAnchor,
    /// Bit `i` encendido = existe en la fase `i`.
    pub phase_mask: u8,
}

impl SwitchSpec {
    pub const NONE: SwitchSpec = SwitchSpec {
        x: 0.0,
        y: 0.0,
        radius: 0.0,
        cooldown: 0.0,
        action: SwitchAction::MovePlatform { plat_idx: 0, dir: PlatDir::Start },
        anchor: SwitchAnchor::Arena,
        phase_mask: 0,
    };
}

/// Aviso en la linea de tiempo: sacude la camara y/o suena, para telegrafiar un ataque fuerte.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct CueSpec {
    pub at_time: f32,
    /// Cada cuantos segundos se repite (0 = una sola vez).
    pub repeat_every: f32,
    /// Sacudida en px y su duracion (0 = sin sacudida).
    pub shake: f32,
    pub shake_secs: f32,
    /// Bits `SFX_*` que suenan (0 = ninguno).
    pub sfx: u32,
    /// Bit `i` encendido = activo en la fase `i`.
    pub phase_mask: u8,
}

impl CueSpec {
    pub const NONE: CueSpec =
        CueSpec { at_time: 0.0, repeat_every: 0.0, shake: 0.0, shake_secs: 0.0, sfx: 0, phase_mask: 0 };
}

// Formato estable para guardar niveles: si cambia, hay que versionar el archivo del editor.
const _: () = assert!(core::mem::size_of::<ArenaSpec>() == 20);
const _: () = assert!(core::mem::size_of::<BossSpec>() == 48);
const _: () = assert!(core::mem::size_of::<TriggerSpec>() == 60);
const _: () = assert!(core::mem::size_of::<PlatSpec>() == 32);
const _: () = assert!(core::mem::size_of::<MoveSpec>() == 24);
const _: () = assert!(core::mem::size_of::<SwitchAction>() == 12);
const _: () = assert!(core::mem::size_of::<SwitchSpec>() == 32);
const _: () = assert!(core::mem::size_of::<CueSpec>() == 24);
