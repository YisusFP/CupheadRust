//! Rugged Ridge en el Golden Master. El jugador se reproduce fila por fila como en los demas niveles; lo que depende de
//! `UnityEngine.Random` o del deltaTime de render se alinea con Steam dentro de un margen medido, y se cuenta:
//! - rugido del leon (MountainPlatformingLevelFan, espera al azar de 1.5 a 2.5 s): el viento empieza o acaba en otro
//!   cuadro, 350 / 60 px cada uno;
//! - balanza y elevador (tweens de Update bajo los pies);
//! - knock-up del pozo, que cuelga de la camara y tiembla (`sync_pit`);
//! - la caminata de salida, que en Steam no choca con el final del suelo.
use super::super::*;
use super::{TraceMeta, TraceRow};
use crate::levels::mountain as level;

const WIND: f32 = 350.0 / 60.0;
const WIND_DRIFT: f32 = 0.1; // lo que se acumula en mil cuadros empujado por el viento
const WIND_MAX: u32 = 120; // de 8 a 71 cuadros por traza; con muchos mas, el leon estaria mal
const SCALE: f32 = 2.05; // un cuadro de la balanza (233234 f268-f276)
const LIFT: f32 = 0.35; // donde acaba el tween del elevador (233333 f3434-f4176)
const PIT: f32 = 0.5; // sin las filas K de `_boss.csv`
const EXIT: f32 = 12.0;
/// Las balanzas estan antes de esta x; despues solo queda el elevador.
const SCALES_END: f32 = 9000.0;

/// La traza empieza en Level.Started: el nivel ya corrio durante los letreros.
pub(super) fn preroll(state: &mut GameState) {
    while state.intro_state != INTRO_STATE_FIGHT {
        game_update(state, &super::super::empty_input(), 1.0 / 60.0);
    }
}

/// LevelPit cuelga de la camara, que tiembla con UnityEngine.Random: el FixedUpdate de la fila f ve la camara que las
/// filas K guardan en f - 1 (233333: los rebotes de f5374 y f5380 estan a 6.652 px, como K 5373 y K 5379).
pub(super) fn sync_pit(state: &mut GameState, camera: Option<&(f32, f32)>) {
    if state.level_id == LEVEL_MOUNTAIN
        && let Some(&(_, y)) = camera
    {
        state.shake_y = y - level::camera_pos(state).1;
    }
}

#[derive(Default)]
pub(super) struct Absorb {
    wind: u32,
    platform: u32,
    pit: u32,
    exit: u32,
    pits: u16,
}

impl Absorb {
    pub(super) fn absorb(&mut self, meta: &TraceMeta, state: &mut GameState, row: &TraceRow) {
        if meta.level_id != LEVEL_MOUNTAIN {
            return;
        }
        let (dx, dy) = (row.x - state.x, row.y - state.y);
        let pit = level::pit_hits(state) != self.pits;
        self.pits = level::pit_hits(state);
        let (x_off, y_off) = (dx.abs() > meta.eps, dy.abs() > meta.eps);
        if !x_off && !y_off {
            return;
        }
        let (blow, platform) = level::wind_and_platform(state);
        let gust = dx.abs() < WIND_DRIFT || (dx.abs() - WIND).abs() < WIND_DRIFT;
        let count = if !y_off && blow && gust && self.wind < WIND_MAX {
            &mut self.wind
        } else if !x_off && state.grounded && dy.abs() <= if platform && state.x < SCALES_END { SCALE } else { LIFT } {
            &mut self.platform
        } else if !x_off && pit && dy.abs() <= PIT {
            &mut self.pit
        } else if !y_off && level::exit_state(state) == level::EXIT_WALKING && dx.abs() <= EXIT {
            &mut self.exit
        } else {
            return;
        };
        *count += 1;
        level::place_player(state, row.x, row.y);
    }

    pub(super) fn report(&self, name: &str) {
        if self.wind + self.platform + self.pit + self.exit > 0 {
            std::println!(
                "  {name}: alineado con Steam en {} cuadros por el viento, {} por balanza o elevador, {} por el pozo, {} a la salida",
                self.wind, self.platform, self.pit, self.exit
            );
        }
    }
}
