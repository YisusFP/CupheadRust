//! `LevelProperties.Bee` por dificultad (Simple / Normal / Experto).
use super::queen::Attack;

pub struct Grunts {
    pub hp: f32,
    pub speed: f32,
    /// Cuadros entre obreras (`delay` + el `yield return null`).
    pub every: u16,
}

pub struct Guard {
    pub speed: f32,
    pub attack_delay: (f32, f32),
    pub idle: u16,
    pub warning: u16,
    pub child_speed: f32,
    pub children: u8,
}

pub struct Triangle {
    pub count: u8,
    /// Cuadros de carga, ataque y aparicion.
    pub charge: u16,
    pub attack: u16,
    pub intro: u16,
    pub speed: f32,
    /// Grados por segundo.
    pub spin: f32,
    pub hesitate: u16,
    pub child_speed: f32,
    pub child_every: u16,
    pub volleys: u8,
}

pub struct Follower {
    pub count: u8,
    pub charge: u16,
    pub attack: u16,
    pub intro: u16,
    pub speed: f32,
    pub turn: f32,
    pub homing: u16,
    pub hesitate: u16,
}

pub struct Chain {
    /// Disparos (255 = sin fin: Simple repite hasta el K.O.).
    pub count: u8,
    pub delay: u16,
    pub time_x: u16,
    pub time_y: u16,
    pub speed: f32,
    pub hesitate: u16,
}

pub struct Wing {
    pub speed: f32,
    pub attack: u16,
    pub max_dist: f32,
    pub warn: u16,
    pub warn_speed: f32,
    pub warn_dist: f32,
    pub counts: &'static str,
}

pub struct Turbine {
    pub speed: f32,
    pub circle: f32,
    pub lines: &'static [&'static str],
    pub every: u16,
}

pub struct Props {
    pub hp: f32,
    /// Fraccion de vida (estricta) a la que empieza cada estado.
    pub thresholds: &'static [f32],
    /// Patrones de la reina en el estado 1 (y en el 2 de Simple).
    pub attacks: [&'static [Attack]; 2],
    /// Simple no tiene avion: su tercer estado sigue con la reina.
    pub airplane: bool,
    /// `movementSpeed` de las plataformas en el primer estado, y cuantas faltan por fila.
    pub scroll: f32,
    pub missing: u8,
    /// `general.screenScrollSpeed`, `movementSpeed` y `movementOffset` del avion.
    pub plane_scroll: f32,
    pub plane_speed: f32,
    pub plane_offset: f32,
    pub grunts: Grunts,
    pub guard: Guard,
    pub triangle: Triangle,
    pub follower: Follower,
    pub chain: Chain,
    pub wing: Wing,
    pub turbine: Turbine,
}

const WARN: (u16, u16) = (61, 121); // idleTime 1 s y warningTime 2 s de `WaitForSeconds`
const HARD_WING: &str = "1,2,1,1,2,1,1,2,1,1,1,2";
const NORMAL_WING: &str = "1,2,1,1,2,1,1,2,1,1,1,2,1,1,2";

const EASY_ATTACKS: &[Attack] = {
    use Attack::{Follower as F, Triangle as T};
    &[F, T, F, T, T, F, T, F, T, F, F]
};

pub static PROPS: [Props; 3] = [
    Props {
        hp: 1000.0,
        thresholds: &[0.75, 0.45],
        attacks: [EASY_ATTACKS, &[Attack::Chain]],
        airplane: false,
        scroll: 25.0,
        missing: 0,
        plane_scroll: 25.0,
        plane_speed: 100.0,
        plane_offset: 500.0,
        grunts: Grunts { hp: 8.0, speed: 290.0, every: 241 },
        guard: Guard {
            speed: 330.0,
            attack_delay: (1.5, 3.3),
            idle: WARN.0,
            warning: WARN.1,
            child_speed: 360.0,
            children: 8,
        },
        triangle: Triangle {
            count: 1,
            charge: 162,
            attack: 90,
            intro: 60,
            speed: 160.0,
            spin: 50.0,
            hesitate: 210,
            child_speed: 480.0,
            child_every: 108,
            volleys: 2,
        },
        follower: Follower {
            count: 1,
            charge: 162,
            attack: 90,
            intro: 60,
            speed: 270.0,
            turn: 1.4,
            homing: 180,
            hesitate: 210,
        },
        chain: Chain { count: 255, delay: 132, time_x: 44, time_y: 4, speed: 560.0, hesitate: 60 },
        wing: Wing {
            speed: 435.0,
            attack: 30,
            max_dist: 300.0,
            warn: 54,
            warn_speed: 345.0,
            warn_dist: 400.0,
            counts: NORMAL_WING,
        },
        turbine: Turbine { speed: 500.0, circle: 1.5, lines: &["L,R,L"], every: 198 },
    },
    Props {
        hp: 1200.0,
        thresholds: &[0.78, 0.42],
        attacks: [&[Attack::Follower, Attack::Triangle, Attack::Chain], &[Attack::Chain]],
        airplane: true,
        scroll: 100.0,
        missing: 1,
        plane_scroll: 150.0,
        plane_speed: 100.0,
        plane_offset: 500.0,
        grunts: Grunts { hp: 8.0, speed: 320.0, every: 241 },
        guard: Guard {
            speed: 300.0,
            attack_delay: (1.8, 3.0),
            idle: WARN.0,
            warning: WARN.1,
            child_speed: 450.0,
            children: 6,
        },
        triangle: Triangle {
            count: 2,
            charge: 162,
            attack: 90,
            intro: 60,
            speed: 160.0,
            spin: 50.0,
            hesitate: 210,
            child_speed: 550.0,
            child_every: 84,
            volleys: 3,
        },
        follower: Follower {
            count: 2,
            charge: 162,
            attack: 90,
            intro: 60,
            speed: 250.0,
            turn: 1.5,
            homing: 156,
            hesitate: 180,
        },
        chain: Chain { count: 6, delay: 90, time_x: 36, time_y: 4, speed: 620.0, hesitate: 60 },
        wing: Wing {
            speed: 435.0,
            attack: 30,
            max_dist: 300.0,
            warn: 54,
            warn_speed: 345.0,
            warn_dist: 400.0,
            counts: NORMAL_WING,
        },
        turbine: Turbine {
            speed: 500.0,
            circle: 1.5,
            lines: &["L,R,L", "R,L,R,L", "L,R", "L,R,L,R", "R,L,R", "R,L"],
            every: 198,
        },
    },
    Props {
        hp: 1400.0,
        thresholds: &[0.76, 0.41],
        attacks: [&[Attack::Follower, Attack::Chain, Attack::Triangle, Attack::Chain], &[Attack::Chain]],
        airplane: true,
        scroll: 135.0,
        missing: 1,
        plane_scroll: 180.0,
        plane_speed: 120.0,
        plane_offset: 500.0,
        grunts: Grunts { hp: 8.0, speed: 320.0, every: 211 },
        guard: Guard {
            speed: 325.0,
            attack_delay: (1.4, 2.7),
            idle: WARN.0,
            warning: WARN.1,
            child_speed: 450.0,
            children: 8,
        },
        triangle: Triangle {
            count: 1,
            charge: 120,
            attack: 90,
            intro: 60,
            speed: 180.0,
            spin: 60.0,
            hesitate: 150,
            child_speed: 550.0,
            child_every: 60,
            volleys: 3,
        },
        follower: Follower {
            count: 1,
            charge: 120,
            attack: 90,
            intro: 60,
            speed: 330.0,
            turn: 2.5,
            homing: 150,
            hesitate: 150,
        },
        chain: Chain { count: 4, delay: 84, time_x: 33, time_y: 3, speed: 700.0, hesitate: 60 },
        wing: Wing {
            speed: 480.0,
            attack: 6,
            max_dist: 225.0,
            warn: 54,
            warn_speed: 370.0,
            warn_dist: 400.0,
            counts: HARD_WING,
        },
        turbine: Turbine { speed: 550.0, circle: 1.6, lines: &["L,R,D,B", "R,L,R", "R,L,D,B", "L,R,L"], every: 186 },
    },
];
