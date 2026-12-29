//! `LevelProperties.DicePalaceEightBall.GetMode`: Simple, Normal y Experto.

/// Un tipo de bola: espera en el suelo, velocidad de salida (arriba y a un lado) y gravedad.
pub struct BallProps {
    pub delay: f32,
    pub up: f32,
    pub across: f32,
    pub gravity: f32,
}

pub struct Props {
    pub hp: f32,
    /// `spawnDelay`: entre bola y bola.
    pub spawn_delay: f32,
    pub balls: [BallProps; N_KINDS],
}

/// `LevelProperties` trae cinco tipos (`one` a `five`), pero la lista `balls` de la escena solo tiene tres prefabs y el
/// sorteo va de 0 a `balls.Count`: `four` y `five` no salen nunca. En las dos trazas tampoco.
pub const N_KINDS: usize = 3;

/// Iguales en las tres dificultades. `shootString` es `R,R`: ninguna bala es rosa.
pub const SHOOT_SPEED: f32 = 550.0;
pub const SHOOT_DELAY: f32 = 3.3;
pub const ATTACK_DURATION: f32 = 2.0;
pub const IDLE_LOOPS: u8 = 2;

const fn ball(delay: f32, up: f32, across: f32) -> BallProps {
    BallProps { delay, up, across, gravity: 7000.0 }
}

/// Simple y Normal son identicos.
const NORMAL: Props = Props {
    hp: 600.0,
    spawn_delay: 3.8,
    balls: [ball(0.5, 2000.0, 580.0), ball(0.7, 2200.0, 780.0), ball(0.6, 2100.0, 680.0)],
};

pub static PROPS: [Props; 3] = [
    NORMAL,
    NORMAL,
    Props {
        hp: 750.0,
        spawn_delay: 2.35,
        balls: [ball(0.1, 2000.0, 600.0), ball(0.7, 2300.0, 800.0), ball(0.5, 1900.0, 900.0)],
    },
];
