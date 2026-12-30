//! Plataformas que bajan sin parar (`BeeLevelPlatforms`), miel (foso) y como el jugador se sube y se baja.
//!
//! Cuatro grupos separados 455 px; cada uno tiene dos filas y su copia 230 px mas abajo (16 filas en total,
//! cada 115/110 px). Al pasar de y = -1710 el grupo vuelve arriba y le faltan plataformas al azar.
//! Calibrado: la fila del jugador esta en y = -75 (tapa -72.5) y baja segun
//! `y(f) = y0 - v/60 · Σ(1 - (119/120)^k)` (222556: 494.79@6, 473.94@60, -306.34@600).
//!
//! Candidato a subir a LevelKit: `before_player`/`after_player`/`drop_through` con `Rider` + `Pit` (igual que en Grim).
use super::super::pit;
use super::super::rider::leave_ground;
use super::*;

/// `LevelPit` de `scene_level_bee.unity` (la miel).
pub const PIT_Y: f32 = -438.0;
const GROUP_SPAN: f32 = 455.0;
/// `MIN_Y` (-800 local) en coordenadas del mundo (222556: saltan 1820 px en f324 y f600).
const WRAP_Y: f32 = -1710.0;
const GROUPS: usize = 4;
pub const ROWS: usize = 16;
pub const PER_ROW: usize = 4;
pub const N_PLATFORMS: usize = ROWS * PER_ROW;
/// Centros (x, medio ancho) de las filas de cuatro y de tres plataformas.
const ODD_ROW: [(f32, f32); 4] = [(-613.0, 72.0), (-205.0, 70.0), (205.0, 70.0), (613.0, 72.0)];
const EVEN_ROW: [(f32, f32); 4] = [(-405.0, 72.5), (0.0, 67.5), (405.0, 72.5), (0.0, 0.0)];
/// Centros de los colliders en el cuadro 0, de arriba abajo, del grupo 0 (222556).
const ROW_Y: [f32; 4] = [950.0, 835.0, 720.0, 605.0];
const TOP: f32 = 2.5;

/// Grupos que bajan: desplazamiento comun y huecos de cada fila.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Platforms {
    /// Cuanto bajo todo desde el inicio, dentro de la vuelta de cada grupo.
    drop: [f32; GROUPS],
    /// Bit `col` puesto = esa plataforma no esta.
    holes: [u8; ROWS],
    /// Columna que se quito la ultima vez (`lastPlatform`).
    last: u8,
    /// Vueltas dadas por cada grupo (el dibujo cambia el panal con cada una).
    pub turns: [u8; GROUPS],
    /// Velocidad actual y a la que tiende (px/s; negativa sube).
    pub speed: f32,
    pub target: f32,
    /// Movimiento del ultimo cuadro.
    pub dy: f32,
}

impl Platforms {
    pub fn new(target: f32) -> Self {
        Platforms { drop: [0.0; GROUPS], holes: [0; ROWS], last: 0, turns: [0; GROUPS], speed: 0.0, target, dy: 0.0 }
    }

    pub fn step(&mut self, missing: u8, rng: &mut u32, dt: f32) {
        self.speed += (self.target - self.speed) * (0.5 * dt).min(1.0);
        self.dy = -self.speed * dt;
        for g in 0..GROUPS {
            self.drop[g] -= self.dy;
            let at = -GROUP_SPAN * g as f32 - self.drop[g];
            if at < WRAP_Y {
                self.drop[g] -= GROUP_SPAN * GROUPS as f32;
                self.randomize(g, missing, rng);
            } else if at > WRAP_Y + GROUP_SPAN * GROUPS as f32 {
                // con el avion la pantalla sube: el grupo reaparece abajo
                self.drop[g] += GROUP_SPAN * GROUPS as f32;
                self.randomize(g, missing, rng);
            }
        }
    }

    /// `Randomize`: cada fila del grupo pierde `missing` plataformas, sin juntar huecos en el mismo borde.
    fn randomize(&mut self, group: usize, missing: u8, rng: &mut u32) {
        self.turns[group] = self.turns[group].wrapping_add(1);
        for row in group * 4..group * 4 + 4 {
            let n = if row % 2 == 0 { 4 } else { 3 };
            let mut mask = 0u8;
            for _ in 0..missing {
                if n - mask.count_ones() as i32 <= 1 {
                    break;
                }
                let at = rand_int(rng, 0, n) as u8;
                if (at == 0 && self.last == 0) || (at == 3 && self.last == 2) {
                    break;
                }
                mask |= 1 << at;
                self.last = at;
            }
            self.holes[row] = mask;
        }
    }

    /// (x, tapa, medio ancho) de la plataforma `i`, si esta.
    pub fn at(&self, i: usize) -> Option<(f32, f32, f32)> {
        if i >= N_PLATFORMS {
            return None;
        }
        let (row, col) = (i / PER_ROW, i % PER_ROW);
        let (x, hw) = if row % 2 == 0 { ODD_ROW[col] } else { EVEN_ROW[col] };
        if hw <= 0.0 || self.holes[row] & (1 << col) != 0 {
            return None;
        }
        let group = row / 4;
        let y = ROW_Y[row % 4] - GROUP_SPAN * group as f32 - self.drop[group];
        Some((x, y + TOP, hw))
    }

    /// Cuanto se ha movido el grupo `g` respecto de su altura inicial relativa al primero.
    pub fn origin(&self, g: usize) -> f32 {
        -GROUP_SPAN * g as f32 - self.drop[g]
    }

    fn surface(&self, i: usize, px: f32) -> Option<MovingPlatform> {
        let (x, top, hw) = self.at(i)?;
        // No dejar que una plataforma subiendo saque al jugador por arriba de la camara (+360).
        if top > 280.0 {
            return None;
        }
        let p = MovingPlatform::with_delta(x, top, hw, 0.0, self.dy);
        p.in_reach(px).then_some(p)
    }
}

impl BeeState {
    pub(super) fn before_player(&mut self, state: &mut GameState) {
        let floor = floor_y();
        // el motor llama a este enganche varias veces por cuadro; la miel se revisa solo la primera
        if core::mem::take(&mut self.pit_check) {
            if state.grounded && self.rider.riding(N_PLATFORMS).is_none() {
                leave_ground(state, floor);
            }
            if pit::before_player(state, PIT_Y) {
                self.rider.ignore = -1;
            }
        }
        let mut rider = self.rider;
        let x = state.x;
        rider.before_player(state, N_PLATFORMS, floor, |i| self.platforms.surface(i, x));
        self.rider = rider;
    }

    pub(super) fn after_player(&mut self, state: &mut GameState) {
        let mut rider = self.rider;
        let x = state.x;
        rider.after_player(state, N_PLATFORMS, floor_y(), |i| self.platforms.surface(i, x));
        self.rider = rider;
        // Mantener al jugador siempre dentro de la camara (evita salir por el techo o bordes).
        const MAX_PLAYER_Y: f32 = 255.0;
        if state.y > MAX_PLAYER_Y {
            state.y = MAX_PLAYER_Y;
            state.y_norm = state.y_norm.max(0.0);
            state.jump_holding = false;
        }
        state.x = state.x.clamp(state.cam_x - 620.0, state.cam_x + 620.0);
    }
}

/// `ground_y` cuando no hay plataforma debajo.
pub fn floor_y() -> f32 {
    pit::no_floor(PIT_Y)
}

/// El jugador esta parado sobre una plataforma.
#[allow(dead_code)] // lo llamara `player/update.rs`
pub fn can_drop_through(state: &GameState) -> bool {
    let g = game_ref(state);
    g.rider.can_drop_through(state, N_PLATFORMS, |i| g.platforms.surface(i, state.x))
}

/// Abajo + salto: atraviesa la plataforma hacia abajo.
#[allow(dead_code)] // lo llamara `player/update.rs`
pub fn drop_through(state: &mut GameState) {
    let mut rider = game_ref(state).rider;
    rider.drop_through(state, N_PLATFORMS, floor_y());
    game(state).rider = rider;
}

pub fn platforms_before_player(state: &mut GameState) {
    let mut g = *game(state);
    g.before_player(state);
    *game(state) = g;
}
