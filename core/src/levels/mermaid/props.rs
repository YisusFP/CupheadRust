//! Valores de `LevelProperties.FlyingMermaid.GetMode` (Simple, Regular, Expert), en ese orden.
//! Dentro de una dificultad todos los estados comparten los mismos numeros; solo cambia la lista de patrones.

/// Patron que pide el nivel (`FlyingMermaidLevel.nextPattern_cr`).
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Atk {
    Yell,
    Summon,
    Fish,
    /// Cae en el `default` del `switch`: solo espera 1 s (las anguilas van por su cuenta).
    Eel,
    Zap,
    Bubble,
    Blast,
    Both,
}
use Atk::{Blast as H, Both as X, Bubble as B, Eel as E, Fish as F, Summon as S, Yell as Y, Zap as Z};

/// Que etapa de `LevelProperties` esta en curso.
pub const MAIN: u8 = 0;
pub const GENERIC: u8 = 1;
pub const MERDUSA: u8 = 2;
pub const HEAD: u8 = 3;

/// Cantidades por tanda de anguila, pez y coral.
pub struct Props {
    pub hp: f32,
    /// (fraccion de vida, etapa, patrones). La primera es la etapa inicial.
    pub stages: &'static [(f32, u8, &'static [Atk])],

    // Yell
    pub yell: &'static [&'static str],
    pub yell_hold0: f32,
    pub yell_mouth: f32,
    pub yell_speed: f32,

    // Seahorse
    pub sea_hp: f32,
    pub sea_speed: f32,
    pub sea_accel: f32,
    pub sea_bounce: f32,
    pub sea_water: f32,
    pub sea_homing: f32,

    // Pufferfish
    pub puff_hp: f32,
    pub puff_speed: f32,
    pub puff_delay: f32,
    pub puff_duration: f32,
    pub puff_strings: &'static [&'static str],
    pub puff_pink: (i32, i32),

    // Turtle
    pub turtle_hp: f32,
    pub turtle_appear: (f32, f32),
    pub turtle_speed: f32,
    pub turtle_bullet: f32,
    pub turtle_wait: (f32, f32),
    pub turtle_boom: (f32, f32),
    pub turtle_spread: f32,
    pub turtle_strings: &'static [&'static str],

    // Fish
    pub fish_first: f32,
    pub fish_fly_delay: f32,
    pub fish_speed: f32,
    pub spread_delay: f32,
    pub spread_groups: &'static [&'static str],
    pub spread_strings: &'static [&'static str],
    pub spread_pink: &'static str,
    pub homer_speed: f32,
    pub homer_ease: f32,
    pub homer_bullet: f32,
    pub homer_turn: f32,
    pub homer_life: f32,
    pub homer_delay: f32,
    pub homer_shots: u8,

    // Eel
    pub eel_hp: f32,
    /// `attackAmount` (RandomInt, maximo exclusivo).
    pub eel_attacks: (i32, i32),
    pub eel_idle: (f32, f32),
    pub eel_appear: (f32, f32),
    pub eel_spread: (f32, f32),
    pub eel_bullets: u8,
    pub eel_speed: f32,

    // Zap
    pub zap_wait: (f32, f32),
    pub stone: f32,

    // Head
    pub bubble_wait: (f32, f32),
    pub blast_speed: f32,
    pub blast_wait: (f32, f32),
    pub coral_speed: f32,
    pub dot_wait: (f32, f32),
    pub both_wait: (f32, f32),
}

/// `homerFish.shootString` tiene un solo valor; `eel.bulletPinkString` y `turtle.spiralRate` (0) son iguales en
/// las tres dificultades.
pub const EEL_PINK: &str = "R,R,R,R,R,R,R,R,R,R,R,R,P";
/// `coral.yellowDotPosString` (Regular y Expert).
pub const DOTS: [&str; 7] = ["0,60,120", "-60,-120", "0,60", "60,120", "0,-60,-120", "0,-60", "-60,-120"];
pub const BUBBLE_SPEED: f32 = 205.0;
pub const WAVE_SPEED: f32 = 3.0;
pub const WAVE_AMOUNT: f32 = 5.0;

const TURTLE_E: [&str; 3] = [
    "0-90-180-270,D0.5,0-90-180-270,D0.6,0-90-180-270",
    "0-90-180-270,D0.6,0-90-180-270,D0.7,0-90-180-270",
    "0-90-180-270,D0.7,0-90-180-270,D0.7,0-90-180-270",
];
const TURTLE_N: [&str; 3] = [
    "350-35-80-125-180-225-260-305,D0.6,350-35-80-125-180-225-260-305,D0.6,350-35-80-125-180-225-260-305",
    "350-35-80-125-180-225-260-305,D0.7,350-35-80-125-180-225-260-305,D0.6,350-35-80-125-180-225-260-305",
    "350-35-80-125-180-225-260-305,D0.6,350-35-80-125-180-225-260-305,D0.5,350-35-80-125-180-225-260-305",
];
const TURTLE_H: [&str; 3] = [
    TURTLE_N[0],
    TURTLE_N[1],
    "350-35-80-125-180-225-260-305,D0.5,350-35-80-125-180-225-260-305,D0.5,350-35-80-125-180-225-260-305",
];

pub const PROPS: [Props; 3] = [
    Props {
        hp: 1900.0,
        stages: &[(1.0, MAIN, &[Y, S]), (0.75, GENERIC, &[F, S]), (0.35, MERDUSA, &[E, Z])],
        yell: &["Y1,D0.6,Y1,D0.8,Y1", "Y1,D0.8,Y1,D0.6,Y1"],
        yell_hold0: 0.7,
        yell_mouth: 0.7,
        yell_speed: 1100.0,
        sea_hp: 80.0,
        sea_speed: 550.0,
        sea_accel: 1000.0,
        sea_bounce: 1.2,
        sea_water: 390.0,
        sea_homing: 6.2,
        puff_hp: 10.0,
        puff_speed: 300.0,
        puff_delay: 1.25,
        puff_duration: 6.4,
        puff_strings: &[
            "50-850-450,250-700",
            "50,200,350,500,650,800,650,500,350,200",
            "100-800,300-600,450,300-600",
            "850,700,550,400,250,100,250,400,550,700",
        ],
        puff_pink: (5, 7),
        turtle_hp: 140.0,
        turtle_appear: (950.0, 1150.0),
        turtle_speed: 210.0,
        turtle_bullet: 850.0,
        turtle_wait: (0.9, 1.7),
        turtle_boom: (0.3, 0.55),
        turtle_spread: 400.0,
        turtle_strings: &TURTLE_E,
        fish_first: 1.0,
        fish_fly_delay: 2.3,
        fish_speed: 900.0,
        spread_delay: 0.5,
        spread_groups: &[
            "S500,N5,100-220",
            "S500,N4,130-190",
            "S500,N5,90-210",
            "S500,N4,120-180",
            "S500,N5,80-200",
            "S500,N4,110-170",
        ],
        spread_strings: &["S1,S2", "S3,S4", "S2,S1", "S5,S6", "S4,S3", "S6,S5"],
        spread_pink: "R,R,P,R,R,P,R,R,R,P",
        homer_speed: 750.0,
        homer_ease: 0.75,
        homer_bullet: 385.0,
        homer_turn: 2.8,
        homer_life: 4.4,
        homer_delay: 0.4,
        homer_shots: 1,
        eel_hp: 40.0,
        eel_attacks: (0, 0),
        eel_idle: (1.2, 2.3),
        eel_appear: (3.0, 7.0),
        eel_spread: (110.0, 195.0),
        eel_bullets: 4,
        eel_speed: 460.0,
        zap_wait: (5.0, 9.0),
        stone: 2.5,
        // Simple no llega a la fase de la cabeza (muere como Medusacabeza).
        bubble_wait: (1.5, 2.3),
        blast_speed: 745.0,
        blast_wait: (3.9, 4.5),
        coral_speed: 335.0,
        dot_wait: (3.0, 4.5),
        both_wait: (4.0, 5.0),
    },
    Props {
        hp: 2500.0,
        stages: &[
            (1.0, MAIN, &[Y, S, F, S]),
            (0.55, MERDUSA, &[E, Z]),
            (0.3, HEAD, &[B, H, B, X, B, B, X, B, X, B, B, X]),
        ],
        yell: &["Y1,D0.6,Y1,D0.6,Y1"],
        yell_hold0: 0.5,
        yell_mouth: 0.5,
        yell_speed: 1300.0,
        sea_hp: 90.0,
        sea_speed: 700.0,
        sea_accel: 1100.0,
        sea_bounce: 0.7,
        sea_water: 435.0,
        sea_homing: 6.2,
        puff_hp: 10.0,
        puff_speed: 300.0,
        puff_delay: 1.0,
        puff_duration: 8.0,
        puff_strings: &[
            "50-400-750,150-500-850,100-450-800",
            "50-750,150-650,250-550,350-450,250-550,150-650",
            "50-750-400,250-600,100-800-450,250-600",
        ],
        puff_pink: (6, 8),
        turtle_hp: 150.0,
        turtle_appear: (925.0, 1100.0),
        turtle_speed: 200.0,
        turtle_bullet: 850.0,
        turtle_wait: (0.9, 1.7),
        turtle_boom: (0.3, 0.55),
        turtle_spread: 415.0,
        turtle_strings: &TURTLE_N,
        fish_first: 1.0,
        fish_fly_delay: 2.1,
        fish_speed: 1000.0,
        spread_delay: 0.4,
        spread_groups: &[
            "S600,N6,100-210",
            "S600,N6,110-220",
            "S600,N6,120-230",
            "S550,N6,90-200",
            "S550,N6,100-210",
            "S550,N6,110-220",
        ],
        spread_strings: &["S1,S2,S3", "S4,S5,S6", "S3,S2,S1", "S6,S5,S4"],
        spread_pink: "R,R,R,R,P,R,R,R,R,P,R,R,R,R,R,P",
        homer_speed: 900.0,
        homer_ease: 0.78,
        homer_bullet: 440.0,
        homer_turn: 3.1,
        homer_life: 5.2,
        homer_delay: 0.4,
        homer_shots: 1,
        eel_hp: 45.0,
        eel_attacks: (0, 0),
        eel_idle: (1.2, 2.7),
        eel_appear: (3.0, 8.0),
        eel_spread: (110.0, 215.0),
        eel_bullets: 5,
        eel_speed: 500.0,
        zap_wait: (4.0, 8.0),
        stone: 2.3,
        bubble_wait: (1.5, 2.3),
        blast_speed: 745.0,
        blast_wait: (3.9, 4.5),
        coral_speed: 335.0,
        dot_wait: (3.0, 4.5),
        both_wait: (4.0, 5.0),
    },
    Props {
        hp: 3000.0,
        stages: &[
            (1.0, MAIN, &[F, S, Y, S]),
            (0.6, MERDUSA, &[E, Z]),
            (0.3, HEAD, &[X, B, X, B, B, X, B, B, X, B, X, B, X]),
        ],
        yell: &["Y1,D0.5,Y1,D0.5,Y1"],
        yell_hold0: 0.5,
        yell_mouth: 0.5,
        yell_speed: 1600.0,
        sea_hp: 100.0,
        sea_speed: 800.0,
        sea_accel: 1300.0,
        sea_bounce: 1.0,
        sea_water: 480.0,
        sea_homing: 6.2,
        puff_hp: 10.0,
        puff_speed: 320.0,
        puff_delay: 1.1,
        puff_duration: 8.0,
        puff_strings: &[
            "50-300-550-800,175-425-675,275-525,175-425-675",
            "50-200-350,450-600-750,150-300-450,550-700-850",
            "50-850-450,150-300,50-850-450,550-700",
        ],
        puff_pink: (7, 10),
        turtle_hp: 180.0,
        turtle_appear: (900.0, 1050.0),
        turtle_speed: 200.0,
        turtle_bullet: 900.0,
        turtle_wait: (1.0, 1.8),
        turtle_boom: (0.4, 0.65),
        turtle_spread: 445.0,
        turtle_strings: &TURTLE_H,
        fish_first: 1.0,
        fish_fly_delay: 1.9,
        fish_speed: 1150.0,
        spread_delay: 0.1,
        spread_groups: &[
            "S600,N6,100-220",
            "S700,N5,112-208",
            "S600,N6,90-210",
            "S700,N5,102-198",
            "S600,N6,80-200",
            "S700,N5,92-188",
        ],
        spread_strings: &["S1,S2,S1,S2", "S3,S4,S3,S4", "S5,S6,S5,S6"],
        spread_pink: "R,R,R,R,R,R,P,R,R,R,R,R,R,R,P",
        homer_speed: 1000.0,
        homer_ease: 0.78,
        homer_bullet: 475.0,
        homer_turn: 3.3,
        homer_life: 2.6,
        homer_delay: 1.5,
        homer_shots: 2,
        eel_hp: 45.0,
        eel_attacks: (0, 1),
        eel_idle: (1.2, 2.7),
        eel_appear: (3.0, 7.0),
        eel_spread: (105.0, 225.0),
        eel_bullets: 5,
        eel_speed: 540.0,
        zap_wait: (3.5, 7.0),
        stone: 2.3,
        bubble_wait: (1.0, 2.0),
        blast_speed: 745.0,
        blast_wait: (3.0, 4.1),
        coral_speed: 415.0,
        dot_wait: (2.5, 3.8),
        both_wait: (3.0, 4.1),
    },
];
