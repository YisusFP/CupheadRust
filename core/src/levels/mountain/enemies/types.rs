//! Tipos de las tablas generadas (data.rs) y piezas de corrutina que comparten los enemigos de Rugged Ridge.

pub struct ScaleDef {
    pub speed: f32,
    pub change: f32,
    pub off: (f32, f32),
    pub half: (f32, f32),
}

pub struct ElevatorDef {
    pub trigger_x: f32,
    pub start: (f32, f32),
    pub point_a: (f32, f32),
    pub speed: f32,
    pub time: f32,
}

pub struct MinerSpawnerDef {
    pub x: f32,
    pub y: f32,
    pub range: f32,
    pub death: (f32, f32),
    pub spawn: (f32, f32),
}

pub struct SatyrSpawnerDef {
    pub x: f32,
    pub y: f32,
    pub scroll: bool,
    pub range: f32,
    pub dirs: &'static [u8],
    pub delay: (f32, f32),
}

pub struct FlamerDef {
    pub x: f32,
    pub y: f32,
    pub loop_size: f32,
    /// startDelayRange.
    pub start: (f32, f32),
    /// _startDelay desde OnLevelStart; -1 = StartCondition.Instant (en Start).
    pub delay: f32,
    /// CircleCollider2D.enabled en la escena.
    pub col_on: bool,
}

pub struct FanDef {
    pub x: f32,
    pub y: f32,
    /// BoxCollider2D del FanBlow (centro y medios tamanos).
    pub blow: (f32, f32, f32, f32),
}

pub struct WallDef {
    pub x: f32,
    pub y: f32,
    pub scroll: bool,
    pub head: (f32, f32),
    pub trigger_x: f32,
    pub ground_y: f32,
    pub root: (f32, f32),
}

pub struct CyclopsDef {
    pub x: f32,
    pub y: f32,
    pub end_x: f32,
    pub mult: f32,
    pub off: (f32, f32),
    pub half: (f32, f32),
}

/// `yield return CupheadTime.WaitForSeconds(this, time)`: se consulta una vez por Update desde el mismo cuadro en que
/// arranca; el padre reanuda en el cuadro en que `t >= time` (Steam 233333: jugador en el triggerPoint en f1916 y
/// primer paso del elevador en f1970 = 54 cuadros de 0.9 s).
#[derive(Clone, Copy, Default)]
pub struct Delay {
    pub t: f32,
    pub time: f32,
}

impl Delay {
    pub fn new(time: f32) -> Delay {
        Delay { t: 0.0, time }
    }
    pub fn poll(&mut self, dt: f32) -> bool {
        // 1e-4: los pasos de 1/60 acumulan redondeo y Time.deltaTime tampoco es exacto
        if self.t < self.time - 1e-4 {
            self.t += dt;
            return false;
        }
        true
    }
}

/// Estado del Animator (capa base) y tiempo dentro del clip.
#[derive(Clone, Copy, Default)]
pub struct Anim {
    pub st: u8,
    pub t: f32,
}

impl Anim {
    pub fn play(&mut self, st: u8) {
        *self = Anim { st, t: 0.0 };
    }
    /// Avanza; true si en este paso cruzo el final del clip (exitTime 1). El sobrante queda en `t`.
    pub fn step(&mut self, len: f32, dt: f32) -> bool {
        self.t += dt;
        if self.t >= len - 1e-4 {
            self.t = (self.t - len).max(0.0);
            return true;
        }
        false
    }
}

/// Un Animation Event en `at` se dispara en el paso que lleva el clip de `t - dt` a `t`.
pub fn fires(at: f32, t: f32, dt: f32) -> bool {
    t >= at - 1e-4 && t - dt < at - 1e-4
}

/// EaseUtils.EaseInOutSine(0, 1, v).
pub fn in_out_sine(v: f32) -> f32 {
    0.5 - 0.5 * crate::math::cosf(core::f32::consts::PI * v)
}

pub fn lerp(a: f32, b: f32, v: f32) -> f32 {
    a + (b - a) * v.clamp(0.0, 1.0)
}
