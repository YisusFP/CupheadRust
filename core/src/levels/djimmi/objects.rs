//! Objetos vivos de cada fase (los que guarda `DjimmiState`).
use crate::levels::beam::Beam;
use crate::levels::common::{Cue, Minion, Proj, Slot};

#[derive(Clone, Copy, Debug, Default)]
pub struct Sword {
    pub on: bool,
    pub pink: bool,
    /// 0 sale del cofre, 1 vuela a su sitio, 2 gira, 3 giro rapido, 4 ataca.
    pub stage: u8,
    pub x: f32,
    pub y: f32,
    pub tx: f32,
    pub ty: f32,
    /// Radianes.
    pub angle: f32,
    pub t: f32,
}

impl Slot for Sword {
    fn is_free(&self) -> bool {
        !self.on
    }
}

/// Esfinge (gato) entera: sube, vuela al jugador, espera y se parte.
#[derive(Clone, Copy, Debug, Default)]
pub struct Sphinx {
    pub on: bool,
    pub stage: u8,
    pub pink_at: u8,
    pub x: f32,
    pub y: f32,
    pub tx: f32,
    pub ty: f32,
    pub t: f32,
    /// Segundos desde que salio y momento en que se parte.
    pub age: f32,
    pub split_at: f32,
}

impl Slot for Sphinx {
    fn is_free(&self) -> bool {
        !self.on
    }
}

/// Media esfinge: corre en horizontal soltando gatitos.
#[derive(Clone, Copy, Debug, Default)]
pub struct Half {
    pub on: bool,
    pub left: u8,
    pub pink_at: u8,
    pub dir: f32,
    pub x: f32,
    pub y: f32,
    pub wait: f32,
    pub t: f32,
}

impl Slot for Half {
    fn is_free(&self) -> bool {
        !self.on
    }
}

/// Columna de 5 bloques; los bits de `heads` son cabezas de Djimmi (se rompen y dañan al jefe).
#[derive(Clone, Copy, Debug, Default)]
pub struct Column {
    pub on: bool,
    pub heads: u8,
    /// Numero fijo de la columna para el dibujo: sentido de giro y base.
    pub look: u8,
    pub x: f32,
    pub hp: [f32; 5],
    /// Rebotador que va por el pasillo de la izquierda (posicion relativa a la columna).
    pub ball: bool,
    pub bx: f32,
    pub by: f32,
    pub bvx: f32,
    pub bvy: f32,
    pub gap: f32,
}

impl Slot for Column {
    fn is_free(&self) -> bool {
        !self.on
    }
}

#[derive(Clone, Copy, Default, Debug)]
pub struct Mummy {
    pub m: Minion,
    pub body: Proj,
    /// 0 clasica (ondula), 1 comedora, 2 agarradora.
    pub kind: u8,
    pub pink: bool,
}

impl Slot for Mummy {
    fn is_free(&self) -> bool {
        !self.m.alive
    }
}

#[derive(Clone, Copy, Debug, Default)]
pub struct Coffin {
    pub x: f32,
    pub y: f32,
    pub goop_y: f32,
    pub goop_up: bool,
    /// El corazon (goop) ya esta abierto: dispara y recibe dano.
    pub open: bool,
    pub heart_wait: f32,
    /// Reloj de la animacion de ataque (< 0 = sin atacar).
    pub attack_t: f32,
    pub idle_t: f32,
    pub mummy_wait: f32,
    pub spawned: u16,
}

/// Sombrero (FlyingGenieLevelSpawner) que acompaña a la marioneta.
#[derive(Clone, Copy, Debug, Default)]
pub struct Hat {
    pub on: bool,
    pub leaving: bool,
    pub stage: u8,
    pub moves: u8,
    pub max_moves: u8,
    pub volleys: u8,
    pub x: f32,
    pub y: f32,
    pub tx: f32,
    pub ty: f32,
    pub wait: f32,
    /// Grados de la primera boca; las otras van a -180, +270 y -270.
    pub rot: f32,
    /// Segundos desde que aparecio y desde el ultimo disparo (< 0 = ninguno).
    pub t: f32,
    pub shot_t: f32,
}

#[derive(Clone, Copy, Debug, Default)]
pub struct Marionette {
    pub shooting: bool,
    /// 0 espera, 1 preparando, 2 disparando.
    pub stage: u8,
    pub wait: f32,
    pub left_in_burst: u8,
    pub bursts_left: u8,
    /// Entrada de `shot_count` en curso y lista elegida.
    pub item: u8,
    pub line: u8,
    pub pink_at: u8,
    pub sub_wait: f32,
    pub sub_up: bool,
    /// Reloj del clip de reposo; tras una rafaga empieza en negativo, por los clips que la cierran.
    pub idle_t: f32,
    /// Segundos disparando.
    pub aim_t: f32,
}

/// Titere pequeno de la ruta secreta (FlyingGenieLevelTinyMarionette).
#[derive(Clone, Copy, Debug, Default)]
pub struct Tiny {
    pub on: bool,
    pub stage: u8,
    pub x: f32,
    pub y: f32,
    pub sx: f32,
    pub sy: f32,
    pub hp: f32,
    pub t: f32,
    pub flash: f32,
    /// Direccion del proximo tiro (0..8, de 45 en 45 grados).
    pub aim: u8,
    pub cue: Cue,
}

#[derive(Clone, Copy, Debug, Default)]
pub struct Pyramid {
    pub x: f32,
    pub y: f32,
    pub beams: [Beam; 4],
    /// Segundos desde que se apagaron (el ojo todavia se esta cerrando).
    pub off_t: f32,
}

/// Anillo del ojo: el principal avanza invisible y deja un anillo quieto que es el que dana.
#[derive(Clone, Copy, Debug, Default)]
pub struct Ring {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub angle: f32,
    /// Segundos desde que salio del ojo.
    pub t: f32,
    pub drop: bool,
    pub dx: f32,
    pub dy: f32,
}

impl Slot for Ring {
    fn is_free(&self) -> bool {
        !self.on
    }
}

/// Relojes del ataque del cofre.
#[derive(Clone, Copy, Debug, Default)]
pub struct Treasure {
    /// 0 espadas, 1 joyas, 2 esfinges.
    pub attack: u8,
    pub wait: f32,
    pub wait_big: f32,
    pub time: f32,
    pub time_big: f32,
    pub cue: Cue,
    pub cue_big: Cue,
    pub pink: Cue,
    /// Entradas que quedan en la tanda actual.
    pub left: u8,
    pub line: u8,
    pub item: u8,
    pub skull_wait: f32,
    pub skull_t: f32,
    pub skulls: u8,
    /// Reloj de `chest_idle`.
    pub idle_t: f32,
}
