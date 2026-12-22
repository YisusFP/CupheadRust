//! Plataforma movil de un solo sentido: la que sube y baja (flor), la que viaja con el jugador encima (ranas)
//! o la que se hunde bajo su peso, sin copiar `platforms_before_player` en cada jefe.
//!
//! Las reglas de aterrizaje son las de `LevelPlayerMotor.HandleRaycasts` que ya usan flor y ranas:
//! - el BoxCast de los pies mide 50 px y su contactOffset es 0.01, asi que la tapa sostiene al jugador mientras
//!   `|x - plat.x| <= half_w + 25.01`;
//! - acepta la tapa hasta 20 px por encima de los pies (`top <= feet_y + 20`), nunca desde abajo;
//! - el jugador que va montado hereda el movimiento de la plataforma (`carry_player`) y queda sobre la tapa.
//!
//! La plataforma solo se mueve con `move_to` (tween) y `step`; no hay `Vec`, y es `Copy`.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use crate::math::{cosf, sinf};
use crate::types::*;

/// Mitad del BoxCast de los pies (25 px) mas el contactOffset (0.01).
pub const LAND_REACH: f32 = 25.01;
/// La tapa cuenta hasta 20 px por encima de los pies.
pub const LAND_TOLERANCE: f32 = 20.0;

/// Curva de un tween de la plataforma (`EaseUtils`).
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
#[repr(u8)]
pub enum Ease {
    Linear,
    InOutSine,
    OutSine,
    InSine,
    OutBounce,
}

impl Ease {
    /// Avance suavizado para `p` en 0..=1.
    pub fn apply(self, p: f32) -> f32 {
        match self {
            Ease::Linear => p,
            Ease::InOutSine => -(cosf(core::f32::consts::PI * p) - 1.0) * 0.5,
            Ease::OutSine => sinf(p * core::f32::consts::FRAC_PI_2),
            Ease::InSine => 1.0 - cosf(p * core::f32::consts::FRAC_PI_2),
            Ease::OutBounce => {
                let (k, base) = if p < 1.0 / 2.75 {
                    (p, 0.0)
                } else if p < 2.0 / 2.75 {
                    (p - 1.5 / 2.75, 0.75)
                } else if p < 2.5 / 2.75 {
                    (p - 2.25 / 2.75, 0.9375)
                } else {
                    (p - 2.625 / 2.75, 0.984375)
                };
                7.5625 * k * k + base
            }
        }
    }
}

#[derive(Clone, Copy, Debug)]
pub struct MovingPlatform {
    pub x: f32,
    /// Altura de la tapa sin hundimiento.
    pub y: f32,
    pub half_w: f32,
    /// Hundimiento actual (px hacia abajo) por el peso del jugador.
    pub sag: f32,
    /// Hundimiento maximo con jugador encima (0 = no se hunde) y su velocidad (px/s).
    pub sag_depth: f32,
    pub sag_speed: f32,
    prev_x: f32,
    prev_y: f32,
    from: (f32, f32),
    to: (f32, f32),
    t: f32,
    dur: f32,
    ease: Ease,
}

impl MovingPlatform {
    pub const fn new(x: f32, y: f32, half_w: f32) -> Self {
        MovingPlatform {
            x,
            y,
            half_w,
            sag: 0.0,
            sag_depth: 0.0,
            sag_speed: 0.0,
            prev_x: x,
            prev_y: y,
            from: (x, y),
            to: (x, y),
            t: 0.0,
            dur: 0.0,
            ease: Ease::Linear,
        }
    }

    /// Construye una plataforma ya desplazada en `(dx, dy)` respecto del cuadro anterior (para `Rider`).
    pub const fn with_delta(x: f32, y: f32, half_w: f32, dx: f32, dy: f32) -> Self {
        MovingPlatform {
            x,
            y,
            half_w,
            sag: 0.0,
            sag_depth: 0.0,
            sag_speed: 0.0,
            prev_x: x - dx,
            prev_y: y - dy,
            from: (x, y),
            to: (x, y),
            t: 0.0,
            dur: 0.0,
            ease: Ease::Linear,
        }
    }

    /// Hace que la plataforma se hunda hasta `depth` px con alguien encima, a `speed` px/s (y se recupere igual).
    pub const fn with_sag(mut self, depth: f32, speed: f32) -> Self {
        self.sag_depth = depth;
        self.sag_speed = speed;
        self
    }

    /// Viaja a (`x`, `y`) en `secs` con la curva `ease`. Con `secs <= 0` aparece ahi sin arrastrar a nadie.
    pub fn move_to(&mut self, x: f32, y: f32, secs: f32, ease: Ease) {
        if secs <= 0.0 {
            (self.x, self.y) = (x, y);
            (self.prev_x, self.prev_y) = (x, y);
            self.dur = 0.0;
            return;
        }
        self.from = (self.x, self.y);
        self.to = (x, y);
        self.t = 0.0;
        self.dur = secs;
        self.ease = ease;
    }

    /// Hay un tween en curso.
    pub fn moving(&self) -> bool {
        self.dur > 0.0
    }

    /// Avanza el tween un cuadro. Al llegar se clava en el destino exacto.
    pub fn step(&mut self, dt: f32) {
        self.prev_x = self.x;
        self.prev_y = self.y;
        if self.dur <= 0.0 {
            return;
        }
        self.t += dt;
        if self.t >= self.dur {
            (self.x, self.y) = self.to;
            self.dur = 0.0;
        } else {
            let k = self.ease.apply(self.t / self.dur);
            self.x = self.from.0 + (self.to.0 - self.from.0) * k;
            self.y = self.from.1 + (self.to.1 - self.from.1) * k;
        }
    }

    /// Cuanto se movio la plataforma en el ultimo `step` (lo que hereda quien va encima).
    pub fn delta(&self) -> (f32, f32) {
        (self.x - self.prev_x, self.y - self.prev_y)
    }

    /// Altura de la tapa, con el hundimiento incluido.
    pub fn top_y(&self) -> f32 {
        self.y - self.sag
    }

    /// El jugador esta a la altura de la tapa y dentro de su alcance horizontal.
    pub fn in_reach(&self, px: f32) -> bool {
        (px - self.x).abs() <= self.half_w + LAND_REACH
    }

    /// Plataforma de un solo sentido: devuelve la altura de la tapa si sostiene al jugador (`px`, pies en `feet_y`),
    /// o `None` si esta fuera de alcance o la tapa queda a mas de 20 px por encima de sus pies (pasa desde abajo).
    pub fn try_land(&self, px: f32, feet_y: f32) -> Option<f32> {
        let top = self.top_y();
        (self.in_reach(px) && top <= feet_y + LAND_TOLERANCE).then_some(top)
    }

    /// El jugador va montado: hereda el movimiento horizontal y queda sobre la tapa (suelo y pies).
    pub fn carry_player(&self, state: &mut GameState) {
        let top = self.top_y();
        state.x += self.delta().0;
        state.y = top;
        state.ground_y = top;
    }

    /// Hundimiento por peso: baja hacia `sag_depth` mientras haya `rider` y sube de vuelta cuando se va.
    pub fn step_sag(&mut self, dt: f32, rider: bool) {
        if self.sag_depth <= 0.0 {
            self.sag = 0.0;
            return;
        }
        let target = if rider { self.sag_depth } else { 0.0 };
        let max_move = self.sag_speed * dt;
        self.sag += (target - self.sag).clamp(-max_move, max_move);
    }
}

/// Entrada en un [`PlatformStream`].
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct StreamPlatform {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub dx: f32,
    pub dy: f32,
}

impl super::pool::Slot for StreamPlatform {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

/// Flujo continuo de plataformas de un solo sentido que se desplazan a velocidad constante y mueren al salir.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PlatformStream<const N: usize> {
    pub pool: super::pool::Pool<StreamPlatform, N>,
}

impl<const N: usize> Default for PlatformStream<N> {
    fn default() -> Self {
        Self::new()
    }
}

impl<const N: usize> PlatformStream<N> {
    pub fn new() -> Self {
        PlatformStream { pool: super::pool::Pool::default() }
    }

    pub fn spawn(&mut self, x: f32, y: f32, half_w: f32) -> Option<usize> {
        self.pool.add(StreamPlatform { alive: true, x, y, half_w, dx: 0.0, dy: 0.0 })
    }

    /// Mueve todas las plataformas vivas en `x` (`speed * dt`) y borra las que pasen `|x| >= despawn_abs_x`.
    pub fn step(&mut self, speed: f32, dt: f32, despawn_abs_x: f32) {
        let dx = speed * dt;
        let sign = if dx >= 0.0 { 1.0 } else { -1.0 };
        for p in self.pool.active_mut().iter_mut().filter(|p| p.alive) {
            p.x += dx;
            p.dx = dx;
            p.dy = 0.0;
            if p.x * sign >= despawn_abs_x {
                p.alive = false;
            }
        }
    }

    pub fn surface(&self, i: usize) -> Option<MovingPlatform> {
        let p = self.pool.all().get(i)?;
        p.alive.then(|| MovingPlatform::with_delta(p.x, p.y, p.half_w, p.dx, p.dy))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn tween_lands_exactly_and_delta_adds_up() {
        let mut p = MovingPlatform::new(0.0, -100.0, 90.0);
        p.move_to(300.0, 20.0, 1.0, Ease::InOutSine);
        assert!(p.moving());
        let (mut sx, mut sy, mut prev) = (0.0, 0.0, -1.0f32);
        let mut steps = 0;
        while p.moving() {
            p.step(1.0 / 60.0);
            let (dx, dy) = p.delta();
            sx += dx;
            sy += dy;
            assert!(p.x >= prev, "x debe ser monotono");
            prev = p.x;
            steps += 1;
        }
        assert_eq!((p.x, p.y), (300.0, 20.0));
        assert!((sx - 300.0).abs() < 1e-3 && (sy - 120.0).abs() < 1e-3, "{sx} {sy}");
        assert!((60..=62).contains(&steps), "steps={steps}");
        p.step(1.0 / 60.0);
        assert_eq!(p.delta(), (0.0, 0.0));
    }

    #[test]
    fn easings_hit_their_endpoints_and_midpoint() {
        for e in [Ease::Linear, Ease::InOutSine, Ease::OutSine, Ease::InSine, Ease::OutBounce] {
            assert!(e.apply(0.0).abs() < 1e-6 && (e.apply(1.0) - 1.0).abs() < 1e-5, "{e:?}");
        }
        assert!((Ease::InOutSine.apply(0.5) - 0.5).abs() < 1e-6);
        assert!(Ease::OutSine.apply(0.5) > 0.7);
        assert!(Ease::InSine.apply(0.5) < 0.3);
        assert!(Ease::OutBounce.apply(0.5) > 0.75);
    }

    #[test]
    fn platform_stream_scrolls_and_despawns() {
        let mut st: PlatformStream<4> = PlatformStream::new();
        st.spawn(0.0, -100.0, 80.0);
        st.step(200.0, 1.0, 500.0);
        let p = st.surface(0).expect("sigue viva");
        assert_eq!((p.x, p.delta()), (200.0, (200.0, 0.0)));
        st.step(400.0, 1.0, 500.0);
        assert!(st.surface(0).is_none());
    }

    #[test]
    fn teleport_drags_nobody() {
        let mut p = MovingPlatform::new(10.0, 0.0, 50.0);
        p.move_to(500.0, 40.0, 0.0, Ease::Linear);
        p.step(1.0 / 60.0);
        assert_eq!((p.x, p.y, p.delta()), (500.0, 40.0, (0.0, 0.0)));
    }

    #[test]
    fn one_way_landing_reach_and_tolerance() {
        let p = MovingPlatform::new(100.0, -150.0, 90.0);
        // dentro del alcance: half_w + 25.01 = 115.01
        assert_eq!(p.try_land(100.0 + 115.0, -140.0), Some(-150.0));
        assert_eq!(p.try_land(100.0 + 115.02, -140.0), None);
        // los pies pueden estar hasta 20 px por debajo de la tapa... (top <= feet + 20)
        assert_eq!(p.try_land(100.0, -170.0), Some(-150.0));
        // ...pero mas abajo la plataforma se atraviesa desde abajo
        assert_eq!(p.try_land(100.0, -170.5), None);
        // de pie encima o cayendo desde arriba siempre cuenta
        assert_eq!(p.try_land(100.0, 200.0), Some(-150.0));
    }

    #[test]
    fn carry_player_follows_the_platform_and_sag_lowers_the_top() {
        let mut s = crate::levels::boss::test_state(3);
        let mut p = MovingPlatform::new(0.0, -100.0, 80.0).with_sag(12.0, 60.0);
        s.x = 10.0;
        p.move_to(60.0, -100.0, 1.0, Ease::Linear);
        for _ in 0..30 {
            p.step(1.0 / 60.0);
            p.step_sag(1.0 / 60.0, true);
            p.carry_player(&mut s);
        }
        // media tween: x de la plataforma ~30, el jugador recorrio lo mismo
        assert!((s.x - 40.0).abs() < 0.01, "x={}", s.x);
        assert!((p.sag - 12.0).abs() < 1e-4, "sag={}", p.sag);
        assert_eq!((s.y, s.ground_y), (p.top_y(), p.top_y()));
        assert!(p.top_y() < -100.0);
        // sin jugador vuelve arriba
        for _ in 0..60 {
            p.step_sag(1.0 / 60.0, false);
        }
        assert_eq!(p.sag, 0.0);
        // una plataforma sin hundimiento nunca se mueve
        let mut q = MovingPlatform::new(0.0, 0.0, 10.0);
        q.step_sag(1.0, true);
        assert_eq!(q.top_y(), 0.0);
    }
}
