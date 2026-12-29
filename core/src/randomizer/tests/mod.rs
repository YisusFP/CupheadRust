use super::code::*;
use super::save::*;
use super::setup::*;
use super::*;
use crate::menu::MenuInput;

mod code;
mod setup;

const MINE: RandoLoadout = RandoLoadout {
    shot_a: WEAPON_BOUNCER,
    shot_b: WEAPON_NONE,
    super_art: SUPER_NONE,
    charm: CHARM_NONE,
    plane_bomb: 0,
};

fn sorted(bosses: &[u8]) -> Vec<u8> {
    let mut v = bosses.to_vec();
    v.sort_unstable();
    v
}

fn loadout_at(run: &mut RandoRun, entry: u8, mine: RandoLoadout) -> RandoLoadout {
    run.enter(entry);
    run.loadout(mine)
}

#[test]
fn every_seed_places_the_17_bosses_once() {
    for seed in 0..20_000 {
        assert_eq!(sorted(&RandoRun::new(seed, 0).boss_at), sorted(&PLACE_ENTRY[..BOSSES]), "semilla {seed}");
    }
}

#[test]
fn every_boss_is_as_likely_in_every_place() {
    const SEEDS: u32 = 34_000; // 2000 por casilla, con desviacion de 43
    let mut seen = [[0u32; 64]; BOSSES];
    for seed in 0..SEEDS {
        for (place, &boss) in RandoRun::new(seed, 0).boss_at.iter().enumerate() {
            seen[place][boss as usize] += 1;
        }
    }
    for (place, row) in seen.iter().enumerate() {
        for &boss in &PLACE_ENTRY[..BOSSES] {
            let n = row[boss as usize];
            assert!((1785..=2215).contains(&n), "lugar {place}, jefe {boss}: {n}");
        }
    }
}

/// Codigos ya repartidos: si esto falla, hay que subir `VERSION`, no cambiar los numeros.
#[test]
fn shared_codes_keep_giving_the_same_challenge() {
    let frozen: [(&str, [u8; BOSSES], [u8; 4]); 2] = [
        ("271C2-NY5J5", [16, 30, 13, 4, 15, 2, 28, 26, 1, 17, 27, 5, 3, 24, 25, 14, 29], [1, 2, 1, 5]),
        ("2534R-C1QHH", [5, 14, 2, 4, 27, 26, 17, 3, 13, 29, 28, 24, 16, 15, 30, 25, 1], [5, 2, 0, 7]),
    ];
    for (code, bosses, first) in frozen {
        let (seed, options) = decode(code.as_bytes()).unwrap();
        let mut run = RandoRun::new(seed, options);
        assert_eq!(run.boss_at, bosses, "{code}");
        let l = loadout_at(&mut run, ENTRY_VEGGIES, MINE);
        assert_eq!([l.shot_a, l.shot_b, l.super_art, l.charm], first, "{code}");
    }
}

#[test]
fn each_option_only_changes_its_own_part() {
    for seed in 0..500 {
        let plain = RandoRun::new(seed, 0);
        for options in 0..=OPT_ALL {
            let mut run = RandoRun::new(seed, options);
            assert_eq!(run.boss_at, plain.boss_at);
            for &entry in &PLACE_ENTRY {
                let all = loadout_at(&mut RandoRun::new(seed, OPT_ALL), entry, MINE);
                let l = loadout_at(&mut run, entry, MINE);
                let from = |bit| if options & bit != 0 { all } else { MINE };
                assert_eq!((l.shot_a, l.shot_b), (from(OPT_WEAPONS).shot_a, from(OPT_WEAPONS).shot_b));
                assert_eq!(l.super_art, from(OPT_SUPER).super_art);
                assert_eq!(l.charm, from(OPT_CHARM).charm);
            }
        }
    }
}

#[test]
fn random_gear_is_valid_varied_and_the_same_for_everyone() {
    let other = RandoLoadout { shot_a: 4, shot_b: 1, super_art: SUPER_BEAM, charm: CHARM_SMOKE_DASH, plane_bomb: 1 };
    let mut pairs = std::collections::BTreeSet::new();
    let mut rest = std::collections::BTreeSet::new();
    for seed in 0..300 {
        let mut run = RandoRun::new(seed, OPT_ALL);
        for &entry in &PLACE_ENTRY {
            let l = loadout_at(&mut run, entry, MINE);
            assert_eq!(l, loadout_at(&mut run, entry, other), "no depende de la partida");
            run.result(false);
            assert_eq!(l, run.loadout(MINE), "el reintento lleva lo mismo");
            assert_ne!(l.shot_a, l.shot_b);
            pairs.insert((l.shot_a, l.shot_b));
            rest.insert((l.super_art, l.charm));
        }
    }
    assert_eq!(pairs.len(), 6 * 5);
    assert_eq!(rest.len(), SUPERS.len() * CHARMS.len());
    assert!(rest.iter().all(|&(_, c)| c != CHARM_NONE && c != CHARM_PIT_SAVER));
}

#[test]
fn without_a_challenge_nothing_changes() {
    let mut none: RandoRun = unsafe { core::mem::zeroed() };
    for entry in 0..=ENTRY_HELL_EXIT {
        assert_eq!(none.enter(entry), entry);
        assert_eq!(none.loadout(MINE), MINE);
        none.result(true);
        assert!(!none.is_cleared(entry));
    }
    assert_eq!((none.cleared, none.deaths, none.finished()), (0, 0, false));
}

#[test]
fn only_bosses_move() {
    let mut run = RandoRun::new(7, OPT_ALL);
    for entry in (0..=ENTRY_HELL_EXIT).filter(|e| !PLACE_ENTRY[..BOSSES].contains(e)) {
        assert_eq!(run.enter(entry), entry);
    }
    assert_eq!(loadout_at(&mut run, ENTRY_SHOP, MINE), MINE, "fuera de los niveles no hay sorteo");
    assert_ne!(loadout_at(&mut run, ENTRY_FOREST, MINE), MINE, "en los Run & Gun si");
}

#[test]
fn winning_clears_the_place_and_not_the_boss() {
    let mut run = (0..).map(|s| RandoRun::new(s, 0)).find(|r| r.fight_at(ENTRY_VEGGIES) != ENTRY_VEGGIES).unwrap();
    let boss = run.enter(ENTRY_VEGGIES);
    run.result(false);
    assert_eq!((run.deaths, run.is_cleared(ENTRY_VEGGIES)), (1, false));
    run.result(true);
    assert!(run.is_cleared(ENTRY_VEGGIES) && !run.is_cleared(boss));
    for &entry in &PLACE_ENTRY[..BOSSES] {
        assert!(entry == ENTRY_VEGGIES || !run.finished());
        run.enter(entry);
        run.result(true);
    }
    assert!(run.finished(), "sin necesidad de los Run & Gun");
}

/// `shared/ffi_randomizer.h` declara lo mismo que `ffi.rs`, con los mismos valores.
#[test]
fn the_header_matches() {
    let h = include_str!("../../../../shared/ffi_randomizer.h");
    let value = |name: &str| {
        let line = h.lines().find(|l| l.starts_with("const ") && l.contains(&format!(" {name} = "))).expect(name);
        let v = line.split(" = ").nth(1).unwrap().split(';').next().unwrap();
        match v.split_once("u << ") {
            Some((a, b)) => a.parse::<u32>().unwrap() << b.parse::<u32>().unwrap(),
            None => v.strip_prefix("0x").map_or_else(|| v.parse().unwrap(), |x| u32::from_str_radix(x, 16).unwrap()),
        }
    };
    for (name, v) in [
        ("RANDO_OPT_WEAPONS", OPT_WEAPONS as u32),
        ("RANDO_OPT_SUPER", OPT_SUPER as u32),
        ("RANDO_OPT_CHARM", OPT_CHARM as u32),
        ("RANDO_BAD_LENGTH", CodeError::Length as u32),
        ("RANDO_BAD_SYMBOL", CodeError::Symbol as u32),
        ("RANDO_BAD_CHECK", CodeError::Check as u32),
        ("RANDO_BAD_VERSION", CodeError::Version as u32),
        ("RANDO_BOSSES", BOSSES as u32),
        ("RANDO_CODE_TEXT", CODE_TEXT as u32),
        ("RANDO_SAVE_LEN", SAVE_LEN as u32),
        ("RANDO_NO_PLACE", NO_PLACE as u32),
        ("RANDO_ROW_WEAPONS", ROW_WEAPONS as u32),
        ("RANDO_ROW_SUPER", ROW_SUPER as u32),
        ("RANDO_ROW_CHARM", ROW_CHARM as u32),
        ("RANDO_ROW_SEED", ROW_SEED as u32),
        ("RANDO_ROW_START", ROW_START as u32),
        ("RANDO_ACT_NONE", ACT_NONE as u32),
        ("RANDO_ACT_MOVE", ACT_MOVE as u32),
        ("RANDO_ACT_CHANGE", ACT_CHANGE as u32),
        ("RANDO_ACT_ERROR", ACT_ERROR as u32),
        ("RANDO_ACT_START", ACT_START as u32),
        ("RANDO_ACT_BACK", ACT_BACK as u32),
    ] {
        assert_eq!(value(name), v, "{name}");
    }
    for l in include_str!("../ffi.rs").lines().filter_map(|l| l.strip_prefix("pub extern \"C\" fn ")) {
        let name = l.split('(').next().unwrap();
        assert!(h.contains(&format!(" {name}(")), "falta {name}");
    }
}

/// Reparto completo de un codigo (PowerShell):
/// `$env:RANDO_CODE="XXXXX-XXXXX"; cargo test --release randomizer::tests::spoiler -- --nocapture`
#[test]
fn spoiler() {
    const NAMES: [&str; PLACES] = [
        "The Root Pack",
        "Goopy Le Grande",
        "Ribby and Croaks",
        "Hilda Berg",
        "Cagney Carnation",
        "Baroness Von Bon Bon",
        "Djimmi the Great",
        "Beppi the Clown",
        "Grim Matchstick",
        "Wally Warbles",
        "Rumor Honeybottoms",
        "Captain Brineybeard",
        "Sally Stageplay",
        "Werner Werman",
        "Dr. Kahl's Robot",
        "Cala Maria",
        "Phantom Express",
        "Forest Follies",
        "Treetop Trouble",
        "Funfair Fever",
        "Funhouse Frazzle",
        "Perilous Piers",
        "Rugged Ridge",
    ];
    const SHOTS: [&str; 6] = ["Peashooter", "Spread", "Chaser", "Lobber", "Charge", "Roundabout"];
    let charm = |c| match c {
        CHARM_HEALTH_UP_1 => "Heart",
        CHARM_SUPER_BUILDER => "Coffee",
        CHARM_SMOKE_DASH => "Smoke Bomb",
        CHARM_PARRY_PLUS => "P. Sugar",
        CHARM_HEALTH_UP_2 => "Twin Heart",
        CHARM_PARRY_ATTACK => "Whetstone",
        _ => "-",
    };
    let code = std::env::var("RANDO_CODE").unwrap_or_default();
    let mut run = if code.is_empty() {
        RandoRun::new(2026, OPT_ALL)
    } else {
        let (seed, options) = decode(code.as_bytes()).unwrap_or_else(|e| panic!("codigo {code}: {e:?}"));
        RandoRun::new(seed, options)
    };
    let shown = text(&encode(run.seed, run.options));
    println!("Codigo {}", core::str::from_utf8(&shown[..CODE_TEXT - 1]).unwrap());
    for (p, &entry) in PLACE_ENTRY.iter().enumerate() {
        let boss = place_of(run.enter(entry)).unwrap();
        let l = run.loadout(MINE);
        let mut gear = Vec::new();
        if run.options & OPT_WEAPONS != 0 {
            gear.push(format!("{} + {}", SHOTS[l.shot_a as usize], SHOTS[l.shot_b as usize]));
        }
        if run.options & OPT_SUPER != 0 {
            gear.push(if l.super_art == SUPER_BEAM { "Super I" } else { "sin super" }.into());
        }
        if run.options & OPT_CHARM != 0 {
            gear.push(charm(l.charm).into());
        }
        println!("{:<21} -> {:<21} {}", NAMES[p], NAMES[boss], gear.join(", "));
    }
}
