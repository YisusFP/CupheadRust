//! Archivo `.chlvl`: ida y vuelta, los mismos bytes que `tools/chlvl.py` y rechazo de archivos danados.
//!
//! `fixtures/*.chlvl` los escribe `python tools/chlvl.py pack` desde el `.json` de al lado, y `tools/test_chlvl.py`
//! comprueba que lo siga haciendo. Si aqui se comparan con `encode_level`, los dos lados escriben igual.
use super::super::codec::{HEADER_LEN, VERSION, crc32};
use super::codec_full::full;
use super::*;
use std::vec::Vec;

const FULL_FILE: &[u8] = include_bytes!("fixtures/full.chlvl");
const TRAIN_FILE: &[u8] = include_bytes!("fixtures/train.chlvl");
const TEMPLATE_FILE: &[u8] = include_bytes!("fixtures/template.chlvl");
pub(super) const FLIGHT_FILE: &[u8] = include_bytes!("fixtures/flight.chlvl");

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
    assert_eq!((spec.n_triggers, spec.n_plats, spec.n_minions, spec.boss.n_phases), (3, 1, 1, 2));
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
    for v in [0, 1, VERSION + 1, u16::MAX] {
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
    let count = HEADER_LEN + 17 + 46 + 18 + 4; // tras arena, jefe, dificultades y semilla: cuantos disparadores
    assert_eq!(file[count], 4);
    assert_eq!(with(count, &[33], true), Err(CodecError::TooMany(33)));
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
    let mut big = LevelSpec::new(f.arena, f.boss, &[f.triggers[0]; MAX_TRIGGERS], &[f.plats[0]; 6], 1)
        .with_moves(&[f.moves[0]; MAX_MOVES])
        .with_beams(&[f.beams[0]; 8])
        .with_minions(&[f.minions[0]; MAX_MINION_SPECS])
        .with_switches(&[SwitchSpec { anchor: SwitchAnchor::Plat(0), ..f.switches[1] }; 6])
        .with_cues(&[f.cues[0]; MAX_CUES])
        .with_groups(&[f.groups[1]; MAX_GROUPS])
        .with_flight(FlightSpec::PLANE)
        .with_routes(&[RouteSpec::new(RouteShape::Curve, &[[1.0, 2.0]; MAX_ROUTE_POINTS], 3.0); MAX_ROUTES])
        .with_waves(&[WaveSpec::NONE; MAX_WAVES])
        .with_rides(&[RideSpec::NONE; MAX_RIDES])
        .with_guns(&[GunSpec::NONE; MAX_GUNS])
        .with_clip(f.hit.boxes[0], &clip);
    for _ in 1..MAX_HITBOXES {
        big = big.with_box(f.hit.boxes[0]);
    }
    assert_eq!(encode(&big).len(), MAX_LEVEL_BYTES);
    assert_eq!(decode_level(&encode(&big)), Ok(big));
    // valores posibles pero sin sentido: el archivo es valido y el nivel sale corregido
    let mut odd = f;
    (odd.boss.n_phases, odd.minions[0].hp, odd.triggers[0].repeat_every) = (99, -5.0, 0.0001);
    (odd.simple.hp_scale, odd.groups[0].repeat_every) = (-1.0, 0.0001);
    let got = decode_level(&encode(&odd)).unwrap();
    assert_eq!(got, odd.sanitized());
    assert_eq!((got.boss.n_phases, got.minions[0].hp, got.triggers[0].repeat_every), (4, 1.0, MIN_REPEAT));
    assert_eq!((got.simple.hp_scale, got.groups[0].repeat_every), (1.0, MIN_REPEAT));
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

#[test]
fn a_round_minion_does_not_fit_in_this_version() {
    use super::super::super::minion::MinionSpec;
    let mut spec = full();
    spec.minions[0] = MinionSpec::circle(30.0);
    let mut buf = [0u8; MAX_LEVEL_BYTES];
    assert_eq!(encode_level(&spec, &mut buf), Err(CodecError::BadValue(1)), "antes que guardarlo como caja");
}
