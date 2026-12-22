//! El nivel de `fixtures/full.json`, escrito aparte en Rust: si dos campos se cruzan en el codec o en `chlvl.py`, los
//! bytes dejan de coincidir.
use super::super::super::beam::{BeamAnchor, BeamSpec};
use super::super::super::hitbox::{HitKey, HitRole, Hitbox, Interp, Shape, ShapeKind};
use super::super::super::minion::{MinionMove, MinionSpec};
use super::super::super::pattern::DeckMode;
use super::super::super::platform::Ease;
use super::super::super::proj::Motion;
use super::*;

/// Un valor distinto en cada campo y todas las variantes; el mismo nivel que `fixtures/full.json`, escrito aparte.
pub(super) fn full() -> LevelSpec {
    let arena = ArenaSpec { min_x: -601.5, max_x: 602.25, ground_y: -203.125, ceiling_y: 304.0, hazard_floor: true };
    let boss = BossSpec {
        x: 11.0,
        y: -12.0,
        half_w: 13.0,
        half_h: 14.0,
        max_hp: 1500.5,
        thresholds: [0.8, 0.55, 0.3],
        transition_secs: [1.1, 1.2, 1.3],
        n_phases: 4,
        transition_invuln_mask: 0b101,
    };
    let all = TriggerSpec { phase_mask: 0xFF, ..TriggerSpec::NONE };
    let triggers = [
        TriggerSpec {
            at_time: 1.01,
            repeat_every: 1.02,
            speed: 103.0,
            angle: -104.0,
            spread: 105.0,
            spin: 106.0,
            radius: 107.0,
            spawn_dx: 108.0,
            spawn_dy: 109.0,
            motion: Motion::Gravity { gravity: 110.0, restitution: 0.11, bounces: 112 },
            kind: EmitterKind::Rain,
            count: 113,
            phase_mask: 0b1010,
            parryable: true,
            aim: false,
            manual: false,
        },
        TriggerSpec {
            speed: 121.0,
            kind: EmitterKind::Spiral,
            aim: true,
            manual: true,
            motion: Motion::Homing { turn_deg_s: 122.0, homing_secs: 123.0 },
            ..TriggerSpec::NONE
        },
        TriggerSpec { kind: EmitterKind::Fan, motion: Motion::Wave { amplitude: 131.0, freq: 132.0 }, ..all },
        all,
    ];
    let plats = [
        PlatSpec {
            x0: 201.0,
            y0: 202.0,
            x1: 203.0,
            y1: 204.0,
            half_w: 205.0,
            secs: 206.0,
            sag_depth: 207.0,
            ease: Ease::InOutSine,
            phase_mask: 0b111,
            manual: true,
        },
        PlatSpec { x0: -211.0, ease: Ease::OutSine, ..PlatSpec::NONE },
    ];
    let go = MoveSpec {
        at_time: 3.01,
        repeat_every: 3.02,
        x: 303.0,
        y: 304.0,
        secs: 305.0,
        ease: Ease::OutSine,
        phase_mask: 0x80,
    };
    let clip = [
        HitKey {
            t: 0.5,
            ox: 411.0,
            oy: 412.0,
            hw_or_r: 413.0,
            hh: 414.0,
            enabled: true,
            interp: Interp::Ease(Ease::OutSine),
        },
        HitKey { t: 1.5, ox: 421.0, interp: Interp::Ease(Ease::InOutSine), ..HitKey::NONE },
        HitKey { t: 2.5, oy: 431.0, interp: Interp::Ease(Ease::Linear), ..HitKey::NONE },
    ];
    let fixed = Hitbox::fixed(HitRole::Both, 401.0, 402.0, Shape::Box { hw: 403.0, hh: 404.0 });
    let beam = BeamSpec {
        at_time: 5.01,
        repeat_every: 520.0,
        ox: 503.0,
        oy: 504.0,
        angle: 505.0,
        length: 506.0,
        width: 507.0,
        telegraph_secs: 5.08,
        active_secs: 5.09,
        phase_mask: 0b100,
        anchor: BeamAnchor::Arena,
        aim: false,
    };
    let minion = MinionSpec {
        at_time: 6.01,
        repeat_every: 6.02,
        x: 603.0,
        y: 604.0,
        half_w: 605.0,
        half_h: 606.0,
        hp: 607.0,
        ttl: 608.0,
        motion: MinionMove::Patrol { dx: 609.0, dy: 610.0, secs: 611.0 },
        death_sfx: SFX_WORM_EXPLODE | SFX_JUMP,
        phase_mask: 0b10,
        max_alive: 12,
        from_boss: true,
        contact: false,
        parryable: false,
        shares_boss_hp: false,
        shape: ShapeKind::Box,
    };
    let any = MinionSpec { phase_mask: 0xFF, ..MinionSpec::NONE };
    let chaser = MinionSpec { motion: MinionMove::Chase { speed: 621.0, fly: true }, parryable: true, ..any };
    let faller = MinionSpec { motion: MinionMove::Fall { gravity: 631.0, vx: 632.0 }, shares_boss_hp: true, ..any };
    let valve = SwitchSpec {
        x: 701.0,
        y: 702.0,
        radius: 703.0,
        cooldown: 704.0,
        action: SwitchAction::MovePlatform { plat_idx: 1, dir: PlatDir::End },
        anchor: SwitchAnchor::Plat(5),
        phase_mask: 0b1000,
    };
    let tail = SwitchSpec {
        action: SwitchAction::OpenHurtbox { box_idx: 9, secs: 711.0 },
        anchor: SwitchAnchor::Boss,
        phase_mask: 0xFF,
        ..SwitchSpec::NONE
    };
    let cue = CueSpec {
        at_time: 8.01,
        repeat_every: 8.02,
        shake: 803.0,
        shake_secs: 8.04,
        sfx: SFX_PLAYER_DEATH,
        phase_mask: 1,
    };
    LevelSpec::new(arena, boss, &triggers, &plats, 0xDEAD_BEEF)
        .with_moves(&[go])
        .with_box(Hitbox { length: 405.0, ..fixed }.phases(0b100_0001).gated())
        .with_clip(Hitbox::animated(HitRole::Hazard, ShapeKind::Circle).looping(9.5), &clip)
        .with_box(Hitbox::fixed(HitRole::Hurt, 0.0, 0.0, Shape::Circle { r: 441.0 }))
        .with_clip(Hitbox::animated(HitRole::Hurt, ShapeKind::Box), &[HitKey { t: 3.5, hh: 451.0, ..HitKey::NONE }])
        .with_beams(&[beam, BeamSpec { aim: true, phase_mask: 0xFF, ..BeamSpec::NONE }])
        .with_minions(&[minion, chaser, faller])
        .with_switches(&[valve, tail])
        .with_cues(&[cue])
        .with_groups(&[
            GroupSpec {
                at_time: 9.01,
                repeat_every: 9.02,
                mode: DeckMode::NoRepeat,
                phase_mask: 0b1100,
                ..GroupSpec::NONE
            }
            .with_members(&[1, 3, 0, 1]),
            GroupSpec { mode: DeckMode::Bag, phase_mask: 0xFF, ..GroupSpec::NONE }.with_members(&[2, 1, 0, 3, 2, 1]),
            GroupSpec::NONE,
        ])
        .with_difficulty(
            DifficultySpec { hp_scale: 0.75, speed_scale: 0.875, max_phase: 2 },
            DifficultySpec { hp_scale: 1.25, speed_scale: 1.375, max_phase: 9 },
        )
}
