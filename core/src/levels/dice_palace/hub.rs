//! `DicePalaceMainLevelGameInfo`: lo que se conserva entre el tablero y los minijefes.
use super::*;

/// `allBoardSpaces` de la escena, de la salida a la meta.
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Space {
    Booze = 0,
    Chips = 1,
    Cigar = 2,
    Domino = 3,
    EightBall = 4,
    FlyingHorse = 5,
    FlyingMemory = 6,
    Rabbit = 8,
    Roulette = 9,
    Free = 10,
    StartOver = 11,
}

pub const N_SPACES: usize = 13;

pub const SPACES: [Space; N_SPACES] = [
    Space::Booze,
    Space::Chips,
    Space::Cigar,
    Space::Free,
    Space::Domino,
    Space::Rabbit,
    Space::FlyingHorse,
    Space::Free,
    Space::Roulette,
    Space::EightBall,
    Space::FlyingMemory,
    Space::Free,
    Space::StartOver,
];

/// `SelectLevel`: nivel que abre una casilla (0 = ninguno).
pub fn level_of(space: Space) -> u8 {
    match space {
        Space::Booze => LEVEL_DICE_BOOZE,
        Space::Chips => LEVEL_DICE_CHIPS,
        Space::Cigar => LEVEL_DICE_CIGAR,
        Space::Domino => LEVEL_DICE_DOMINO,
        Space::EightBall => LEVEL_DICE_EIGHT_BALL,
        Space::FlyingHorse => LEVEL_DICE_HORSE,
        Space::FlyingMemory => LEVEL_DICE_MEMORY,
        Space::Rabbit => LEVEL_DICE_RABBIT,
        Space::Roulette => LEVEL_DICE_ROULETTE,
        Space::Free | Space::StartOver => 0,
    }
}

/// La guarda la plataforma entre un nivel y otro (`#[repr(C)]`, sin punteros).
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Hub {
    pub super_meter: f32,
    /// Segundos jugados en todas las peleas (`Level.ScoringData.time`).
    pub time: f32,
    /// `SAFE_INDEXES`: bit `i` = la casilla `i` ya esta libre.
    pub safe: u16,
    /// `PLAYER_SPACES_MOVED` (0 = salida, 13 = volver a empezar).
    pub moved: u8,
    /// `TURN_COUNTER`.
    pub turns: u8,
    /// `HEART_INDEXES`: casillas con un corazon (-1 = ya lo tomo).
    pub hearts: [i8; 3],
    /// Vida con la que se llega al siguiente nivel (0 = aun no se ha jugado ninguno).
    pub hp: u8,
    /// Corazones ganados en el tablero que no se han perdido.
    pub bonus_hp: u8,
    /// `!IS_FIRST_ENTRY`.
    pub entered: bool,
    /// `PLAYED_INTRO_SFX`.
    pub greeted: bool,
    pub pad: u8,
}

const _: () = assert!(core::mem::size_of::<Hub>() == 20);

impl Hub {
    /// `CleanUpRetry`.
    pub fn new(rng: &mut u32) -> Hub {
        Hub {
            super_meter: 0.0,
            time: 0.0,
            safe: 0,
            moved: 0,
            turns: 0,
            hearts: [rand_int(rng, 0, 3) as i8, rand_int(rng, 4, 7) as i8, rand_int(rng, 8, 11) as i8],
            hp: 0,
            bonus_hp: 0,
            entered: false,
            greeted: false,
            pad: 0,
        }
    }

    pub fn is_safe(&self, space: usize) -> bool {
        self.safe & (1 << space) != 0
    }

    /// Lo que hay hoy en la casilla (`CheckSafeSpaces` cambia las ganadas por `FreeSpace`).
    pub fn space(&self, i: usize) -> Space {
        if self.is_safe(i) { Space::Free } else { SPACES[i] }
    }

    pub fn has_heart(&self, i: usize) -> bool {
        self.hearts.contains(&(i as i8))
    }

    /// `PlayerStatsManager.LevelInit` dentro del palacio. Va despues de poner armas y amuleto.
    pub fn enter(&self, state: &mut GameState) {
        if self.hp > 0 {
            state.hp = self.hp as i32;
            state.super_meter = self.super_meter;
        }
        if state.level_id == LEVEL_DICE_HORSE {
            horse::set_plane_health(state, state.hp); // el avion lleva su propia cuenta
        }
        if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY {
            memory::set_plane_health(state, state.hp);
        }
        if state.level_id == LEVEL_KING_DICE {
            court::set_hub(state, self);
        }
    }

    /// `SetPlayersStats` y el tiempo de la pelea.
    pub fn leave(&mut self, state: &GameState) {
        if state.level_id == LEVEL_KING_DICE {
            *self = court::hub(state);
        } else {
            // `LoseBonusHP`: un golpe gasta primero los corazones del tablero
            let lost = (self.hp as i32 - state.hp).max(0);
            self.bonus_hp = (self.bonus_hp as i32 - lost).max(0) as u8;
        }
        self.hp = state.hp.clamp(0, 9) as u8;
        self.super_meter = state.super_meter;
        self.time += state.fight_time;
    }
}

#[cfg(test)]
mod tests {
    use super::super::super::boss::test_state;
    use super::*;

    #[test]
    fn hearts_start_in_their_three_stretches() {
        for seed in 1..200 {
            let mut hub = Hub::new(&mut 1);
            crate::dice_hub_reset(&mut hub, seed);
            let [a, b, c] = hub.hearts;
            assert!((0..3).contains(&a) && (4..7).contains(&b) && (8..11).contains(&c), "{:?}", hub.hearts);
            assert!(
                hub.hearts.iter().all(|&h| level_of(SPACES[h as usize]) != 0),
                "un corazon siempre va en un minijefe"
            );
            assert_eq!((hub.moved, hub.safe, hub.hp), (0, 0, 0));
        }
    }

    #[test]
    fn the_player_carries_health_and_cards_between_fights() {
        let mut hub = Hub::new(&mut 7);
        let mut s = test_state(1);
        crate::game_init_dice(&mut *s, LEVEL_KING_DICE, 1);
        crate::dice_hub_enter(&mut *s, &hub);
        assert_eq!((s.hp, s.super_meter), (3, 0.0), "la primera entrada usa la vida de siempre");
        (hub.hp, hub.bonus_hp, hub.super_meter, hub.moved) = (4, 1, 12.5, 3);
        crate::dice_hub_enter(&mut *s, &hub);
        assert_eq!((s.hp, s.super_meter), (4, 12.5));
        assert_eq!(court::hub(&s).moved, 3);
        // en un minijefe pierde dos: primero el corazon del tablero
        s.level_id = LEVEL_DICE_BOOZE;
        (s.hp, s.super_meter, s.fight_time) = (2, 30.0, 41.0);
        crate::dice_hub_leave(&*s, &mut hub);
        assert_eq!((hub.hp, hub.bonus_hp, hub.super_meter, hub.time), (2, 0, 30.0, 41.0));
        assert_eq!(crate::dice_hub_next(&*s), 0);
    }

    #[test]
    fn a_returning_player_skips_the_greeting() {
        let mut s = test_state(1);
        crate::game_init_dice(&mut *s, LEVEL_KING_DICE, 1);
        assert!(!skips_player_intro(&s));
        crate::dice_hub_enter(&mut *s, &Hub { hp: 3, ..Hub::new(&mut 1) });
        assert!(skips_player_intro(&s));
    }
}
