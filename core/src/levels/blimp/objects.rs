//! Objetos de Hilda Berg: canoneros, proyectiles, estrellas, flechas, OVNIs, orbe de Geminis,
//! tornado, nubes y el generador de canoneros. Todo es plano para vivir en `GameState.level_data`.
use crate::animctl::Animator;
use crate::levels::hit_flash::HitFlash;

#[derive(Clone, Copy)]
pub struct Cloud {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
    pub kind: u8,
}

impl Cloud {
    pub const EMPTY: Cloud = Cloud { x: 0.0, y: 0.0, vx: 0.0, vy: 0.0, t: 9.0, kind: 0 };
}

/// Canonero (FlyingBlimpLevelEnemy): emerge desde x=740, se detiene, dispara y se va.
#[derive(Clone, Copy)]
pub struct Enemy {
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub stop_x: f32,
    pub t: f32,
    pub anim_t: f32,
    pub flash: f32,
    /// 0 ir al punto, 1 esperar disparo, 2 ataque, 3 volver, 4 muriendo
    pub state: u8,
    /// 0 Enemy_Idle, 1 Enemy_Turn, 2 Enemy_Attack, 3 Enemy_Explode
    pub anim: u8,
    pub variant: u8,
    pub active: bool,
    pub parry: bool,
    pub flip: bool,
    pub fired: bool,
}

impl Enemy {
    pub const EMPTY: Enemy = Enemy {
        x: 0.0,
        y: 0.0,
        hp: 0.0,
        stop_x: 0.0,
        t: 0.0,
        anim_t: 0.0,
        flash: 0.0,
        state: 0,
        anim: 0,
        variant: 0,
        active: false,
        parry: false,
        flip: false,
        fired: false,
    };
}

/// Proyectil puntual. kind: 0 bala de canon, 1 "HA" del disparo, 2 bala del orbe de Geminis,
/// 3 flecha grande de Sagitario.
#[derive(Clone, Copy)]
pub struct Shot {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub t: f32,
    pub kind: u8,
    pub variant: u8,
    pub parry: bool,
    pub active: bool,
    /// AbstractProjectile.hasBeenRendered (BasicProjectile.DestroyedAfterLeavingScreen).
    pub seen: bool,
}

impl Shot {
    pub const EMPTY: Shot = Shot {
        x: 0.0,
        y: 0.0,
        vx: 0.0,
        vy: 0.0,
        t: 0.0,
        kind: 0,
        variant: 0,
        parry: false,
        active: false,
        seen: false,
    };
}

/// Estrella de la luna (FlyingBlimpLevelStars). kind: 0=A, 1=B, 2=C, 3=Pink.
#[derive(Clone, Copy)]
pub struct Star {
    pub x: f32,
    pub y: f32,
    pub speed: f32,
    pub angle: f32,
    pub r: f32,
    pub kind: u8,
    pub flip: bool,
    pub active: bool,
    /// Tiempo desde Start (Animator del sprite y del hijo FlyingBlimp_StarFX).
    pub t: f32,
}

impl Star {
    pub const EMPTY: Star =
        Star { x: 0.0, y: 0.0, speed: 0.0, angle: 0.0, r: 0.0, kind: 0, flip: false, active: false, t: 0.0 };
}

/// Flecha teledirigida de Sagitario (FlyingBlimpLevelArrowProjectile / HomingProjectile).
#[derive(Clone, Copy)]
pub struct Arrow {
    pub x: f32,
    pub y: f32,
    pub dx: f32,
    pub dy: f32,
    pub launch_x: f32,
    pub launch_y: f32,
    pub speed: f32,
    pub hp: f32,
    pub flash: HitFlash,
    pub t: f32,
    pub death_t: f32,
    pub homing: bool,
    pub active: bool,
}

impl Arrow {
    pub const EMPTY: Arrow = Arrow {
        x: 0.0,
        y: 0.0,
        dx: 0.0,
        dy: 0.0,
        launch_x: 0.0,
        launch_y: 0.0,
        speed: 0.0,
        hp: 0.0,
        flash: HitFlash::NEW,
        t: 0.0,
        death_t: 0.0,
        homing: true,
        active: false,
    };
}

/// OVNI de la luna. state: 0 yendo al punto medio, 1 yendo arriba, 2 avanzando a la izquierda.
#[derive(Clone, Copy)]
pub struct Ufo {
    pub x: f32,
    pub y: f32,
    pub t: f32,
    pub beam_t: f32,
    /// Reloj del rayo. Con `beam_on`: segundos desde Continue (Warning -> Beam_Start, mezcla del collider,
    /// UFO_BEAM_BLEND). Tras End (`beam_ended`): segundos de beam_end (collider hasta UFO_BEAM_END_TIME y
    /// clip hasta UFO_BEAM_END_LEN).
    pub beam_clock: f32,
    pub state: u8,
    pub kind: u8,
    pub beam_on: bool,
    pub counted: bool,
    pub active: bool,
}

impl Ufo {
    /// Ya llego el trigger End (beam_end o despues).
    pub fn beam_ended(&self) -> bool {
        self.counted && !self.beam_on && self.beam_t <= 0.0
    }

    pub const EMPTY: Ufo = Ufo {
        x: 0.0,
        y: 0.0,
        t: 0.0,
        beam_t: 0.0,
        beam_clock: 0.0,
        state: 0,
        kind: 0,
        beam_on: false,
        counted: false,
        active: false,
    };
}

/// Orbe de Geminis (FlyingBlimpLevelGeminiShoot): gira y dispara en todas direcciones.
pub struct GeminiSphere {
    pub anim: Animator,
    pub l1: Animator,
    pub x: f32,
    pub y: f32,
    pub rot: f32,
    pub dir: f32,
    pub pct: f32,
    pub t: f32,
    pub bullet_cd: f32,
    pub up: bool,
    pub attacking: bool,
    pub small_t: f32,
    pub leave: bool,
}

/// Tornado (FlyingBlimpLevelTornado).
#[derive(Clone, Copy)]
pub struct Tornado {
    pub x: f32,
    pub y: f32,
    /// Tiempo desde que aparecio (para la animacion Tornado_Start -> Tornado_Loop del render).
    pub t: f32,
    pub active: bool,
    pub moving: bool,
}

impl Tornado {
    pub const EMPTY: Tornado = Tornado { x: 0.0, y: 0.0, t: 0.0, active: false, moving: false };
}

/// Generador de canoneros: reproduce `spawnEnemy_cr` (patrones `spawnString`/`typeString`).
#[derive(Clone, Copy)]
pub struct Spawner {
    pub wait: f32,
    pub spawn_row: u8,
    pub type_row: u8,
    pub pattern_idx: u8,
    pub type_idx: u8,
    pub counter: u8,
    pub started: bool,
    pub running: bool,
}

impl Spawner {
    pub const EMPTY: Spawner = Spawner {
        wait: 0.0,
        spawn_row: 0,
        type_row: 0,
        pattern_idx: 0,
        type_idx: 0,
        counter: 0,
        started: false,
        running: false,
    };
}
