//! Reloj de una tabla de la linea de tiempo: cuando le toca a cada casilla en el tiempo local de la fase.
//! La usan por igual disparadores, movimientos, haces, esbirros y avisos.

/// Proximo instante de cada una de las `N` casillas (infinito = apagada).
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Timeline<const N: usize> {
    next: [f32; N],
}

impl<const N: usize> Timeline<N> {
    /// Nada pendiente.
    pub const OFF: Self = Timeline { next: [f32::INFINITY; N] };

    /// Arma las casillas de la fase `phase` y apaga las demas. `items` da (`phase_mask`, `at_time`) en orden.
    pub fn arm(&mut self, phase: u8, items: impl Iterator<Item = (u8, f32)>) {
        *self = Self::OFF;
        for (next, (mask, at)) in self.next.iter_mut().zip(items) {
            if in_phase(mask, phase) {
                *next = at;
            }
        }
    }

    /// Le toca a la casilla `i` en el tiempo `now`: la programa de nuevo dentro de `repeat` (0 = no vuelve).
    pub fn take(&mut self, i: usize, now: f32, repeat: f32) -> bool {
        if now < self.next[i] {
            return false;
        }
        self.next[i] = if repeat > 0.0 { self.next[i] + repeat } else { f32::INFINITY };
        true
    }
}

/// El bit de la fase esta encendido en la mascara.
pub fn in_phase(mask: u8, phase: u8) -> bool {
    (mask >> phase.min(7)) & 1 == 1
}
