//! Piezas de corrutina compartidas por los enemigos del arbol.

/// `yield return CupheadTime.WaitForSeconds(this, time)`: waitForSeconds_cr suma Delta y cede mientras t < time; su
/// primera vuelta corre en el cuadro en que se pide y el padre sigue en el mismo cuadro en que el hijo termina
/// (Steam con el deltaTime real de cada cuadro: aviso del Woodpecker de 0.4 s = 24 cuadros, 144823 f221 -> f245).
/// Con time = 0 el padre sigue en el cuadro siguiente.
#[derive(Clone, Copy, Default)]
pub struct UWait {
    pub t: f32,
    pub time: f32,
}

impl UWait {
    pub fn start(time: f32, dt: f32) -> UWait {
        UWait { t: dt, time }
    }
    /// Una vuelta mas del hijo: true = termino y el padre sigue en este cuadro.
    pub fn poll(&mut self, dt: f32) -> bool {
        if self.t < self.time {
            self.t += dt;
            false
        } else {
            true
        }
    }
}
