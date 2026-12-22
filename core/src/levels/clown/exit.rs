//! Entre una fase y otra: el jefe que se va, y el que llega. Mientras tanto no recibe dano ni lastima.
use super::*;

/// Segundos entre que termina una fase y el jefe de la siguiente se puede golpear (Steam: 446, 214 y 776 cuadros).
const EXIT_SECS: [f32; 3] = [7.43, 3.56, 12.93];

impl ClownState {
    /// Fin de la fase: el jefe deja de recibir dano y sale de escena. `enter` lo releva al acabar `exit`.
    pub(super) fn start_exit(&mut self) {
        self.exit = EXIT_SECS[self.stage as usize];
        self.from = (self.x, self.y);
        self.script.clear();
    }

    /// Un cuadro de la salida: el jefe que se va y, si ya toca, el que llega.
    pub(super) fn step_exit(&mut self, dt: f32, rng: &mut u32) {
        self.exit -= dt;
        if self.exit <= 0.0 {
            self.enter(self.stage + 1, rng);
            return;
        }
        let t = EXIT_SECS[self.stage as usize] - self.exit;
        let ease = |from: f32, to: f32, u: f32| from + (to - from) * Ease::InOutSine.apply(u.clamp(0.0, 1.0));
        // clown_fall_cr: 300 px/s a la izquierda y 100 px/s mas de caida cada cuadro
        let fall = |(x, y): (f32, f32), u: f32| (x - 300.0 * u.max(0.0), y - 3000.0 * u.max(0.0) * u.max(0.0));
        let (x0, y0) = self.from;
        (self.x, self.y) = match self.stage {
            CAR if t < 2.1 => fall(self.from, t - 1.0),
            CAR => (balloon::REST.0, ease(balloon::REST.1 - 1260.0, balloon::REST.1, (t - 2.1) / RISE_SECS)),
            // head_death_cr: un segundo quieta, baja 50 px, espera y sale volando cada vez mas rapido
            BALLOON if t < 2.3 => (x0, ease(y0, balloon::REST.1 - 50.0, t - 1.0)),
            BALLOON => (x0, balloon::REST.1 - 50.0 + 200.0 * (t - 2.3) + 450.0 * (t - 2.3) * (t - 2.3)),
            // horse_death_cr: se esconde arriba, baja al centro y suelta a Beppi
            _ if t < 4.0 => (x0, ease(y0, horse::HIDDEN_Y, (t - 1.0) / 3.0)),
            _ if t < 9.0 => (0.0, ease(horse::HIDDEN_Y, 250.0, (t - 4.75) / 3.0)),
            _ => fall((0.0, 250.0), t - 9.0),
        };
    }
}
