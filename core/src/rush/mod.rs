//! Boss rush: jefes seguidos con la misma vida, sin run and gun. No existe en el original: es un modo propio del port.
//!
//! Aqui solo vive lo que se conserva entre peleas ([`RushRun`]); cada jefe es su nivel de siempre, sin cambios. La
//! plataforma guarda la partida y hace, como con el palacio del Rey Dado:
//!
//! ```text
//! rush_reset(&run, modo, dificultad, semilla)    // al elegir el modo y en cada reintento
//! level = rush_level(&run)                       // que cargar ahora (RUSH_NO_LEVEL = se acabo)
//! game_init_*(&s, ..); game_set_difficulty(&s, run.difficulty); game_set_weapon(..); game_set_charm(..)
//! rush_enter(&s, &run)                           // siempre al final: pone la vida y las cartas
//! .. jugar .. rush_leave(&s, &run)               // RUSH_PLAYING mientras la pelea siga; se puede llamar en cada cuadro
//! ```
//!
//! El Rey Dado cuenta como un solo jefe: `rush_level` va dando el tablero y sus minijefes, y su [`Hub`] viaja dentro.
use crate::init::set_start_hp;
use crate::levels::dice_palace::{self, Hub};
use crate::types::*;

#[cfg(test)]
mod tests;

/// Una isla, con las vidas de siempre.
pub const RUSH_ISLE_1: u8 = 0;
pub const RUSH_ISLE_2: u8 = 1;
pub const RUSH_ISLE_3: u8 = 2;
/// Todos los jefes; cada cambio de isla regala una vida.
pub const RUSH_ALL: u8 = 3;

pub const RUSH_PLAYING: u8 = 0;
/// Cargar `rush_level`.
pub const RUSH_NEXT: u8 = 1;
pub const RUSH_WON: u8 = 2;
pub const RUSH_LOST: u8 = 3;

/// `rush_level` cuando ya no queda nada que cargar (0 es The Root Pack).
pub const RUSH_NO_LEVEL: u8 = 0xFF;
/// Lo mas que sabe dibujar el HUD (`hud_hp_extra.h`).
pub const RUSH_MAX_HP: i32 = 9;
pub const RUSH_MAX_BOSSES: usize = 19;

struct Boss {
    /// 0..=2 = islas 1 a 3; 3 = el tramo final, que solo sale en `RUSH_ALL`.
    isle: u8,
    level: u8,
}

const fn boss(isle: u8, level: u8) -> Boss {
    Boss { isle, level }
}

/// Orden de las peleas: el de `CHK_LVL_*`, `Isle2Level` e `Isle3Level` (`shared/menu_profile.h`).
static BOSSES: [Boss; RUSH_MAX_BOSSES] = [
    boss(0, LEVEL_VEGGIES),
    boss(0, LEVEL_SLIME),
    boss(0, LEVEL_BLIMP),
    boss(0, LEVEL_FLOWER),
    boss(0, LEVEL_FROGS),
    boss(1, LEVEL_BARONESS),
    boss(1, LEVEL_DJIMMI),
    boss(1, LEVEL_CLOWN),
    boss(1, LEVEL_GRIM),
    boss(1, LEVEL_WALLY),
    boss(2, LEVEL_BEE),
    boss(2, LEVEL_PIRATE),
    boss(2, LEVEL_SALLY),
    boss(2, LEVEL_MOUSE),
    boss(2, LEVEL_ROBOT),
    boss(2, LEVEL_MERMAID),
    boss(2, LEVEL_TRAIN),
    boss(3, LEVEL_KING_DICE),
    boss(3, LEVEL_DEVIL),
];

/// Los jefes de un modo, en orden. En PSP salta al Rey Dado mientras el palacio no este ahi (`ISLAS_2_3`).
fn route(mode: u8) -> impl Iterator<Item = &'static Boss> {
    BOSSES
        .iter()
        .filter(move |b| mode == RUSH_ALL || b.isle == mode)
        .filter(|b| b.level != LEVEL_KING_DICE || dice_palace::ported(b.level))
}

/// La guarda la plataforma entre un nivel y otro (`#[repr(C)]`, sin punteros). Espejo en `shared/ffi_rush.h`.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct RushRun {
    /// Segundos de pelea de cada jefe, en el orden de `rush_route`. El Rey Dado suma tablero y minijefes.
    pub splits: [f32; RUSH_MAX_BOSSES],
    pub super_meter: f32,
    pub hub: Hub,
    pub parries: u16,
    pub supers: u16,
    /// Vidas perdidas, contando cada nivel por separado (un corazon del tablero compensa un golpe).
    pub hits: u16,
    pub mode: u8,
    pub difficulty: u8,
    /// Jefe en curso, contando desde 0 en `rush_route`.
    pub boss: u8,
    /// Vida con la que se entra al siguiente nivel (0 = aun no se ha jugado ninguno).
    pub hp: u8,
    /// Minijefe del palacio que toca (0 = el tablero).
    pub mini: u8,
    /// `RUSH_*`: lo ultimo que devolvio `rush_leave`.
    pub status: u8,
    /// Entre `rush_enter` y el final de esa pelea.
    pub inside: bool,
    /// Se acaba de ganar una vida por cambiar de isla; dura hasta el final de la pelea siguiente.
    pub extra_life: bool,
    pub pad: [u8; 2],
}

const _: () = assert!(core::mem::size_of::<RushRun>() == 116);

impl RushRun {
    pub fn new(mode: u8, difficulty: u8, seed: u32) -> RushRun {
        RushRun {
            splits: [0.0; RUSH_MAX_BOSSES],
            super_meter: 0.0,
            hub: Hub::new(&mut (seed | 1)),
            parries: 0,
            supers: 0,
            hits: 0,
            mode: mode.min(RUSH_ALL),
            difficulty: difficulty.min(DIFF_HARD),
            boss: 0,
            hp: 0,
            mini: 0,
            status: RUSH_NEXT,
            inside: false,
            extra_life: false,
            pad: [0; 2],
        }
    }

    pub fn level(&self) -> u8 {
        if matches!(self.status, RUSH_WON | RUSH_LOST) {
            return RUSH_NO_LEVEL;
        }
        if self.mini != 0 {
            return self.mini;
        }
        route(self.mode).nth(self.boss as usize).map_or(RUSH_NO_LEVEL, |b| b.level)
    }

    /// Va despues de poner armas y amuleto: la primera pelea se queda con la vida que ellos dan.
    pub fn enter(&mut self, state: &mut GameState) {
        if dice_palace::is_palace(state.level_id) {
            self.hub.enter(state);
        }
        if self.hp == 0 {
            self.hp = state.hp.clamp(1, RUSH_MAX_HP) as u8;
        } else {
            set_start_hp(state, self.hp as i32);
            state.super_meter = self.super_meter;
        }
        self.inside = true;
        self.status = RUSH_PLAYING;
    }

    pub fn leave(&mut self, state: &GameState) -> u8 {
        if !self.inside {
            return self.status;
        }
        let palace = dice_palace::is_palace(state.level_id);
        let mini = if palace && state.level_id == LEVEL_KING_DICE { dice_palace::court::next_level(state) } else { 0 };
        let dead = state.hp <= 0;
        if !dead && !state.level_won && mini == 0 {
            return RUSH_PLAYING;
        }
        self.inside = false;
        self.extra_life = false;
        self.splits[self.boss as usize] += state.fight_time;
        self.parries = self.parries.saturating_add(state.parries_count as u16);
        self.supers = self.supers.saturating_add(state.super_used as u16);
        self.hits = self.hits.saturating_add((self.hp as i32 - state.hp).max(0) as u16);
        self.hp = state.hp.clamp(0, RUSH_MAX_HP) as u8;
        self.super_meter = state.super_meter;
        if palace {
            self.hub.leave(state);
        }
        self.status = if dead {
            RUSH_LOST
        } else if mini != 0 || self.mini != 0 {
            self.mini = mini; // del tablero al minijefe, o de vuelta al tablero
            RUSH_NEXT
        } else {
            self.advance()
        };
        self.status
    }

    /// Cayo el jefe: el siguiente, con una vida mas si esta en otra isla.
    fn advance(&mut self) -> u8 {
        let mut rest = route(self.mode).skip(self.boss as usize);
        let (beaten, next) = (rest.next(), rest.next());
        let Some(next) = next else { return RUSH_WON };
        self.boss += 1;
        if beaten.is_some_and(|b| b.isle != next.isle) && (self.hp as i32) < RUSH_MAX_HP {
            self.hp += 1;
            self.extra_life = true;
        }
        RUSH_NEXT
    }
}

/// Empieza un boss rush (`RUSH_ISLE_*` o `RUSH_ALL`), tambien al reintentar.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rush_reset(run: *mut RushRun, mode: u8, difficulty: u8, seed: u32) {
    if !run.is_null() {
        unsafe { run.write(RushRun::new(mode, difficulty, seed)) };
    }
}

/// `LEVEL_*` que toca cargar, o `RUSH_NO_LEVEL`.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rush_level(run: *const RushRun) -> u8 {
    unsafe { run.as_ref() }.map_or(RUSH_NO_LEVEL, RushRun::level)
}

/// Pone en un nivel recien iniciado la vida y las cartas con las que se llega.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rush_enter(state: *mut GameState, run: *mut RushRun) {
    if !state.is_null() && !run.is_null() {
        unsafe { &mut *run }.enter(unsafe { &mut *state });
    }
}

/// `RUSH_PLAYING` mientras la pelea siga. Al acabar la apunta una sola vez y devuelve que sigue.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rush_leave(state: *const GameState, run: *mut RushRun) -> u8 {
    if state.is_null() || run.is_null() {
        return RUSH_PLAYING;
    }
    unsafe { &mut *run }.leave(unsafe { &*state })
}

/// Copia los niveles de un modo, en orden (hasta `cap`), y devuelve cuantos son. Para el menu y los resultados.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn rush_route(mode: u8, out: *mut u8, cap: u32) -> u32 {
    let mut n = 0;
    for b in route(mode.min(RUSH_ALL)) {
        if !out.is_null() && n < cap {
            unsafe { out.add(n as usize).write(b.level) };
        }
        n += 1;
    }
    n
}
