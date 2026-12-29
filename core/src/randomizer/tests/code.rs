//! Codigos para compartir y partida guardada.
use super::*;

#[test]
fn codes_round_trip_and_forgive_handwriting() {
    for seed in (0..2000).chain([u32::MAX, 0x8000_0000, 0x1234_5678]) {
        for options in 0..=OPT_ALL {
            let shown = text(&encode(seed, options));
            assert_eq!(decode(&shown[..CODE_TEXT - 1]), Ok((seed, options)));
        }
    }
    let show = |seed| String::from_utf8(text(&encode(seed, 0))[..CODE_TEXT - 1].to_vec()).unwrap();
    let seed = (0..).find(|&s| show(s).contains('0') && show(s).contains('1')).unwrap();
    let sloppy = show(seed).replace('-', " ").replace('0', "o").replace('1', "l").to_lowercase();
    assert_eq!(decode(sloppy.as_bytes()), Ok((seed, 0)));
    assert_eq!(decode(show(seed).replace('-', "").as_bytes()), Ok((seed, 0)));
}

#[test]
fn every_typo_and_swap_is_caught() {
    for seed in (0..40).map(next_seed) {
        let good = encode(seed, (seed % 8) as u8);
        for i in 0..CODE_LEN {
            for &other in ALPHABET.iter().filter(|&&c| c != good[i]) {
                let mut bad = good;
                bad[i] = other;
                assert_eq!(decode(&bad), Err(CodeError::Check));
            }
            for j in (0..i).filter(|&j| good[i] != good[j]) {
                let mut bad = good;
                bad.swap(i, j);
                assert_eq!(decode(&bad), Err(CodeError::Check));
            }
        }
    }
}

#[test]
fn bad_codes_say_why() {
    let good = encode(99, 0);
    assert_eq!(decode(b""), Err(CodeError::Length));
    assert_eq!(decode(&good[..9]), Err(CodeError::Length));
    assert_eq!(decode(&[&good[..], b"0"].concat()), Err(CodeError::Length));
    assert_eq!(decode(b"ABCDE-FGH!J"), Err(CodeError::Symbol));
    assert_eq!(decode(b"ABCDE-FGHUJ"), Err(CodeError::Symbol));
    let sealed = |payload: u64| {
        let bits = payload << 8 | u64::from(crc8(&payload.to_be_bytes()));
        core::array::from_fn::<u8, CODE_LEN, _>(|i| ALPHABET[(bits >> (45 - 5 * i) & 31) as usize])
    };
    assert_eq!(decode(&sealed(u64::from(VERSION) << 38 | 99)), Ok((99, 0)));
    assert_eq!(decode(&sealed(u64::from(VERSION + 1) << 38 | 99)), Err(CodeError::Version));
    assert_eq!(decode(&sealed(u64::from(VERSION) << 38 | 1 << 37 | 99)), Err(CodeError::Version), "opcion desconocida");
    assert_eq!(decode(b"00000-00000"), Err(CodeError::Version));
}

#[test]
fn a_saved_run_comes_back_and_damage_is_noticed() {
    let mut run = RandoRun::new(0xCAFE_F00D, OPT_WEAPONS | OPT_CHARM);
    for (i, &entry) in PLACE_ENTRY.iter().enumerate() {
        run.enter(entry);
        run.result(i % 3 != 0);
    }
    run.place = NO_PLACE;
    let bytes = save(&run);
    assert_eq!(load(&bytes), Ok(run));
    for i in 0..SAVE_LEN {
        for bit in 0..8 {
            let mut bad = bytes;
            bad[i] ^= 1 << bit;
            assert!(load(&bad).is_err());
        }
    }
    assert!(load(&[0; SAVE_LEN]).is_err());
}
