//! Modo Randomizer: cada jefe del mapa sale en el lugar de otro y, si se elige, el equipo tambien es al azar.
//!
//! Todo sale de una semilla y unas opciones, que viajan juntas en un codigo de diez simbolos (`code.rs`). El modo es
//! propio del port: no hay nada en el original que imitar.
//!
//! Los lugares se nombran con las entradas del mapa (`ENTRY_*`). Lo que abre un paso o levanta una bandera es el lugar,
//! no el jefe que toco en el, asi que cualquier reparto se puede terminar.
mod code;
mod draw;
mod ffi;
mod save;
mod setup;
#[cfg(test)]
mod tests;

pub use self::code::CodeError;
use self::draw::*;
pub use self::ffi::*;
pub use self::setup::RandoSetup;
use crate::types::*;
use crate::worldmap::*;

/// Sube cuando un codigo viejo daria otro reto: al cambiar las tablas de abajo o `draw.rs`.
pub const VERSION: u8 = 1;

pub const OPT_WEAPONS: u8 = 1 << 0;
pub const OPT_SUPER: u8 = 1 << 1;
pub const OPT_CHARM: u8 = 1 << 2;
pub const OPT_ALL: u8 = OPT_WEAPONS | OPT_SUPER | OPT_CHARM;

pub const BOSSES: usize = 17;
/// Los jefes y, detras, los Run & Gun: no cambian de sitio, pero tambien se juegan con el equipo sorteado.
pub const PLACES: usize = BOSSES + 6;
pub const NO_PLACE: u8 = 0xFF;

/// El orden es parte del formato: es el de los bits de `cleared` y el que se baraja.
const PLACE_ENTRY: [u8; PLACES] = [
    ENTRY_VEGGIES,
    ENTRY_SLIME,
    ENTRY_FROGS,
    ENTRY_BLIMP,
    ENTRY_FLOWER,
    ENTRY_BARONESS,
    ENTRY_DJIMMI,
    ENTRY_CLOWN,
    ENTRY_GRIM,
    ENTRY_WALLY,
    ENTRY_BEE,
    ENTRY_PIRATE,
    ENTRY_SALLY,
    ENTRY_MOUSE,
    ENTRY_ROBOT,
    ENTRY_MERMAID,
    ENTRY_TRAIN,
    ENTRY_FOREST,
    ENTRY_TREE,
    ENTRY_CIRCUS,
    ENTRY_FUNHOUSE,
    ENTRY_HARBOUR,
    ENTRY_MOUNTAIN,
];

const WEAPONS: [u8; 6] =
    [WEAPON_PEASHOT, WEAPON_SPREAD, WEAPON_HOMING, WEAPON_BOUNCER, WEAPON_CHARGE, WEAPON_BOOMERANG];
/// El port solo tiene el Super Art I: por ahora toca ese o ninguno. Al agregar el II y el III, subir `VERSION`.
const SUPERS: [u8; 2] = [SUPER_NONE, SUPER_BEAM];
/// Los seis de la tienda (sin DLC).
const CHARMS: [u8; 6] =
    [CHARM_HEALTH_UP_1, CHARM_SUPER_BUILDER, CHARM_SMOKE_DASH, CHARM_PARRY_PLUS, CHARM_HEALTH_UP_2, CHARM_PARRY_ATTACK];

/// Lo que se lleva a un nivel, con los valores de game_set_weapon, game_set_super, game_set_charm y game_set_plane_bomb.
#[repr(C)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct RandoLoadout {
    pub shot_a: u8,
    pub shot_b: u8,
    pub super_art: u8,
    pub charm: u8,
    pub plane_bomb: u8,
}

/// Un reto en curso. En ceros no hay ninguno y las consultas devuelven el juego normal.
#[repr(C)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct RandoRun {
    pub seed: u32,
    /// Lugares superados, un bit por fila de `PLACE_ENTRY`.
    pub cleared: u32,
    pub deaths: u16,
    pub options: u8,
    pub active: bool,
    /// Lugar en el que se esta jugando (fila de `PLACE_ENTRY`) o `NO_PLACE`.
    pub place: u8,
    /// Jefe (`ENTRY_*`) que toco en cada lugar.
    pub boss_at: [u8; BOSSES],
    pub _pad: [u8; 2],
}

const _: () = {
    assert!(core::mem::size_of::<RandoLoadout>() == 5);
    assert!(core::mem::size_of::<RandoRun>() == 32);
    assert!(PLACES <= 24); // `cleared` ocupa tres bytes en la partida
};

fn place_of(entry: u8) -> Option<usize> {
    PLACE_ENTRY.iter().position(|&e| e == entry)
}

impl RandoRun {
    pub fn new(seed: u32, options: u8) -> Self {
        let mut boss_at = [0; BOSSES];
        boss_at.copy_from_slice(&PLACE_ENTRY[..BOSSES]);
        shuffle(seed, TOPIC_BOSSES, &mut boss_at);
        RandoRun {
            seed,
            cleared: 0,
            deaths: 0,
            options: options & OPT_ALL,
            active: true,
            place: NO_PLACE,
            boss_at,
            _pad: [0; 2],
        }
    }

    /// Entrada cuyo nivel se juega en `entry`: la misma si no es un jefe o no hay reto.
    pub fn fight_at(&self, entry: u8) -> u8 {
        match place_of(entry) {
            Some(p) if self.active && p < BOSSES => self.boss_at[p],
            _ => entry,
        }
    }

    /// Entra a un lugar del mapa y devuelve el nivel que toca.
    pub fn enter(&mut self, entry: u8) -> u8 {
        self.place = place_of(entry).map_or(NO_PLACE, |p| p as u8);
        self.fight_at(entry)
    }

    /// Equipo para el lugar actual: lo sorteado y, en lo demas, lo de `mine`. Es el mismo en cada reintento.
    pub fn loadout(&self, mine: RandoLoadout) -> RandoLoadout {
        if !self.active || self.place == NO_PLACE {
            return mine;
        }
        let pick = |topic, table: &[u8]| table[draw(self.seed, topic, self.place.into(), table.len() as u32) as usize];
        // Las bombas del avion no dependen de la partida de cada quien: con el mismo codigo, el mismo reto.
        let mut l = RandoLoadout { plane_bomb: 1, ..mine };
        if self.options & OPT_WEAPONS != 0 {
            let n = WEAPONS.len();
            let a = draw(self.seed, TOPIC_SHOT_A, self.place.into(), n as u32) as usize;
            // La segunda sale de las cinco que quedan, para no repetir.
            let skip = 1 + draw(self.seed, TOPIC_SHOT_B, self.place.into(), n as u32 - 1) as usize;
            (l.shot_a, l.shot_b) = (WEAPONS[a], WEAPONS[(a + skip) % n]);
        }
        if self.options & OPT_SUPER != 0 {
            l.super_art = pick(TOPIC_SUPER, &SUPERS);
        }
        if self.options & OPT_CHARM != 0 {
            l.charm = pick(TOPIC_CHARM, &CHARMS);
        }
        l
    }

    /// Apunta como acabo el intento en el lugar actual.
    pub fn result(&mut self, won: bool) {
        if !self.active || self.place == NO_PLACE {
            return;
        }
        if won {
            self.cleared |= 1 << self.place;
        } else {
            self.deaths = self.deaths.saturating_add(1);
        }
    }

    pub fn is_cleared(&self, entry: u8) -> bool {
        self.active && place_of(entry).is_some_and(|p| self.cleared >> p & 1 != 0)
    }

    /// Vencidos los 17 jefes. Los Run & Gun son opcionales, como en el juego.
    pub fn finished(&self) -> bool {
        const ALL: u32 = (1 << BOSSES) - 1;
        self.active && self.cleared & ALL == ALL
    }
}
