//! Tercer nivel de ejemplo: un vagon que el jugador mueve a base de parrys, al estilo del Expreso Fantasma.
use super::super::hitbox::{HitRole, Hitbox, Shape};
use super::super::minion::{MinionMove, MinionSpec};
use super::super::platform::Ease;
use super::spec::{
    ArenaSpec, BossSpec, CueSpec, EmitterKind, LevelSpec, PlatDir, PlatSpec, SwitchAction, SwitchAnchor, SwitchSpec,
    TriggerSpec,
};
use crate::types::{GROUND_Y, SFX_BOSS_EXPLO, SFX_WORM_EXPLODE};

/// Indice de la caja del corazon en `TRAIN_SPEC.hit`.
const HEART: u8 = 1;

/// Vias sobre un foso (`hazard_floor`), un vagon con dos valvulas rosas y un jefe de dos fases.
/// - El vagon (plataforma 0) no se mueve solo: la valvula izquierda lo manda a la izquierda y la derecha a la derecha.
/// - Fase 0: el cuerpo recibe balas; aparecen fantasmas rosas que persiguen al jugador.
/// - Fase 1: el cuerpo ya no recibe balas. Un parry a la cola abre el corazon 3 s. Un craneo patrulla compartiendo su
///   vida con el jefe, hay una repisa que solo existe en esta fase y un temblor avisa de cada lluvia de carbon.
pub static TRAIN_SPEC: LevelSpec = LevelSpec::new(
    ArenaSpec { min_x: -615.0, max_x: 615.0, ground_y: GROUND_Y, ceiling_y: 360.0, hazard_floor: true },
    BossSpec {
        x: 470.0,
        y: 40.0,
        half_w: 100.0,
        half_h: 160.0,
        max_hp: 120.0,
        thresholds: [0.5, 0.0, 0.0],
        transition_secs: [1.0, 0.0, 0.0],
        n_phases: 2,
        transition_invuln_mask: BossSpec::ALL_INVULN,
    },
    &[TriggerSpec {
        kind: EmitterKind::Rain,
        phase_mask: 0b10,
        at_time: 2.0,
        repeat_every: 4.0,
        speed: 300.0,
        radius: 14.0,
        count: 2,
        ..TriggerSpec::NONE
    }],
    &[
        PlatSpec {
            x0: -320.0,
            y0: -150.0,
            x1: 200.0,
            y1: -150.0,
            half_w: 130.0,
            secs: 2.0,
            ease: Ease::InOutSine,
            manual: true,
            ..PlatSpec::NONE
        },
        PlatSpec { x0: -480.0, y0: 20.0, half_w: 60.0, phase_mask: 0b10, ..PlatSpec::NONE },
    ],
    0x7EA1_0001,
)
.with_box(Hitbox::fixed(HitRole::Hurt, 0.0, 0.0, Shape::Box { hw: 100.0, hh: 160.0 }).phases(0b01))
.with_box(Hitbox::fixed(HitRole::Hurt, 0.0, 60.0, Shape::Circle { r: 45.0 }).phases(0b10).gated())
.with_switches(&[
    valve(-110.0, PlatDir::Start),
    valve(110.0, PlatDir::End),
    SwitchSpec {
        x: -170.0,
        y: -40.0,
        radius: 22.0,
        cooldown: 5.0,
        action: SwitchAction::OpenHurtbox { box_idx: HEART, secs: 3.0 },
        anchor: SwitchAnchor::Boss,
        phase_mask: 0b10,
    },
])
.with_minions(&[
    MinionSpec {
        phase_mask: 0b01,
        at_time: 1.0,
        repeat_every: 3.0,
        max_alive: 2,
        x: 0.0,
        y: 330.0,
        half_w: 28.0,
        half_h: 28.0,
        hp: 12.0,
        ttl: 9.0,
        motion: MinionMove::Chase { speed: 110.0, fly: true },
        parryable: true,
        death_sfx: SFX_WORM_EXPLODE,
        ..MinionSpec::NONE
    },
    MinionSpec {
        phase_mask: 0b10,
        at_time: 0.5,
        repeat_every: 6.0,
        max_alive: 1,
        x: -100.0,
        y: 210.0,
        half_w: 32.0,
        half_h: 32.0,
        hp: 20.0,
        motion: MinionMove::Patrol { dx: 300.0, dy: 0.0, secs: 2.5 },
        shares_boss_hp: true,
        death_sfx: SFX_BOSS_EXPLO,
        ..MinionSpec::NONE
    },
])
.with_cues(&[CueSpec {
    phase_mask: 0b10,
    at_time: 1.4,
    repeat_every: 4.0,
    shake: 8.0,
    shake_secs: 0.5,
    sfx: SFX_BOSS_EXPLO,
}]);

/// Valvula del vagon, a `x` px de su centro y a la altura de un salto corto.
const fn valve(x: f32, dir: PlatDir) -> SwitchSpec {
    SwitchSpec {
        x,
        y: 150.0,
        radius: 20.0,
        cooldown: 0.5,
        action: SwitchAction::MovePlatform { plat_idx: 0, dir },
        anchor: SwitchAnchor::Plat(0),
        phase_mask: 0b11,
    }
}
