//! Tabla de categorias. Cada fila es una categoria de speedrun.com que se puede hacer con el juego base.
//!
//! Fuera a proposito: Legacy 1.0 (otra version del juego), DLC, DLC + Base, 300 %, DLC 100 % y Co-op.
use super::stages::*;
use crate::types::*;
use core::ffi::CStr;

/// Cuando arranca el reloj.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Start {
    /// Al elegir una partida limpia.
    File = 0,
    /// Al entrar al primer nivel de la isla, tutorial incluido.
    FirstLevel = 1,
    /// Niveles sueltos: no usan el reloj, vale el tiempo de la tarjeta de resultados.
    Card = 2,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum End {
    /// En el K.O. del Diablo. En Simple no hay Diablo: al elegir dificultad en la puerta de King Dice.
    Devil,
    /// Al cumplir lo ultimo que falte.
    Goals,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Rule {
    /// Todo en la dificultad elegida. Vencer a alguien en otra no cuenta: hay que repetirlo.
    Same,
    /// Cuenta desde esta dificultad para arriba.
    AtLeast(u8),
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Grade {
    Any,
    /// S en jefes y P en run and gun (All S+P Ranks).
    Perfect,
    /// La mejor nota de cada dificultad: B+, A+ o S. En run and gun, A+ (Highest Grade).
    Highest,
}

pub struct Category {
    /// Nombre corto para argumentos y menus.
    pub id: &'static CStr,
    pub name: &'static CStr,
    pub start: Start,
    pub end: End,
    pub rule: Rule,
    /// Dificultades que se pueden elegir (bit = `DIFF_*`). 0: la categoria no la pide.
    pub difficulties: u8,
    pub goals: u32,
    pub coins: u8,
    pub minibosses: u16,
    /// Las 5 armas y los 6 amuletos de Porkrind.
    pub shop: bool,
    pub grade: Grade,
    /// Low%: ni run and gun, ni mausoleos, ni monedas, ni mas armas que Peashooter.
    pub low: bool,
    /// Tiene tabla No Major Glitches.
    pub nmg: bool,
    /// Isla de Individual Isles (0: ninguna).
    pub isle: u8,
}

pub const NO_DIFFICULTY: u8 = 0xFF;
const ALL_DIFFS: u8 = 1 << DIFF_EASY | 1 << DIFF_NORMAL | 1 << DIFF_HARD;
const ONLY_SIMPLE: u8 = 1 << DIFF_EASY;

pub const ALL_COINS: u8 = 40;
/// Bits de `owned_weapons` sin Peashooter y de `owned_charms`.
pub const SHOP_WEAPONS: u8 = 0b11_1110;
pub const SHOP_CHARMS: u8 = 0b11_1111;

const BASE: Category = Category {
    id: c"any",
    name: c"Any%",
    start: Start::File,
    end: End::Devil,
    rule: Rule::Same,
    difficulties: ALL_DIFFS,
    goals: bit(DEVIL),
    coins: 0,
    minibosses: 0,
    shop: false,
    grade: Grade::Any,
    low: false,
    nmg: false,
    isle: 0,
};

/// 100 % del archivo. `PlayerData.GetCompletionPercentage`: todo vencido en Regular da 100.
const FILE_100: Category = Category {
    id: c"100",
    name: c"100% File%",
    end: End::Goals,
    rule: Rule::AtLeast(DIFF_NORMAL),
    difficulties: 0,
    goals: BOSSES | RUN_GUNS | MAUSOLEUMS,
    coins: ALL_COINS,
    nmg: true,
    ..BASE
};

const fn isle(id: &'static CStr, name: &'static CStr, goals: u32, isle: u8) -> Category {
    Category { id, name, start: Start::FirstLevel, end: End::Goals, goals, isle, ..BASE }
}

/// El indice se guarda en `speedrun.dat`: no reordenar, solo agregar al final.
pub static CATEGORIES: [Category; 15] = [
    Category { nmg: true, ..BASE },
    Category { id: c"allflags", name: c"All Flags", goals: BOSSES | RUN_GUNS, nmg: true, ..BASE },
    Category { id: c"low", name: c"Low%", low: true, ..BASE },
    FILE_100,
    Category { id: c"100full", name: c"100% Full Clear", minibosses: MINIBOSSES, shop: true, ..FILE_100 },
    // speedrun.com no escribe las reglas de 200 % ni de All S+P: salen del porcentaje y del nombre.
    Category { id: c"200", name: c"200% File%", rule: Rule::AtLeast(DIFF_HARD), ..FILE_100 },
    Category {
        id: c"200full",
        name: c"200% Full Clear",
        rule: Rule::AtLeast(DIFF_HARD),
        minibosses: MINIBOSSES,
        shop: true,
        ..FILE_100
    },
    Category {
        id: c"allsp",
        name: c"All S+P Ranks",
        end: End::Goals,
        rule: Rule::AtLeast(DIFF_EASY),
        difficulties: 0,
        goals: BOSSES | RUN_GUNS,
        grade: Grade::Perfect,
        ..BASE
    },
    Category { id: c"simple", name: c"Simple% Any%", difficulties: ONLY_SIMPLE, ..BASE },
    Category { id: c"simplelow", name: c"Simple% Low%", difficulties: ONLY_SIMPLE, low: true, ..BASE },
    isle(c"isle1", c"Isle I", ISLE1, 1),
    isle(c"isle2", c"Isle II", ISLE2, 2),
    isle(c"isle3", c"Isle III", ISLE3, 3),
    Category {
        id: c"level",
        name: c"Level Any%",
        start: Start::Card,
        difficulties: 0,
        goals: BOSSES | RUN_GUNS,
        ..BASE
    },
    Category {
        id: c"levelgrade",
        name: c"Level Highest Grade",
        start: Start::Card,
        difficulties: 0,
        goals: BOSSES | RUN_GUNS,
        grade: Grade::Highest,
        ..BASE
    },
];

/// Lo que ofrece una plataforma. Con esto se sabe que categorias se pueden terminar ahi.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Content {
    /// Escenarios a los que se llega jugando una partida desde el mapa.
    pub on_map: u32,
    /// Escenarios que se pueden jugar sueltos.
    pub loose: u32,
    pub minibosses: u16,
    pub coins: u8,
    /// Experto disponible en una partida limpia (lo que en Steam se hace con el Fresh Expert Glitch).
    pub fresh_expert: u8,
}

/// Lo que falta para poder terminar una categoria. Todo en 0: se puede jugar.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Missing {
    pub stages: u32,
    pub minibosses: u16,
    pub coins: u8,
    pub fresh_expert: u8,
}

impl Category {
    pub fn accepts(&self, difficulty: u8) -> bool {
        if self.difficulties == 0 {
            difficulty == NO_DIFFICULTY
        } else {
            difficulty <= DIFF_HARD && self.difficulties & (1 << difficulty) != 0
        }
    }

    /// En Simple el Diablo no se puede pelear: la carrera acaba en la puerta de King Dice.
    pub fn ends_at_the_door(&self, difficulty: u8) -> bool {
        self.end == End::Devil && difficulty == DIFF_EASY
    }

    pub fn goals(&self, difficulty: u8) -> u32 {
        if self.ends_at_the_door(difficulty) { self.goals & !(bit(KING_DICE) | bit(DEVIL)) } else { self.goals }
    }

    /// Lo que el juego obliga a pasar, aunque la categoria no lo pida.
    fn route(&self, difficulty: u8) -> u32 {
        let forced = match (self.start, self.low && difficulty == DIFF_EASY) {
            (Start::File, true) => SIMPLE_ROUTE | bit(KING_DICE),
            (Start::File, false) => CONTRACTS | bit(KING_DICE),
            _ => 0,
        };
        self.goals(difficulty) | forced
    }

    pub fn missing(&self, difficulty: u8, have: &Content) -> Missing {
        if self.start == Start::Card {
            // basta con un nivel para que tenga sentido
            let stages = if self.goals & have.loose == 0 { self.goals } else { 0 };
            return Missing { stages, ..Missing::default() };
        }
        // En la isla 2 y la 3 se llega con los contratos de antes, y Experto ya puede estar abierto.
        let clean_file = self.isle < 2;
        Missing {
            stages: self.route(difficulty) & !have.on_map,
            minibosses: self.minibosses & !have.minibosses,
            coins: self.coins.saturating_sub(have.coins),
            fresh_expert: (difficulty == DIFF_HARD && clean_file && have.fresh_expert == 0) as u8,
        }
    }

    /// Nota minima (1 = D-, 9 = B+, 12 = A+, 13 = S, 14 = P), o 0 si da igual.
    pub fn min_grade(&self, stage: u8, difficulty: u8) -> u8 {
        let boss = has_difficulty(stage);
        match self.grade {
            Grade::Any => 0,
            Grade::Perfect => {
                if boss {
                    13
                } else {
                    14
                }
            }
            Grade::Highest => match difficulty {
                DIFF_EASY if boss => 9,
                DIFF_HARD if boss => 13,
                _ => 12,
            },
        }
    }
}
