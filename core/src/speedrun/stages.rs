//! Escenarios que cuentan para una categoria. El indice es el bit de las mascaras y se guarda en `speedrun.dat`:
//! no reordenar, solo agregar al final.
use crate::types::*;
use core::ffi::CStr;

pub struct Stage {
    /// `LEVEL_*`, o `NO_LEVEL` si el port todavia no lo tiene.
    pub level: u8,
    pub name: &'static CStr,
}

pub const NO_LEVEL: u8 = 0xFF;
pub const NO_STAGE: u8 = 0xFF;

const fn st(level: u8, name: &'static CStr) -> Stage {
    Stage { level, name }
}

pub const STAGE_COUNT: usize = 28;

pub static STAGES: [Stage; STAGE_COUNT] = [
    // Isla 1
    st(LEVEL_VEGGIES, c"The Root Pack"),
    st(LEVEL_SLIME, c"Goopy Le Grande"),
    st(LEVEL_BLIMP, c"Hilda Berg"),
    st(LEVEL_FLOWER, c"Cagney Carnation"),
    st(LEVEL_FROGS, c"Ribby and Croaks"),
    // Isla 2
    st(LEVEL_BARONESS, c"Baroness Von Bon Bon"),
    st(LEVEL_CLOWN, c"Beppi The Clown"),
    st(LEVEL_DJIMMI, c"Djimmi The Great"),
    st(LEVEL_GRIM, c"Grim Matchstick"),
    st(LEVEL_WALLY, c"Wally Warbles"),
    // Isla 3
    st(LEVEL_BEE, c"Rumor Honeybottoms"),
    st(LEVEL_PIRATE, c"Captain Brineybeard"),
    st(LEVEL_SALLY, c"Sally Stageplay"),
    st(LEVEL_MOUSE, c"Werner Werman"),
    st(LEVEL_ROBOT, c"Dr. Kahl's Robot"),
    st(LEVEL_MERMAID, c"Cala Maria"),
    st(LEVEL_TRAIN, c"Phantom Express"),
    // Infierno
    st(LEVEL_KING_DICE, c"King Dice"),
    st(LEVEL_DEVIL, c"The Devil"),
    // Run and gun
    st(LEVEL_FOREST, c"Forest Follies"),
    st(LEVEL_TREE, c"Treetop Trouble"),
    st(LEVEL_CIRCUS, c"Funfair Fever"),
    st(LEVEL_FUNHOUSE, c"Funhouse Frazzle"),
    st(LEVEL_HARBOUR, c"Perilous Piers"),
    st(LEVEL_MOUNTAIN, c"Rugged Ridge"),
    // Mausoleos
    st(LEVEL_MAUSOLEUM, c"Mausoleum I"),
    st(LEVEL_MAUSOLEUM_2, c"Mausoleum II"),
    st(LEVEL_MAUSOLEUM_3, c"Mausoleum III"),
];

pub const KING_DICE: u8 = 17;
pub const DEVIL: u8 = 18;

const fn span(first: u32, count: u32) -> u32 {
    ((1 << count) - 1) << first
}

pub const ISLE1: u32 = span(0, 5);
pub const ISLE2: u32 = span(5, 5);
pub const ISLE3: u32 = span(10, 7);
/// Los 17 contratos que pide King Dice.
pub const CONTRACTS: u32 = ISLE1 | ISLE2 | ISLE3;
pub const BOSSES: u32 = CONTRACTS | bit(KING_DICE) | bit(DEVIL);
pub const RUN_GUNS: u32 = span(19, 6);
pub const MAUSOLEUMS: u32 = span(25, 3);
/// Rumor, Sally y el tren: con esos tres se llega a King Dice en Simple (reglas de Low% y Simple%).
pub const SIMPLE_ROUTE: u32 = bit(10) | bit(12) | bit(16);

pub const MINIBOSSES: u16 = (1 << 9) - 1;

pub const fn bit(stage: u8) -> u32 {
    1 << stage
}

pub fn stage_of(level: u8) -> Option<u8> {
    if level == NO_LEVEL {
        return None;
    }
    STAGES.iter().position(|s| s.level == level).map(|i| i as u8)
}

/// Minijefe del palacio, 0 a 8.
pub fn miniboss_of(level: u8) -> Option<u8> {
    (LEVEL_DICE_BOOZE..=LEVEL_DICE_ROULETTE).contains(&level).then(|| level - LEVEL_DICE_BOOZE)
}

/// Los run and gun y los mausoleos no tienen tarjeta de dificultad.
pub fn has_difficulty(stage: u8) -> bool {
    BOSSES & bit(stage) != 0
}
