//! Nivel de ejemplo: plantilla para el editor y base de las pruebas de punta a punta.
use super::super::hitbox::{HitKey, HitRole, Hitbox, Interp, Shape, ShapeKind};
use super::super::platform::Ease;
use super::spec::{ArenaSpec, BossSpec, EmitterKind, LevelSpec, MoveSpec, PlatSpec, TriggerSpec};
use crate::types::GROUND_Y;

/// Nivel de ejemplo de tres fases: tiros dirigidos y abanicos; luego espirales y tiros rosas; al final lluvia
/// y espirales cruzadas. El jefe se mueve en cada fase (vaiven vertical, barrido horizontal y zigzag).
///
/// Cajas de golpe: el cuerpo recibe balas en las fases 0 y 1, su centro lastima siempre al tocarlo, en la fase 1 estira
/// un brazo que lastima y en la fase 2 solo se le puede dar en un punto debil que se abre y se cierra.
/// Transiciones: 0 -> 1 dura 1.5 s e invulnerable; 1 -> 2 dura 0.75 s y deja al jefe aturdido con el punto debil abierto.
/// Sirve de plantilla para el editor y para las pruebas de punta a punta.
pub static SAMPLE_SPEC: LevelSpec = LevelSpec::new(
    ArenaSpec { min_x: -615.0, max_x: 615.0, ground_y: GROUND_Y, ceiling_y: 360.0, hazard_floor: false },
    BossSpec {
        x: 330.0,
        y: -60.0,
        half_w: 110.0,
        half_h: 170.0,
        max_hp: 300.0,
        thresholds: [0.66, 0.33, 0.0],
        transition_secs: [1.5, 0.75, 0.0],
        n_phases: 3,
        transition_invuln_mask: 0b001,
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
            ..PlatSpec::NONE
        },
        // sube y baja
        PlatSpec {
            x0: -40.0,
            y0: -180.0,
            x1: -40.0,
            y1: 0.0,
            half_w: 60.0,
            secs: 3.0,
            ease: Ease::InOutSine,
            ..PlatSpec::NONE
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
])
.with_box(Hitbox::fixed(HitRole::Hurt, 0.0, 0.0, Shape::Box { hw: 110.0, hh: 170.0 }).phases(0b011))
.with_box(Hitbox::fixed(HitRole::Hazard, 0.0, 0.0, Shape::Box { hw: 80.0, hh: 140.0 }))
// fase 1: cada 5 s el brazo sale 300 px hacia la izquierda en 0.4 s, aguanta 0.8 s y regresa
.with_clip(
    Hitbox::animated(HitRole::Hazard, ShapeKind::Box).phases(0b010).looping(5.0),
    &[
        ARM_IN,
        HitKey { t: 2.0, enabled: true, interp: Interp::Ease(Ease::OutSine), ..ARM_IN },
        HitKey { t: 2.4, enabled: true, ox: -260.0, hw_or_r: 150.0, ..ARM_IN },
        HitKey { t: 3.2, enabled: true, ox: -260.0, hw_or_r: 150.0, interp: Interp::Ease(Ease::InOutSine), ..ARM_IN },
        HitKey { t: 3.6, ..ARM_IN },
    ],
)
// fase 2: punto debil abierto 1 s, se encoge y se cierra; a los 2.4 s vuelve a abrirse (ciclo de 3.2 s)
.with_clip(
    Hitbox::animated(HitRole::Hurt, ShapeKind::Circle).phases(0b100).looping(3.2),
    &[
        HitKey { enabled: true, hw_or_r: 60.0, ..WEAK_SHUT },
        HitKey { t: 1.0, enabled: true, hw_or_r: 60.0, interp: Interp::Ease(Ease::OutSine), ..WEAK_SHUT },
        HitKey { t: 1.4, ..WEAK_SHUT },
        HitKey { t: 2.4, enabled: true, interp: Interp::Ease(Ease::InOutSine), ..WEAK_SHUT },
        HitKey { t: 2.8, enabled: true, hw_or_r: 60.0, ..WEAK_SHUT },
    ],
);

/// Brazo recogido (apagado) a la izquierda del cuerpo.
const ARM_IN: HitKey = HitKey { ox: -110.0, oy: -120.0, hh: 35.0, ..HitKey::NONE };
/// Punto debil cerrado, en la cabeza.
const WEAK_SHUT: HitKey = HitKey { oy: 90.0, hw_or_r: 20.0, ..HitKey::NONE };
