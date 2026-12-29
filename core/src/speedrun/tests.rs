//! Las reglas de speedrun.com, una por una, jugadas con eventos como los que manda la plataforma.
use super::*;
use crate::types::*;

const SEC: u32 = 1_000_000;

fn index(id: &str) -> u8 {
    CATEGORIES.iter().position(|c| c.id.to_str() == Ok(id)).unwrap() as u8
}

fn arm(id: &str, difficulty: u8) -> Run {
    Run::armed(index(id), difficulty, false).unwrap()
}

/// Lista y con el reloj andando en una partida limpia.
fn started(id: &str, difficulty: u8) -> Run {
    let mut r = arm(id, difficulty);
    r.event(&Event { kind: EV_FILE, value: 1, ..Event::default() });
    r
}

fn win(r: &mut Run, stage: u8, difficulty: u8) {
    r.tick(SEC, false);
    r.event(&Event { kind: EV_WIN, level: STAGES[stage as usize].level, difficulty, ..Event::default() });
}

fn grade(r: &mut Run, stage: u8, value: u8) {
    r.event(&Event { kind: EV_GRADE, level: STAGES[stage as usize].level, value, ..Event::default() });
}

fn win_all(r: &mut Run, stages: u32, difficulty: u8) {
    (0..STAGE_COUNT as u8).filter(|&s| stages & bit(s) != 0).for_each(|s| win(r, s, difficulty));
}

#[test]
fn every_level_has_its_own_stage() {
    assert_eq!((BOSSES | RUN_GUNS | MAUSOLEUMS).count_ones() as usize, STAGE_COUNT);
    assert_eq!((CONTRACTS.count_ones(), RUN_GUNS.count_ones(), MAUSOLEUMS.count_ones()), (17, 6, 3));
    for (i, s) in STAGES.iter().enumerate().filter(|(_, s)| s.level != NO_LEVEL) {
        assert_eq!(stage_of(s.level), Some(i as u8), "{:?} comparte LEVEL_*", s.name);
    }
    assert_eq!(stage_of(NO_LEVEL), None);
    assert_eq!(STAGES[KING_DICE as usize].level, LEVEL_KING_DICE);
    assert_eq!(STAGES[DEVIL as usize].level, LEVEL_DEVIL);
    assert_eq!(SIMPLE_ROUTE, [LEVEL_BEE, LEVEL_SALLY, LEVEL_TRAIN].map(|l| bit(stage_of(l).unwrap())).iter().sum());
    assert_eq!((miniboss_of(LEVEL_DICE_BOOZE), miniboss_of(LEVEL_DICE_ROULETTE)), (Some(0), Some(8)));
    assert_eq!((miniboss_of(LEVEL_KING_DICE), miniboss_of(LEVEL_VEGGIES)), (None, None));
}

#[test]
fn any_starts_on_file_select_and_ends_on_the_devil() {
    let mut r = arm("any", DIFF_NORMAL);
    r.tick(5 * SEC, false);
    assert_eq!((r.state, r.time_ms(true)), (RUN_ARMED, 0), "no corre antes de elegir partida");
    r.event(&Event { kind: EV_FILE, value: 1, ..Event::default() });
    win_all(&mut r, CONTRACTS | bit(KING_DICE), DIFF_NORMAL);
    assert_eq!(r.state, RUN_ON);
    win(&mut r, DEVIL, DIFF_NORMAL);
    assert_eq!((r.state, r.final_ms, r.splits), (RUN_DONE, 19_000, 19));
    r.tick(SEC, false);
    assert_eq!(r.time_ms(true), 19_000, "el reloj se queda parado");
}

#[test]
fn a_used_file_does_not_start_the_clock() {
    let mut r = arm("any", DIFF_NORMAL);
    r.event(&Event { kind: EV_FILE, value: 0, ..Event::default() });
    assert_eq!(r.state, RUN_ARMED);
}

#[test]
fn loads_only_stop_the_loadless_clock() {
    let mut r = started("any", DIFF_NORMAL);
    r.tick(3 * SEC, false);
    r.tick(2 * SEC, true);
    assert_eq!((r.time_ms(false), r.time_ms(true)), (5_000, 3_000));
}

#[test]
fn title_and_back_is_the_same_run_but_another_file_is_not() {
    let mut r = started("any", DIFF_NORMAL);
    r.tick(SEC, false);
    r.event(&Event { kind: EV_FILE, value: 0, ..Event::default() });
    r.tick(SEC, false);
    assert_eq!((r.state, r.fault, r.time_ms(true)), (RUN_ON, FAULT_NONE, 2_000));
    r.event(&Event { kind: EV_FILE, level: 2, value: 0, ..Event::default() });
    assert_eq!(r.fault, FAULT_OTHER_FILE);
    r.event(&Event { kind: EV_FILE, level: 1, value: 1, ..Event::default() });
    assert_eq!((r.state, r.fault, r.time_ms(true)), (RUN_ON, FAULT_NONE, 0), "una partida limpia reinicia");
}

#[test]
fn a_win_on_another_difficulty_has_to_be_repeated() {
    let mut r = started("any", DIFF_HARD);
    win(&mut r, 0, DIFF_NORMAL);
    assert_eq!((r.done, r.wrong, r.splits), (0, 1, 0));
    win(&mut r, DEVIL, DIFF_HARD);
    assert_eq!(r.state, RUN_ON, "falta repetir el primero");
    win(&mut r, 0, DIFF_HARD);
    win(&mut r, 0, DIFF_NORMAL);
    assert_eq!((r.done & 1, r.wrong), (1, 0), "ya vencido en la buena, otra no estorba");
    win(&mut r, DEVIL, DIFF_HARD);
    assert_eq!(r.state, RUN_DONE);
}

#[test]
fn simple_ends_at_king_dice_door() {
    let door = |difficulty| Event { kind: EV_SELECT, level: LEVEL_KING_DICE, difficulty, ..Event::default() };
    for id in ["any", "simple", "low", "simplelow"] {
        let mut r = started(id, DIFF_EASY);
        win_all(&mut r, SIMPLE_ROUTE, DIFF_EASY);
        r.event(&door(DIFF_NORMAL));
        assert_eq!(r.state, RUN_ON, "{id}: tiene que ser en Simple");
        r.event(&door(DIFF_EASY));
        assert_eq!((r.state, r.final_ms, r.splits), (RUN_DONE, 3_000, 4), "{id}");
    }
    let mut r = started("any", DIFF_NORMAL);
    r.event(&door(DIFF_EASY));
    assert_eq!(r.state, RUN_ON, "en Regular la puerta no es el final");
}

#[test]
fn all_flags_needs_the_run_and_guns_before_the_devil() {
    let mut r = started("allflags", DIFF_NORMAL);
    win_all(&mut r, BOSSES, DIFF_NORMAL);
    assert_eq!(r.state, RUN_ON);
    win_all(&mut r, RUN_GUNS, DIFF_EASY); // no tienen dificultad: da igual lo que diga el estado
    assert_eq!(r.state, RUN_ON, "el reloj para en el K.O. del Diablo, no en el ultimo pendiente");
    win(&mut r, DEVIL, DIFF_NORMAL);
    assert_eq!((r.state, r.splits), (RUN_DONE, 25));

    let mut r = started("allflags", DIFF_EASY);
    win_all(&mut r, CONTRACTS, DIFF_EASY);
    let door = Event { kind: EV_SELECT, level: LEVEL_KING_DICE, difficulty: DIFF_EASY, ..Event::default() };
    r.event(&door);
    assert_eq!(r.state, RUN_ON);
    win_all(&mut r, RUN_GUNS, DIFF_EASY);
    r.event(&door);
    assert_eq!(r.state, RUN_DONE);
}

#[test]
fn low_bans_run_and_guns_mausoleums_coins_and_shopping() {
    for stage in [19, 25] {
        let mut r = started("low", DIFF_NORMAL);
        win(&mut r, stage, DIFF_NORMAL);
        assert_eq!(r.fault, FAULT_LOW);
    }
    for (coins, weapons, charms) in [(1, 1, 0), (0, 3, 0), (0, 1, 1)] {
        let mut r = started("low", DIFF_NORMAL);
        r.inventory(0, 1, 0); // Peashooter no cuenta
        assert_eq!(r.fault, FAULT_NONE);
        r.inventory(coins, weapons, charms);
        assert_eq!(r.fault, FAULT_LOW);
    }
}

#[test]
fn a_faulted_run_leaves_no_record() {
    let mut r = started("any", DIFF_NORMAL);
    r.event(&Event { kind: EV_FAULT, value: FAULT_DEBUG, ..Event::default() });
    win(&mut r, DEVIL, DIFF_NORMAL);
    assert_eq!(r.state, RUN_DONE);
    assert!(Record::of(&r).is_none());
}

#[test]
fn completion_counts_everything_the_file_does() {
    let mut r = started("100", NO_DIFFICULTY);
    win(&mut r, 0, DIFF_EASY);
    assert_eq!(r.done, 0, "en Simple no da el contrato");
    win_all(&mut r, BOSSES, DIFF_NORMAL);
    win_all(&mut r, RUN_GUNS, DIFF_NORMAL);
    r.done |= MAUSOLEUMS; // el II y el III aun no tienen LEVEL_*
    r.inventory(39, 1, 0);
    assert_eq!(r.state, RUN_ON);
    r.inventory(40, 1, 0);
    assert_eq!(r.state, RUN_DONE);

    let mut r = started("200full", NO_DIFFICULTY);
    win_all(&mut r, BOSSES, DIFF_NORMAL);
    assert_eq!(r.done, 0, "200 % pide Experto");
    win_all(&mut r, BOSSES | RUN_GUNS, DIFF_HARD);
    r.done |= MAUSOLEUMS;
    r.inventory(ALL_COINS, SHOP_WEAPONS | 1, SHOP_CHARMS);
    assert_eq!(r.state, RUN_ON, "faltan los minijefes");
    for level in LEVEL_DICE_BOOZE..=LEVEL_DICE_ROULETTE {
        assert_eq!(r.state, RUN_ON);
        r.event(&Event { kind: EV_WIN, level, difficulty: DIFF_HARD, ..Event::default() });
    }
    assert_eq!(r.state, RUN_DONE);
}

#[test]
fn perfect_ranks_keep_the_time_of_the_knockout() {
    let mut r = started("allsp", NO_DIFFICULTY);
    for s in (0..STAGE_COUNT as u8).filter(|&s| (BOSSES | RUN_GUNS) & bit(s) != 0) {
        win(&mut r, s, DIFF_HARD);
        grade(&mut r, s, 12);
        assert_eq!(r.done & bit(s), 0, "A+ no alcanza");
        win(&mut r, s, DIFF_HARD);
        r.tick(4 * SEC, false); // la tarjeta tarda en contar la nota
        grade(&mut r, s, if has_difficulty(s) { 13 } else { 14 });
    }
    assert_eq!(r.state, RUN_DONE);
    assert_eq!(r.final_ms, 25 * 6_000 - 4_000, "vale el K.O., no la nota");
}

#[test]
fn isles_start_on_the_first_level() {
    let mut r = arm("isle2", DIFF_NORMAL);
    r.event(&Event { kind: EV_ENTER, ..Event::default() });
    assert_eq!(r.state, RUN_ARMED, "sin partida valida no empieza");
    r.event(&Event { kind: EV_FILE, value: 1, ..Event::default() });
    r.tick(9 * SEC, false);
    assert_eq!((r.state, r.time_ms(true)), (RUN_ARMED, 0), "el mapa no cuenta");
    r.event(&Event { kind: EV_ENTER, ..Event::default() });
    win_all(&mut r, RUN_GUNS, DIFF_NORMAL);
    assert_eq!(r.state, RUN_ON, "los run and gun son opcionales");
    win_all(&mut r, ISLE2, DIFF_NORMAL);
    assert_eq!((r.state, r.final_ms), (RUN_DONE, 11_000));
}

#[test]
fn single_levels_use_the_card_time() {
    let ko = |ms, difficulty| Event { kind: EV_WIN, level: LEVEL_SLIME, difficulty, ms, value: 0 };
    let mut r = arm("level", NO_DIFFICULTY);
    r.event(&ko(75_500, DIFF_HARD));
    let first = Record::of(&r).unwrap();
    assert_eq!((first.ms, first.key.to_le_bytes()), (75_500, [index("level"), DIFF_HARD, 0, 1]));
    r.event(&ko(70_000, DIFF_HARD));
    assert!(Record::of(&r).unwrap().beats(&first), "el siguiente K.O. es otro intento");
    r.event(&ko(60_000, DIFF_EASY));
    assert!(!Record::of(&r).unwrap().beats(&first), "otra dificultad es otra tabla");
    // modo foto despues del K.O. y otro K.O. sin reiniciar: no cuenta
    r.event(&Event { kind: EV_FAULT, value: FAULT_DEBUG, ..Event::default() });
    r.event(&ko(10_000, DIFF_HARD));
    assert!(Record::of(&r).is_none());
    r.event(&Event { kind: EV_ENTER, ..Event::default() });
    r.event(&ko(65_000, DIFF_HARD));
    assert!(Record::of(&r).unwrap().beats(&first));

    // Highest Grade: B+ en Simple, A+ en Regular, S en Experto
    for (difficulty, best) in [(DIFF_EASY, 9), (DIFF_NORMAL, 12), (DIFF_HARD, 13)] {
        let mut r = arm("levelgrade", NO_DIFFICULTY);
        r.event(&ko(50_000, difficulty));
        grade(&mut r, 1, best - 1);
        assert_eq!(r.state, RUN_ARMED);
        r.event(&ko(51_000, difficulty));
        grade(&mut r, 1, best);
        assert_eq!((r.state, r.final_ms), (RUN_DONE, 51_000));
    }
}

#[test]
fn nmg_bans_two_glitches_and_penalizes_luigi_swaps() {
    let tech = |value| Event { kind: EV_TECH, value, ..Event::default() };
    let nmg = || {
        let mut r = Run::armed(index("any"), DIFF_NORMAL, true).unwrap();
        r.event(&Event { kind: EV_FILE, value: 1, ..Event::default() });
        r
    };
    for t in [TECH_BEPPI_FREEZE, TECH_SALLY_SKIP] {
        let mut r = nmg();
        r.event(&tech(t));
        assert_eq!(r.fault, FAULT_TECH);
    }
    let mut r = nmg();
    r.event(&tech(TECH_LUIGI_SWAP));
    r.event(&tech(TECH_LUIGI_SWAP));
    win(&mut r, DEVIL, DIFF_NORMAL);
    assert_eq!((r.fault, r.final_ms), (FAULT_NONE, 9_000));
    let mut r = started("any", DIFF_NORMAL);
    r.event(&tech(TECH_BEPPI_FREEZE));
    assert_eq!(r.fault, FAULT_NONE, "en 1.1+ se permite");
    assert!(Run::armed(index("low"), DIFF_NORMAL, true).is_none(), "Low% no tiene tabla NMG");
}

#[test]
fn what_can_be_played_depends_on_the_content() {
    let find = |id: &str| &CATEGORIES[index(id) as usize];
    let all = Content { on_map: !0, loose: !0, minibosses: MINIBOSSES, coins: ALL_COINS, fresh_expert: 1 };
    for c in &CATEGORIES {
        for d in [DIFF_EASY, DIFF_NORMAL, DIFF_HARD, NO_DIFFICULTY].into_iter().filter(|&d| c.accepts(d)) {
            assert_eq!(c.missing(d, &all), Missing::default(), "{:?}", c.name);
        }
    }
    // el port hoy: tres islas, sin King Dice ni infierno
    let today = Content { on_map: CONTRACTS | RUN_GUNS | bit(25), loose: BOSSES, coins: 39, ..Content::default() };
    assert_eq!(find("any").missing(DIFF_NORMAL, &today).stages, bit(KING_DICE) | bit(DEVIL));
    assert_eq!(find("any").missing(DIFF_EASY, &today).stages, bit(KING_DICE));
    assert_eq!(find("low").missing(DIFF_EASY, &today).stages, bit(KING_DICE));
    assert_eq!(find("100").missing(NO_DIFFICULTY, &today).coins, 1);
    assert_eq!(find("isle1").missing(DIFF_NORMAL, &today), Missing::default());
    assert_eq!(find("isle1").missing(DIFF_HARD, &today).fresh_expert, 1);
    assert_eq!(find("isle3").missing(DIFF_HARD, &today), Missing::default());
}

#[test]
fn records_survive_the_file_and_reject_damage() {
    let mut r = started("isle1", DIFF_NORMAL);
    r.event(&Event { kind: EV_ENTER, ..Event::default() });
    win_all(&mut r, ISLE1, DIFF_NORMAL);
    let mut old = Record::of(&r).unwrap();
    assert!(old.valid());
    let mut faster = started("isle1", DIFF_NORMAL);
    faster.event(&Event { kind: EV_ENTER, ..Event::default() });
    assert_eq!(old.delta(&faster), NO_DELTA);
    win(&mut faster, 3, DIFF_NORMAL); // en otro orden: la marca lo hizo cuarto, a los 4 s
    assert_eq!(old.delta(&faster), -3_000);
    old.split_ms[2] ^= 1;
    assert!(!old.valid());
    assert!(!Record { key: 0xFF, ..old }.valid());
}

#[test]
fn time_reads_like_speedrun_com() {
    for (ms, text) in [
        (0, "0.000"),
        (9_876, "9.876"),
        (59_999, "59.999"),
        (62_345, "1:02.345"),
        (1_619_560, "26:59.560"),
        (3_723_456, "1:02:03.456"),
        (u32::MAX, "1193:02:47.295"),
    ] {
        let mut out = [0xFF; 16];
        let n = format_time(ms, &mut out);
        assert_eq!((core::str::from_utf8(&out[..n]).unwrap(), out[n]), (text, 0));
    }
}

#[test]
fn header_matches_rust() {
    let header = include_str!("../../../shared/ffi_speedrun.h");
    let value = |name: &str| {
        let line =
            header.lines().find(|l| l.contains(&format!(" {name} = "))).unwrap_or_else(|| panic!("falta {name}"));
        let v = line.split(" = ").nth(1).unwrap().split(';').next().unwrap();
        v.strip_prefix("0x").map_or_else(|| v.parse().unwrap(), |h| u32::from_str_radix(h, 16).unwrap())
    };
    macro_rules! same { ($($n:ident)*) => { $(assert_eq!(value(stringify!($n)), $n as u32, stringify!($n));)* } }
    same!(RUN_OFF RUN_ARMED RUN_ON RUN_DONE FAULT_NONE FAULT_LOW FAULT_OTHER_FILE FAULT_TECH FAULT_DEBUG);
    same!(EV_FILE EV_SELECT EV_ENTER EV_WIN EV_GRADE EV_TECH EV_FAULT);
    same!(TECH_BEPPI_FREEZE TECH_SALLY_SKIP TECH_LUIGI_SWAP);
    assert_eq!(value("SPEEDRUN_STAGES"), STAGE_COUNT as u32);
    assert_eq!((value("SPEEDRUN_NO_STAGE"), value("SPEEDRUN_NO_DIFFICULTY")), (NO_STAGE as u32, NO_DIFFICULTY as u32));
    let starts = ["RUN_START_FILE", "RUN_START_FIRST_LEVEL", "RUN_START_CARD"].map(value);
    assert_eq!(starts, [Start::File, Start::FirstLevel, Start::Card].map(|s| s as u32));
    let size = |name: &str| -> usize {
        let key = format!("static_assert(sizeof({name}) == ");
        header.split(&key).nth(1).unwrap().split(',').next().unwrap().parse().unwrap()
    };
    assert_eq!(size("SpeedrunRun"), size_of::<Run>());
    assert_eq!(size("SpeedrunEvent"), size_of::<Event>());
    assert_eq!(size("SpeedrunRecord"), size_of::<Record>());
    assert_eq!(size("SpeedrunContent"), size_of::<Content>());
    assert_eq!(size("SpeedrunMissing"), size_of::<Missing>());
    assert_eq!((core::mem::offset_of!(Run, split_ms), core::mem::offset_of!(Run, state)), (44, 191));
}
