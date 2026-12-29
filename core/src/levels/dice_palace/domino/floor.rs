//! El piso que corre (`DicePalaceDominoLevelFloor` y `ScrollingFloor`), sus picos y la pared del fondo (`MidGround/Wall`).
use super::*;

/// `resetPositionX`: lo que salta cada mitad del piso al salir.
const WRAP: f32 = 5616.0;
/// `DicePalaceDomino_FloorPrefab` y su copia, en x.
const START: [f32; 2] = [332.0, 3140.0];
/// Segundos entre `OnIntroEvent` y el arranque (`tileSpawn_cr`), y cuadros que tarda en llegar ese evento. Calibrado con
/// 000959, donde el piso da su primer paso 63 cuadros despues de `WALLOP!` (65 en las otras dos trazas).
const START_WAIT: f32 = 3.0;
const START_LATE: u16 = 3;

/// Grupos de picos de cada mitad (`DicePalaceDomino_SpikesPrefab`), en x desde ella.
pub const GROUPS: [f32; 6] = [-2949.26, -2481.0, -1855.0, -1702.0, -1236.0, -1076.0];
/// Los tres picos de un grupo: `Top`, `Mid` y `Btm`.
pub const TEETH: [f32; 3] = [0.0, 48.3, 98.1];
pub const SPIKES_Y: f32 = -268.65;
/// `BoxCollider2D` del grupo: desplazamiento y semiejes.
const SPIKES: (f32, f32, f32, f32) = (5.8, -9.49, 64.315, 25.0);
/// `RandomSpike.Update`: desde aqui se derriten.
pub const MELT_X: f32 = -410.0;

/// La pared: altura y semiejes.
const WALL: (f32, f32, f32) = (-11.494, 73.5, 394.75);

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Floor {
    /// `transform.position.x` de cada mitad.
    pub at: [f32; 2],
    /// Segundos del clip de `MidGround` (lo que se mueve al fondo, con la pared).
    pub mid_t: f32,
    pub speed: f32,
    /// Sorteo del dibujo de cada mitad: 18 bits son de los picos; el numero entero sirve de semilla para las 12 fichas
    /// (`RandomTile`, seis dibujos). Cambia al dar la vuelta.
    pub looks: [u32; 2],
    /// Cara de la pared cuando el motor recorto al jugador contra ella.
    wall: f32,
    /// Lo que el piso puede mover al jugador en este cuadro y lo que ya lo movio.
    ride: f32,
    pushed: f32,
    left: u16,
}

impl Floor {
    pub fn new(rng: &mut u32) -> Floor {
        Floor {
            at: START,
            mid_t: MINI_LEAD,
            speed: 0.0,
            looks: [crate::rng::next_rand(rng), crate::rng::next_rand(rng)],
            wall: -1000.0,
            ride: 0.0,
            pushed: 0.0,
            left: wait_frames(MINI_ON_INTRO - MINI_LEAD) + wait_frames(START_WAIT) + START_LATE,
        }
    }

    /// `tileSpawn_cr`, el `Update` de las dos mitades y el Animator de `MidGround`.
    pub fn step(&mut self, speed: f32, rng: &mut u32, dt: f32) {
        for (x, look) in self.at.iter_mut().zip(&mut self.looks) {
            *x -= self.speed * dt;
            if *x <= 0.0 {
                *x += WRAP;
                *look = crate::rng::next_rand(rng);
            }
        }
        self.mid_t = (self.mid_t + dt) % curves::WALL_LOOP;
        // las corrutinas van despues de `Update`: el piso arranca en el cuadro siguiente
        if self.left > 0 {
            self.left -= 1;
            if self.left == 0 {
                self.speed = speed;
            }
        }
    }

    /// La escena tardo `frames` cuadros mas en arrancar.
    #[cfg(test)]
    pub fn delay_start(&mut self, frames: u16) {
        self.left += frames;
    }

    /// Cada grupo de picos: mitad, numero y x.
    pub fn groups(&self) -> impl Iterator<Item = (usize, usize, f32)> + '_ {
        (0..2 * GROUPS.len()).map(|i| {
            let (half, n) = (i / GROUPS.len(), i % GROUPS.len());
            (half, n, self.at[half] + GROUPS[n])
        })
    }

    /// Dibujo (0 o 1) de un pico: `Top1`/`Top2`, `Mid1`/`Mid2` o `Btm1`/`Btm2`.
    pub fn look(&self, half: usize, group: usize, tooth: usize) -> u8 {
        (self.looks[half] >> (group * 3 + tooth) & 1) as u8
    }

    /// Cara de la pared que da a la arena.
    pub fn wall_edge(&self) -> f32 {
        curves::wall_x(self.mid_t) + WALL.1
    }

    /// Los picos o la pared lastiman a esta caja. La pared es solida: el jugador la toca, pero nunca queda dentro.
    pub fn hurts(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        let wall = x - hw <= self.wall + TOUCH && (y - WALL.0).abs() < hh + WALL.2;
        let (dx, dy, w, h) = SPIKES;
        wall || self.groups().any(|(.., at)| box_box(at + dx, SPIKES_Y + dy, w, h, x, y, hw, hh))
    }

    /// Los colliders de `hurts` que estan a la vista. La pared, de su cara hacia la izquierda.
    pub(super) fn shapes(&self, out: &mut Shapes) {
        const DEEP: f32 = 200.0;
        out.hurt((self.wall - DEEP, WALL.0, DEEP, WALL.2));
        let (dx, dy, w, h) = SPIKES;
        self.groups().filter(|(.., at)| at.abs() < 900.0).for_each(|(.., at)| out.hurt((at + dx, SPIKES_Y + dy, w, h)));
    }
}

/// `platforms_before_player`: la fuerza `Ground` de `AddForces`, justo antes del motor. Va aqui, y no despues como en
/// `funhouse`, para que las balas de este cuadro salgan de donde deja al jugador. Lo que el motor decida (saltar, empezar un
/// EX) lo corrige [`settle`].
pub fn platforms_before_player(state: &mut GameState) {
    let floor = &game_ref(state).floor;
    let step = floor.speed * UNITY_DT;
    // en el aire no empuja; durante la caida el motor vuelve a llamar aqui
    if step <= 0.0 || !state.grounded || state.hit_stun_timer > 0.0 {
        return;
    }
    // con un EX en curso el motor no llama a `Move`; el cuadro en que acaba ya si
    let pushed = if state.ex_timer > UNITY_DT { 0.0 } else { step };
    state.x -= pushed;
    let floor = &mut game(state).floor;
    (floor.ride, floor.pushed) = (step, pushed);
}

/// Despues del motor. `LevelPlayerMotor.Move` solo suma `GroundForce` si el jugador sigue en el suelo y sin EX ni super;
/// `ClampToBounds` lo deja pegado a la pared, que avanza y retrocede.
pub fn settle(state: &mut GameState) {
    let floor = &mut game(state).floor;
    floor.wall = floor.wall_edge();
    let (ride, pushed) = (core::mem::take(&mut floor.ride), core::mem::take(&mut floor.pushed));
    let least = floor.wall + PLAYER_HALF;
    if ride > 0.0 {
        let due = if state.grounded && state.ex_timer <= 0.0 { ride } else { 0.0 };
        if due != pushed {
            state.x += pushed - due;
        }
    }
    if state.hp > 0 {
        state.x = state.x.max(least);
    }
}
