//! Segundo nivel de ejemplo: pelea sobre un foso, con los ataques que no usa `SAMPLE_SPEC`.
use super::super::beam::{BeamAnchor, BeamSpec};
use super::super::platform::Ease;
use super::super::proj::Motion;
use super::spec::{ArenaSpec, BossSpec, EmitterKind, LevelSpec, PlatSpec, TriggerSpec};
use crate::types::GROUND_Y;

/// Tres plataformas sobre un foso (`hazard_floor`) y un jefe simple de dos fases.
/// - Fase 0: bombas que rebotan dos veces sobre el foso y un laser que apunta al jugador cada 4 s.
/// - Fase 1: perseguidores rosas, abanico ondulante y dos columnas de laser fijas en la arena que se alternan.
pub static HAZARD_SPEC: LevelSpec = LevelSpec::new(
    ArenaSpec { min_x: -615.0, max_x: 615.0, ground_y: GROUND_Y, ceiling_y: 360.0, hazard_floor: true },
    BossSpec {
        x: 440.0,
        y: 60.0,
        half_w: 90.0,
        half_h: 140.0,
        max_hp: 200.0,
        thresholds: [0.5, 0.0, 0.0],
        transition_secs: [1.0, 0.0, 0.0],
        n_phases: 2,
        transition_invuln_mask: BossSpec::ALL_INVULN,
    },
    &[
        TriggerSpec {
            kind: EmitterKind::Fan,
            phase_mask: 0b01,
            at_time: 1.0,
            repeat_every: 2.5,
            speed: 420.0,
            radius: 20.0,
            angle: 140.0,
            count: 2,
            spread: 30.0,
            motion: Motion::Gravity { gravity: 700.0, restitution: 0.75, bounces: 2 },
            ..TriggerSpec::NONE
        },
        TriggerSpec {
            kind: EmitterKind::Aimed,
            phase_mask: 0b10,
            at_time: 0.5,
            repeat_every: 2.0,
            speed: 260.0,
            radius: 18.0,
            angle: 60.0,
            parryable: true,
            motion: Motion::Homing { turn_deg_s: 90.0, homing_secs: 2.0 },
            ..TriggerSpec::NONE
        },
        TriggerSpec {
            kind: EmitterKind::Fan,
            phase_mask: 0b10,
            at_time: 1.5,
            repeat_every: 3.0,
            speed: 280.0,
            radius: 14.0,
            angle: 180.0,
            count: 3,
            spread: 40.0,
            motion: Motion::Wave { amplitude: 45.0, freq: 1.5 },
            ..TriggerSpec::NONE
        },
    ],
    &[
        plat(-400.0, -400.0, -110.0, 0.0),
        plat(-150.0, 50.0, -60.0, 2.5),
        PlatSpec { sag_depth: 10.0, ..plat(220.0, 220.0, -110.0, 0.0) },
    ],
    0xB0B0_CAFE,
)
.with_beams(&[
    BeamSpec {
        phase_mask: 0b01,
        at_time: 2.0,
        repeat_every: 4.0,
        aim: true,
        ox: -90.0,
        length: 1400.0,
        width: 50.0,
        telegraph_secs: 0.8,
        active_secs: 0.5,
        ..BeamSpec::NONE
    },
    BeamSpec { at_time: 1.0, ox: -400.0, ..COLUMN },
    BeamSpec { at_time: 3.0, ox: 0.0, ..COLUMN },
]);

/// Plataforma a la altura `y` que patrulla de `x0` a `x1`.
const fn plat(x0: f32, x1: f32, y: f32, secs: f32) -> PlatSpec {
    PlatSpec { x0, y0: y, x1, y1: y, half_w: 70.0, secs, ease: Ease::InOutSine, ..PlatSpec::NONE }
}

/// Columna que cae del techo al foso.
const COLUMN: BeamSpec = BeamSpec {
    phase_mask: 0b10,
    repeat_every: 4.0,
    anchor: BeamAnchor::Arena,
    oy: 360.0,
    angle: -90.0,
    length: 700.0,
    width: 120.0,
    telegraph_secs: 1.0,
    active_secs: 0.6,
    ..BeamSpec::NONE
};
