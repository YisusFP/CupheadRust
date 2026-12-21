//! Nivel de ejemplo: plantilla para el editor y base de las pruebas de punta a punta.
use super::super::platform::Ease;
use super::spec::{ArenaSpec, BossSpec, EmitterKind, LevelSpec, MoveSpec, PlatSpec, TriggerSpec};
use crate::types::GROUND_Y;

/// Nivel de ejemplo de tres fases: tiros dirigidos y abanicos; luego espirales y tiros rosas; al final lluvia
/// y espirales cruzadas. El jefe se mueve en cada fase (vaiven vertical, barrido horizontal y zigzag).
/// Sirve de plantilla para el editor y para las pruebas de punta a punta.
pub const SAMPLE_SPEC: LevelSpec = LevelSpec::new(
    ArenaSpec { min_x: -615.0, max_x: 615.0, ground_y: GROUND_Y, ceiling_y: 360.0 },
    BossSpec {
        x: 330.0,
        y: -60.0,
        half_w: 110.0,
        half_h: 170.0,
        max_hp: 300.0,
        thresholds: [0.66, 0.33, 0.0],
        transition_secs: 1.5,
        n_phases: 3,
    },
    &[
        // fase 0: tiro dirigido cada 2 s y abanico de 5 hacia el jugador cada 4 s
        TriggerSpec {
            kind: EmitterKind::Aimed,
            phase_mask: 0b001,
            at_time: 1.0,
            repeat_every: 2.0,
            speed: 400.0,
            radius: 16.0,
            ..TriggerSpec::NONE
        },
        TriggerSpec {
            kind: EmitterKind::Fan,
            phase_mask: 0b001,
            at_time: 3.0,
            repeat_every: 4.0,
            speed: 350.0,
            radius: 14.0,
            count: 5,
            spread: 60.0,
            aim: true,
            ..TriggerSpec::NONE
        },
        // fase 1: espiral de 6 brazos que gira 17 grados por descarga
        TriggerSpec {
            kind: EmitterKind::Spiral,
            phase_mask: 0b010,
            at_time: 0.5,
            repeat_every: 0.5,
            speed: 300.0,
            radius: 14.0,
            count: 6,
            spin: 17.0,
            ..TriggerSpec::NONE
        },
        // fases 1 y 2: tiro rosa que se puede parrear
        TriggerSpec {
            kind: EmitterKind::Aimed,
            phase_mask: 0b110,
            at_time: 2.0,
            repeat_every: 3.0,
            speed: 330.0,
            radius: 18.0,
            parryable: true,
            ..TriggerSpec::NONE
        },
        // fase 2: lluvia de 3 gotas y espiral de 3 brazos hacia el otro lado
        TriggerSpec {
            kind: EmitterKind::Rain,
            phase_mask: 0b100,
            at_time: 0.5,
            repeat_every: 1.2,
            speed: 380.0,
            radius: 16.0,
            count: 3,
            ..TriggerSpec::NONE
        },
        TriggerSpec {
            kind: EmitterKind::Spiral,
            phase_mask: 0b100,
            at_time: 1.0,
            repeat_every: 0.8,
            speed: 260.0,
            radius: 14.0,
            count: 3,
            spin: -23.0,
            ..TriggerSpec::NONE
        },
    ],
    &[
        // vaiven horizontal con hundimiento
        PlatSpec {
            x0: -380.0,
            y0: -130.0,
            x1: -180.0,
            y1: -130.0,
            half_w: 70.0,
            secs: 2.5,
            sag_depth: 8.0,
            ease: Ease::InOutSine,
        },
        // sube y baja
        PlatSpec {
            x0: -40.0,
            y0: -180.0,
            x1: -40.0,
            y1: 0.0,
            half_w: 60.0,
            secs: 3.0,
            sag_depth: 0.0,
            ease: Ease::InOutSine,
        },
    ],
    0x5EED_C0DE,
)
.with_moves(&[
    // fase 0: vaiven vertical de 3 s (dos movimientos escalonados con el mismo periodo)
    MoveSpec {
        phase_mask: 0b001,
        at_time: 0.5,
        repeat_every: 3.0,
        x: 330.0,
        y: -20.0,
        secs: 1.5,
        ease: Ease::InOutSine,
    },
    MoveSpec {
        phase_mask: 0b001,
        at_time: 2.0,
        repeat_every: 3.0,
        x: 330.0,
        y: -100.0,
        secs: 1.5,
        ease: Ease::InOutSine,
    },
    // fase 1: barrido horizontal de 6 s hacia el centro y de regreso
    MoveSpec { phase_mask: 0b010, at_time: 0.0, repeat_every: 6.0, x: 130.0, y: -60.0, secs: 2.0, ease: Ease::OutSine },
    MoveSpec {
        phase_mask: 0b010,
        at_time: 3.0,
        repeat_every: 6.0,
        x: 330.0,
        y: -60.0,
        secs: 2.0,
        ease: Ease::InOutSine,
    },
    // fase 2: vuelve a su sitio de golpe-y-suave y zigzaguea en diagonal
    MoveSpec { phase_mask: 0b100, at_time: 0.0, x: 330.0, y: -60.0, secs: 0.5, ..MoveSpec::NONE },
    MoveSpec {
        phase_mask: 0b100,
        at_time: 1.0,
        repeat_every: 2.0,
        x: 250.0,
        y: -20.0,
        secs: 1.0,
        ease: Ease::InOutSine,
    },
    MoveSpec {
        phase_mask: 0b100,
        at_time: 2.0,
        repeat_every: 2.0,
        x: 330.0,
        y: -100.0,
        secs: 1.0,
        ease: Ease::InOutSine,
    },
]);
