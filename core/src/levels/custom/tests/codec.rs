//! Archivo `.chlvl`: ida y vuelta, los mismos bytes que `tools/chlvl.py` y rechazo de archivos danados.
//!
//! `fixtures/*.chlvl` los escribe `python tools/chlvl.py pack` desde el `.json` de al lado, y `tools/test_chlvl.py`
//! comprueba que lo siga haciendo. Si aqui se comparan con `encode_level`, los dos lados escriben igual.
use super::super::super::beam::{BeamAnchor, BeamSpec};
use super::super::super::hitbox::{HitKey, HitRole, Hitbox, Interp, Shape, ShapeKind};
use super::super::super::minion::{MinionMove, MinionSpec};
use super::super::super::platform::Ease;
use super::super::super::proj::Motion;
use super::super::codec::{HEADER_LEN, VERSION, crc32};
use super::*;
use std::vec::Vec;

const FULL_FILE: &[u8] = include_bytes!("fixtures/full.chlvl");
const TRAIN_FILE: &[u8] = include_bytes!("fixtures/train.chlvl");
const TEMPLATE_FILE: &[u8] = include_bytes!("fixtures/template.chlvl");

/// Un valor distinto en cada campo y todas las variantes; el mismo nivel que `fixtures/full.json`, escrito aparte.
fn full() -> LevelSpec {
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
        },
        TriggerSpec {
            speed: 121.0,
            kind: EmitterKind::Spiral,
            aim: true,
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
}

fn encode(spec: &LevelSpec) -> Vec<u8> {
    let mut out = std::vec![0xAA; MAX_LEVEL_BYTES];
    let n = encode_level(spec, &mut out).unwrap();
    assert!(out[n..].iter().all(|b| *b == 0xAA), "no escribe mas alla de lo que dice");
    out.truncate(n);
    out
}

/// Vuelve a sellar un archivo tocado: longitud y CRC correctos.
fn reseal(file: &mut [u8]) {
    let len = (file.len() - HEADER_LEN) as u32;
    let crc = crc32(&file[HEADER_LEN..]);
    file[8..12].copy_from_slice(&len.to_le_bytes());
    file[12..16].copy_from_slice(&crc.to_le_bytes());
}

#[test]
fn every_level_survives_the_round_trip_exactly() {
    let hazard_free = LevelSpec::new(SAMPLE_SPEC.arena, SAMPLE_SPEC.boss, &[], &[], 0);
    for spec in [SAMPLE_SPEC, HAZARD_SPEC, TRAIN_SPEC, full(), hazard_free, super::minions::duel()] {
        let file = encode(&spec);
        assert_eq!(decode_level(&file), Ok(spec));
        assert_eq!(encode(&decode_level(&file).unwrap()), file);
    }
}

#[test]
fn python_and_rust_write_the_same_bytes() {
    assert_eq!(crc32(b"123456789"), 0xCBF4_3926, "el CRC-32 de zip");
    assert_eq!(encode(&full()), FULL_FILE);
    assert_eq!(decode_level(FULL_FILE), Ok(full()));
    assert_eq!(encode(&TRAIN_SPEC), TRAIN_FILE);
    // la plantilla de `init-template` se carga y se juega
    let spec = decode_level(TEMPLATE_FILE).unwrap();
    assert_eq!((spec.n_triggers, spec.n_plats, spec.n_minions, spec.boss.n_phases), (2, 1, 1, 2));
    let mut s = setup_with(&spec);
    run(&mut s, 200);
    assert!(game_ref(&s).fired > 0);
    apply_damage(&mut s, 10_000.0);
    assert!(s.level_won);
}

#[test]
fn any_flipped_bit_and_any_cut_is_rejected() {
    let file = encode(&full());
    for bit in 0..file.len() * 8 {
        let mut bad = file.clone();
        bad[bit / 8] ^= 1 << (bit % 8);
        assert!(decode_level(&bad).is_err(), "bit {bit}");
    }
    for n in 0..file.len() {
        assert_eq!(decode_level(&file[..n]), Err(CodecError::Truncated), "{n} bytes");
        // cortado y vuelto a sellar: el CRC pasa, pero falta contenido
        if n >= HEADER_LEN {
            let mut cut = file[..n].to_vec();
            reseal(&mut cut);
            assert_eq!(decode_level(&cut), Err(CodecError::Truncated), "{n} bytes sellados");
        }
    }
}

#[test]
fn each_kind_of_damage_has_its_own_error() {
    let file = encode(&full());
    // cambia los bytes desde `at` y, si `seal`, vuelve a sellar
    let with = |at: usize, new: &[u8], seal: bool| {
        let mut f = file.clone();
        f[at..at + new.len()].copy_from_slice(new);
        if seal {
            reseal(&mut f);
        }
        decode_level(&f)
    };
    assert_eq!(with(0, b"PNG!", false), Err(CodecError::BadMagic));
    for v in [0, VERSION + 1, u16::MAX] {
        assert_eq!(with(4, &v.to_le_bytes(), false), Err(CodecError::BadVersion(v)));
    }
    assert_eq!(with(6, &[2, 0], false), Err(CodecError::BadFlags(2)));
    assert_eq!(with(12, &[0; 4], false), Err(CodecError::BadCrc));
    assert_eq!(with(HEADER_LEN, &[9], false), Err(CodecError::BadCrc));
    let mut long = file.clone();
    long.push(0);
    assert_eq!(decode_level(&long), Err(CodecError::BadLength));
    reseal(&mut long);
    assert_eq!(decode_level(&long), Err(CodecError::BadLength), "sobra un byte aunque el CRC cuadre");
    for bad in [f32::NAN, -f32::NAN, f32::INFINITY, f32::NEG_INFINITY] {
        assert_eq!(with(HEADER_LEN + 4, &bad.to_le_bytes(), true), Err(CodecError::NotFinite));
    }
    let flag = HEADER_LEN + 16; // arena.hazard_floor
    assert_eq!(with(flag, &[2], true), Err(CodecError::BadValue(2)));
    let count = HEADER_LEN + 17 + 46 + 4; // tras arena, jefe y semilla: cuantos disparadores
    assert_eq!(file[count], 4);
    assert_eq!(with(count, &[17], true), Err(CodecError::TooMany(17)));
    assert_eq!(with(count + 1 + 36, &[4], true), Err(CodecError::BadValue(4)), "un movimiento que no existe");
}

#[test]
fn encode_refuses_what_decode_would_reject() {
    let mut out = [0; MAX_LEVEL_BYTES];
    let mut nan = full();
    nan.beams[1].angle = f32::NAN;
    assert_eq!(encode_level(&nan, &mut out), Err(CodecError::NotFinite));
    let mut lost = full();
    lost.hit.boxes[3].first_key = 200;
    assert_eq!(encode_level(&lost, &mut out), Err(CodecError::BadClip));
    let n = encode(&full()).len();
    for room in [0, HEADER_LEN - 1, HEADER_LEN, n - 1] {
        assert_eq!(encode_level(&full(), &mut out[..room]), Err(CodecError::BufferTooSmall));
    }
    assert_eq!(encode_level(&full(), &mut out[..n]), Ok(n));
    // cuentas danadas en memoria: guarda las tablas llenas, sin salirse
    let mut wild = full();
    (wild.n_triggers, wild.n_cues, wild.hit.n_keys) = (255, 255, 255);
    let back = decode_level(&encode(&wild)).unwrap();
    assert_eq!((back.n_triggers as usize, back.hit.n_keys as usize), (MAX_TRIGGERS, MAX_HIT_KEYS));
}

#[test]
fn the_biggest_level_fits_exactly_and_loading_sanitizes() {
    let f = full();
    let clip = [f.hit.keys[0]; MAX_HIT_KEYS];
    let mut big = LevelSpec::new(f.arena, f.boss, &[f.triggers[0]; 16], &[f.plats[0]; 6], 1)
        .with_moves(&[f.moves[0]; 8])
        .with_beams(&[f.beams[0]; 8])
        .with_minions(&[f.minions[0]; 8])
        .with_switches(&[SwitchSpec { anchor: SwitchAnchor::Plat(0), ..f.switches[1] }; 6])
        .with_cues(&[f.cues[0]; 8])
        .with_clip(f.hit.boxes[0], &clip);
    for _ in 1..MAX_HITBOXES {
        big = big.with_box(f.hit.boxes[0]);
    }
    assert_eq!(encode(&big).len(), MAX_LEVEL_BYTES);
    assert_eq!(decode_level(&encode(&big)), Ok(big));
    // valores posibles pero sin sentido: el archivo es valido y el nivel sale corregido
    let mut odd = f;
    (odd.boss.n_phases, odd.minions[0].hp, odd.triggers[0].repeat_every) = (99, -5.0, 0.0001);
    let got = decode_level(&encode(&odd)).unwrap();
    assert_eq!(got, odd.sanitized());
    assert_eq!((got.boss.n_phases, got.minions[0].hp, got.triggers[0].repeat_every), (4, 1.0, MIN_REPEAT));
}

#[test]
fn random_contents_with_a_valid_seal_never_panic() {
    let mut rng = 0x1234_5678u32;
    let mut next = || {
        rng ^= rng << 13;
        rng ^= rng >> 17;
        rng ^= rng << 5;
        rng
    };
    let mut loaded = 0;
    for file in [encode(&TRAIN_SPEC), encode(&full())] {
        for _ in 0..4000 {
            let mut bad = file.clone();
            for _ in 0..1 + next() % 3 {
                let at = HEADER_LEN + next() as usize % (bad.len() - HEADER_LEN);
                bad[at] = next() as u8;
            }
            reseal(&mut bad);
            let Ok(spec) = decode_level(&bad) else { continue };
            loaded += 1;
            if loaded % 16 == 0 {
                let mut s = setup_with(&spec);
                run(&mut s, 30);
                try_parry(&mut s, 0.0);
            }
        }
    }
    assert!(loaded > 1000, "muchos cambios dan otro nivel valido: {loaded}");
}
