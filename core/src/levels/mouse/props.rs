//! `LevelProperties.Mouse.GetMode`: valores por dificultad (Simple, Regular, Expert). Solo lectura.
use crate::types::DIFF_HARD;

pub struct Props {
    pub hp: f32,
    /// Fracciones de vida donde empiezan `BrokenCan` y `Cat` (Simple no tiene gato).
    pub thresholds: &'static [f32],
    pub main: &'static [Pattern],
    pub cat: &'static [CatPattern],
    // CanMove
    pub can_speed: f32,
    pub can_range: (f32, f32),
    // CanDash
    pub dash_time: f32,
    pub dash_hesitate: f32,
    pub spring_vx: [(f32, f32); 2],
    pub spring_vy: [(f32, f32); 2],
    // CanCherryBomb
    pub cherry: &'static [&'static str],
    pub cherry_delay: f32,
    pub cherry_vx: (f32, f32),
    pub cherry_vy: (f32, f32),
    pub cherry_gravity: f32,
    pub cherry_child_speed: f32,
    pub cherry_hesitate: f32,
    // CanCatapult (timeIn, pumpDelay y repeatDelay son iguales en las tres)
    pub catapult: &'static [&'static str],
    pub catapult_speed: f32,
    pub catapult_spread: f32,
    // BrokenCanSawBlades
    pub saw_patterns: &'static [&'static str],
    pub saw_entry: f32,
    pub saw_delay: f32,
    pub saw_next: f32,
    pub saw_speed: f32,
    pub saw_full: (f32, f32),
    // BrokenCanFlame / BrokenCanMove
    pub flame_charge: f32,
    pub broken_speed: f32,
    pub broken_range: (f32, f32),
    // Claw
    pub claw_delay: f32,
    pub debris_gravity: f32,
    /// `objectSpawnDelay`.
    pub debris_delay: f32,
    // GhostMouse
    pub four_mice: bool,
    pub ghost_hp: f32,
    pub ghost_delay: (f32, f32),
    pub ghost_ball: f32,
    pub ghost_split: f32,
    /// Cada cuantos ataques sale una bola rosa (`pinkBallRange`; el maximo de `Random.Range` entero no sale).
    pub pink_every: u8,
}

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Pattern {
    Dash,
    Catapult,
    CherryBomb,
}

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum CatPattern {
    LeftClaw,
    RightClaw,
    GhostMouse,
}

use CatPattern::{GhostMouse as G, LeftClaw as L, RightClaw as R};
use Pattern::{Catapult as C, CherryBomb as B, Dash as D};

const SPRING_VY: [(f32, f32); 2] = [(600.0, 650.0), (750.0, 790.0)];

pub static PROPS: [Props; DIFF_HARD as usize + 1] = [
    // Simple: sin fase del gato; se vence a la lata rota.
    Props {
        hp: 1500.0,
        thresholds: &[0.5],
        main: &[D, C, B, D, B, C, D, C],
        cat: &[],
        can_speed: 230.0,
        can_range: (250.0, 400.0),
        dash_time: 1.35,
        dash_hesitate: 1.0,
        spring_vx: [(-280.0, -330.0), (-400.0, -440.0)],
        spring_vy: SPRING_VY,
        cherry: &["D:1,P:3", "D:1,P:2,D:0.5,P:1", "D:0.5,P:1,D:0.5,P:2"],
        cherry_delay: 1.2,
        cherry_vx: (-210.0, -400.0),
        cherry_vy: (400.0, 650.0),
        cherry_gravity: 1000.0,
        cherry_child_speed: 800.0,
        cherry_hesitate: 1.0,
        catapult: &["CGGGN", "GGGNC", "CGGNG", "BGGCG"],
        catapult_speed: 640.0,
        catapult_spread: 90.0,
        saw_patterns: &[],
        saw_entry: 50.0,
        saw_delay: 1.0,
        saw_next: 1.0,
        saw_speed: 300.0,
        saw_full: (10000.0, 10005.0),
        flame_charge: 1.0,
        broken_speed: 235.0,
        broken_range: (300.0, 400.0),
        claw_delay: 1.0,
        debris_gravity: 740.0,
        debris_delay: 0.65,
        four_mice: false,
        ghost_hp: 34.0,
        ghost_delay: (2.5, 4.0),
        ghost_ball: 630.0,
        ghost_split: 800.0,
        pink_every: 1,
    },
    // Regular
    Props {
        hp: 2000.0,
        thresholds: &[0.73, 0.37],
        main: &[B, D, C, D, B, C, D, B, C, B, D, B, C, D],
        cat: &[L, R, G, R, L, G, L, R, G],
        can_speed: 280.0,
        can_range: (230.0, 425.0),
        dash_time: 1.1,
        dash_hesitate: 0.5,
        spring_vx: [(-280.0, -330.0), (-360.0, -400.0)],
        spring_vy: SPRING_VY,
        cherry: &[
            "D:0.4, P:2,D:1.3,P:2,D:0.6,P:2",
            "D:0.5,P:3,D:0.7,P:2",
            "D:0.4, P:2,D:0.6,P:2,D:1.3,P:2",
            "D:0.5,P:2,D:0.7,P:3",
        ],
        cherry_delay: 0.8,
        cherry_vx: (-150.0, -450.0),
        cherry_vy: (400.0, 700.0),
        cherry_gravity: 1000.0,
        cherry_child_speed: 850.0,
        cherry_hesitate: 1.0,
        catapult: &["BNGCG", "CGPGC", "PGGCN", "BPGGN"],
        catapult_speed: 670.0,
        catapult_spread: 75.0,
        saw_patterns: &["1,6,3,2,4,5", "1,2,5,3,6,4", "3,5,1,4,6,2", "5,1,3,6,4,2", "6,3,1,5,2,4"],
        saw_entry: 45.0,
        saw_delay: 2.2,
        saw_next: 2.6,
        saw_speed: 280.0,
        saw_full: (10.0, 15.0),
        flame_charge: 1.3,
        broken_speed: 100.0,
        broken_range: (20.0, 50.0),
        claw_delay: 1.0,
        debris_gravity: 740.0,
        debris_delay: 0.65,
        four_mice: false,
        ghost_hp: 34.0,
        ghost_delay: (2.5, 4.0),
        ghost_ball: 630.0,
        ghost_split: 800.0,
        pink_every: 1,
    },
    // Expert
    Props {
        hp: 2100.0,
        thresholds: &[0.73, 0.37],
        main: &[B, C, D, C, B, D, C, D, C, B, D],
        cat: &[R, L, G, L, R, G, R, L, G],
        can_speed: 300.0,
        can_range: (250.0, 450.0),
        dash_time: 0.95,
        dash_hesitate: 0.5,
        spring_vx: [(-280.0, -330.0), (-400.0, -440.0)],
        spring_vy: SPRING_VY,
        cherry: &[
            "D:0.4, P:3,D:1.3,P:3",
            "D:0.4,P:4,D:1,P:2",
            "D:0.4,P:2,D:0.7,P:2,D:0.4,P:2",
            "D:0.4,P:3,D:1.5,P:3",
            "D:0.4,P:2,D:1,P:4",
            "D:0.4,P:2,D:0.4,P:2,D0.7,P:2",
        ],
        cherry_delay: 0.7,
        cherry_vx: (-200.0, -450.0),
        cherry_vy: (430.0, 700.0),
        cherry_gravity: 1150.0,
        cherry_child_speed: 1000.0,
        cherry_hesitate: 0.7,
        catapult: &["BNGCG", "CBGGN", "NGGCB", "CGBGN", "NBGGC"],
        catapult_speed: 770.0,
        catapult_spread: 65.0,
        saw_patterns: &["1,6,3,5,2,4", "3,1,4,6,2,5", "1,2,5,3,6,4", "2,5,3,6,1,4", "6,2,5,1,4,3", "6,1,3,5,2,4"],
        saw_entry: 50.0,
        saw_delay: 1.7,
        saw_next: 1.8,
        saw_speed: 300.0,
        saw_full: (7.0, 11.0),
        flame_charge: 1.3,
        broken_speed: 100.0,
        broken_range: (20.0, 50.0),
        claw_delay: 0.65,
        debris_gravity: 800.0,
        debris_delay: 0.6,
        four_mice: true,
        ghost_hp: 30.0,
        ghost_delay: (2.0, 3.5),
        ghost_ball: 720.0,
        ghost_split: 1000.0,
        pink_every: 2,
    },
];
