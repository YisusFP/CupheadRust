//! Entre una fase y otra: el jefe que se va, y el que llega. Mientras tanto no recibe dano ni lastima.
use super::super::seq::{UNITY_DT, uwait};
use super::*;

/// Cuadros entre que termina una fase y el jefe de la siguiente se puede golpear (Steam, sin los 11 de la pausa de un parry
/// que cayo en la ultima: 957 -> 1400, 1663 -> 1877 y 2421 -> 3197).
const EXIT_TICKS: [u16; 3] = [443, 214, 765];

/// El coche: cuando cae (`end_bumper_car_cr`), y cuando ya no esta y empieza a subir el tanque.
const CAR_FALLS: u16 = 43;
const TANK_RISES: u16 = 68;
/// De donde sube: 10 px a la derecha y 807 abajo de su lugar (Steam 1008..1326).
const TANK_BELOW: (f32, f32) = (10.0, 807.0);
/// La cabeza: un segundo quieta, uno bajando y 0.3 s antes de salir volando.
const HEAD_DIPS: u16 = 61;
const HEAD_FLIES: u16 = 140;
/// El caballo: se esconde, baja al centro, suelta a Beppi (`clown_horse_clown_death_fall`) y Beppi cae.
const HORSE_HIDES: u16 = 61;
const HORSE_CENTERS: u16 = 242;
const HORSE_RETURNS: u16 = 288;
const HORSE_STOPS: u16 = 469;
const RIDER_FALLS: u16 = 582;

/// `LevelBossDeathExploder` de la cabeza y del caballo: una explosion cada 0.3 s hasta `end`, a la izquierda o debajo de
/// un punto (`Random.Range(-1, 1)` entero solo da -1 y 0).
struct Bursts {
    offset: (f32, f32),
    radius: f32,
    end: u16,
}
const BURST_EVERY: f32 = 0.3;
const BURSTS: [Option<Bursts>; 3] = [
    None, // el coche solo se cae
    Some(Bursts { offset: (-5.95, 126.27), radius: 132.74, end: EXIT_TICKS[1] }),
    Some(Bursts { offset: (28.66, -140.48), radius: 100.0, end: HORSE_STOPS }),
];

/// Un punto que cae 100 px/s mas rapido en cada cuadro mientras se va 300 px/s a la izquierda (`n` cuadros).
fn fall((x, y): (f32, f32), n: f32) -> (f32, f32) {
    (x - 5.0 * n, y - (100.0 / 60.0) * 0.5 * n * (n - 1.0))
}

impl ClownState {
    /// Fin de la fase: el jefe deja de recibir dano y sale de escena. `enter` lo releva al acabar `exit`.
    pub(super) fn start_exit(&mut self) {
        self.exit = EXIT_TICKS[self.stage as usize] as f32 * UNITY_DT;
        self.from = (self.x, self.y);
        self.burst = 0.0;
        self.script.clear();
    }

    /// Cuadros que lleva la salida.
    fn exit_tick(&self) -> u16 {
        EXIT_TICKS[self.stage as usize].saturating_sub(ticks(self.exit))
    }

    /// `Object.Destroy` del coche: ya no manda patos.
    pub(super) fn car_gone(&self) -> bool {
        self.exit > 0.0 && self.exit_tick() >= TANK_RISES
    }

    /// Un cuadro de la salida: el jefe que se va y, si ya toca, el que llega.
    pub(super) fn step_exit(&mut self, dt: f32, rng: &mut u32) {
        self.exit -= dt;
        if self.exit <= TICK_EPS {
            self.enter(self.stage + 1, rng);
            return;
        }
        let k = self.exit_tick();
        // avance de un `while (t < time)` que empezo en el cuadro `from`
        let over = |from: u16, secs: f32| (k.saturating_sub(from) as f32 / (60.0 * secs)).min(1.0);
        let ease = |from: f32, to: f32, u: f32| from + (to - from) * Ease::InOutSine.apply(u);
        let since = |from: u16| (k + 1).saturating_sub(from) as f32;
        let (x0, y0) = self.from;
        let rest = balloon::REST;
        (self.x, self.y) = match self.stage {
            CAR if k < CAR_FALLS => self.from,
            CAR if k < TANK_RISES => fall(self.from, since(CAR_FALLS)),
            CAR => {
                let u = over(TANK_RISES, RISE_SECS);
                (ease(rest.0 + TANK_BELOW.0, rest.0, u), ease(rest.1 - TANK_BELOW.1, rest.1, u))
            }
            BALLOON if k < HEAD_FLIES => (x0, ease(y0, rest.1 - 50.0, over(HEAD_DIPS, 1.0))),
            BALLOON => {
                // `heliumMoveSpeed`, y 15 px/s mas en cada cuadro
                let n = since(HEAD_FLIES);
                (x0, rest.1 - 50.0 + (200.0 * n + 7.5 * n * (n + 1.0)) / 60.0)
            }
            _ if k < HORSE_CENTERS => (x0, ease(y0, horse::HIDDEN_Y, over(HORSE_HIDES, 3.0))),
            _ if k < RIDER_FALLS => (0.0, ease(horse::HIDDEN_Y, 250.0, over(HORSE_RETURNS, 3.0))),
            _ => fall((0.0, 250.0), since(RIDER_FALLS)),
        };
    }

    /// Las explosiones del que se va. Usan `vfx_rng`, asi que no cambian la pelea.
    pub(super) fn step_bursts(&mut self, state: &mut GameState, dt: f32) {
        let Some(Some(b)) = BURSTS.get(self.stage as usize) else { return };
        if self.exit <= 0.0 || self.exit_tick() > b.end {
            return;
        }
        self.burst -= dt;
        if self.burst > TICK_EPS {
            return;
        }
        self.burst += uwait(BURST_EVERY);
        let rng = &mut state.vfx_rng;
        let (dx, dy) = (-(rand_bool(rng) as u8 as f32), -(rand_bool(rng) as u8 as f32));
        let mut reach = 2.0 * b.radius * rand_range(rng, 0.0, 1.0);
        if dx * dy != 0.0 {
            reach *= core::f32::consts::FRAC_1_SQRT_2;
        }
        boom(state, self.x + b.offset.0 + dx * reach, self.y + b.offset.1 + dy * reach);
        crate::vfx::trigger_shake(state, 10.0, 0.40);
        state.enemy.hit_flash = flash_again(state.enemy.hit_flash);
    }
}
