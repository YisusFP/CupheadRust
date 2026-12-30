//! Reloj del ataque en curso (la boca del caballo, la cara del carrusel), para que la vista sepa que animacion toca.

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub(super) struct Attack {
    /// Desde que empezo; negativo: lo que hace que acabo.
    pub(super) t: f32,
    left: f32,
}

impl Attack {
    pub(super) const IDLE: Attack = Attack { t: -100.0, left: 0.0 };

    /// Sigue atacando `secs` mas; si estaba quieto, empieza.
    pub(super) fn hold(&mut self, secs: f32) {
        if self.left <= 0.0 {
            self.t = 0.0;
        }
        self.left = secs;
    }

    /// Deja de atacar en este cuadro.
    pub(super) fn stop(&mut self) {
        (self.t, self.left) = (-1e-3, 0.0);
    }

    pub(super) fn step(&mut self, dt: f32) {
        if self.left <= 0.0 {
            self.t -= dt;
            return;
        }
        (self.t, self.left) = (self.t + dt, self.left - dt);
        if self.left <= 0.0 {
            self.t = -dt;
        }
    }
}
