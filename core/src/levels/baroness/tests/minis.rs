use super::super::cupcake::Mode as CupMode;
use super::super::waffle::Mode as WaffleMode;
use super::*;

fn husk_leaves(s: &mut GameState) {
    let id = game_ref(s).husk.id;
    assert!(id != 0);
    game(s).castle.gate = Gate::Intro; // que no salga otro mientras se va
    game(s).castle.t = -100.0;
    secs(s, 6.0);
    assert_eq!(game_ref(s).husk.id, 0, "el resto del minijefe {id} no se fue");
}

#[test]
fn gumball_crosses_spits_and_dies_below_zero() {
    let mut s = alone(DIFF_NORMAL, mini::GUMBALL, 3);
    let (mut min_x, mut max_x, mut spat) = (f32::MAX, f32::MIN, 0);
    for _ in 0..900 {
        play(&mut s, 1);
        let x = game_ref(&s).boss.pos().0;
        (min_x, max_x) = (min_x.min(x), max_x.max(x));
        spat = spat.max(count(&s, PieceKind::Gumball));
    }
    assert!((min_x - -310.0).abs() < 2.0, "tope izquierdo -640 + 330: {min_x}");
    assert!(spat > 3, "chicles en el aire: {spat}");
    hit_main(&mut s, 270.0);
    assert_eq!(game_ref(&s).boss.id(), mini::GUMBALL, "con 0 de vida sigue en pie (health < 0)");
    hit_main(&mut s, 1.0);
    assert_eq!(game_ref(&s).boss.id(), 0);
    assert_eq!(game_ref(&s).mini_dealt, 270.0, "lo que sobra no cuenta");
    husk_leaves(&mut s);
}

#[test]
fn simple_gumball_never_opens() {
    let mut s = alone(DIFF_EASY, mini::GUMBALL, 3);
    secs(&mut s, 12.0);
    assert_eq!(count(&s, PieceKind::Gumball), 0);
}

#[test]
fn waffle_orbits_splits_and_only_dies_while_spinning() {
    let mut s = alone(DIFF_HARD, mini::WAFFLE, 5);
    let (mut radius_ok, mut far, mut opened) = (0, 0.0f32, false);
    for _ in 0..900 {
        play(&mut s, 1);
        let Mini::Waffle(w) = game_ref(&s).boss else { unreachable!() };
        if w.mode == WaffleMode::Move {
            let r = sqrtf((w.x - w.pivot_x()) * (w.x - w.pivot_x()) + (w.y - PIVOT.1) * (w.y - PIVOT.1));
            assert!((r - 200.0).abs() < 1.0, "radio {r}");
            radius_ok += 1;
        }
        for (_, b) in w.pieces() {
            far = far.max((b.x - w.x).abs());
        }
        if w.mode == WaffleMode::Attack && !opened {
            opened = true;
            hit_main(&mut s, 400.0);
            assert_eq!(game_ref(&s).boss.id(), mini::WAFFLE, "atacando no muere");
        }
    }
    assert!(radius_ok > 100 && opened);
    assert!(far > 450.0, "los trozos llegan a explodeDistance: {far}");
    for _ in 0..600 {
        play(&mut s, 1);
        if matches!(game_ref(&s).boss, Mini::Waffle(w) if w.mode == WaffleMode::Move) {
            break;
        }
    }
    hit_main(&mut s, 1.0);
    assert_eq!(game_ref(&s).boss.id(), 0);
    husk_leaves(&mut s);
}

#[test]
fn candy_corn_bounces_climbs_and_drops_minis() {
    for (difficulty, minis) in [(DIFF_EASY, false), (DIFF_NORMAL, true), (DIFF_HARD, true)] {
        let mut s = alone(difficulty, mini::CANDY, 7);
        let (mut lo, mut hi, mut top, mut most) = (f32::MAX, f32::MIN, f32::MIN, 0);
        for _ in 0..1800 {
            play(&mut s, 1);
            let (x, y) = game_ref(&s).boss.pos();
            (lo, top) = (lo.min(x), top.max(y));
            if x < 400.0 {
                hi = hi.max(x);
            }
            most = most.max(count(&s, PieceKind::MiniCandyCorn));
        }
        assert!(lo < -580.0 && hi > 370.0, "{lo} {hi}");
        assert!(top >= 235.0, "nunca subio: {top}");
        assert_eq!(most > 0, minis, "dificultad {difficulty}: {most}");
    }
    let mut s = alone(DIFF_NORMAL, mini::CANDY, 7);
    secs(&mut s, 0.5);
    let m = game_ref(&s).corn[0];
    let b = mini_box(&m);
    assert!(hurts_at(&mut s, b.x, b.y));
    while game_ref(&s).corn[0].alive && shoot_at(&mut s, b.x, b.y, 4.0) && game_ref(&s).corn[0].hp > 0.0 {}
    assert!(!game_ref(&s).corn[0].alive, "el maiz chico se rompe");
    hit_main(&mut s, 225.0);
    assert_eq!(game_ref(&s).boss.id(), 0, "el candy corn muere al llegar a 0");
    husk_leaves(&mut s);
}

#[test]
fn cupcake_slams_and_splashes_from_regular_up() {
    for (difficulty, splashes) in [(DIFF_EASY, false), (DIFF_NORMAL, true)] {
        let mut s = alone(difficulty, mini::CUPCAKE, 9);
        let (mut landed, mut most, mut top) = (0, 0, f32::MIN);
        let mut was = CupMode::Up;
        for _ in 0..900 {
            play(&mut s, 1);
            let Mini::Cupcake(c) = game_ref(&s).boss else { unreachable!() };
            if c.mode == CupMode::Flat && was == CupMode::Down {
                assert_eq!(c.y, -130.0);
                landed += 1;
            }
            (was, top) = (c.mode, top.max(c.y));
            most = most.max(count(&s, PieceKind::Splash));
        }
        assert!(landed >= 3 && top >= 110.0, "{landed} {top}");
        assert_eq!(most > 0, splashes, "{most}");
        hit_main(&mut s, 186.0);
        assert_eq!(game_ref(&s).boss.id(), 0);
        husk_leaves(&mut s);
    }
}

#[test]
fn jawbreaker_hunts_with_a_tail_that_dies_one_by_one() {
    for (difficulty, minis) in [(DIFF_EASY, 0), (DIFF_NORMAL, 1), (DIFF_HARD, 2)] {
        let mut s = alone(difficulty, mini::JAW, 11);
        secs(&mut s, 4.0);
        assert_eq!(count(&s, PieceKind::MiniJawbreaker), minis);
        let Mini::Jaw(j) = game_ref(&s).boss else { unreachable!() };
        let p = &PROPS[difficulty as usize].jaw;
        for (i, (x, y)) in j.minis(p).enumerate() {
            let d = sqrtf((x - j.x) * (x - j.x) + (y - j.y) * (y - j.y));
            assert!(d <= (p.mini_space + 135.0) * (i + 1) as f32 + 1.0 && d > 40.0, "bola {i} a {d}");
        }
        let mut nearest = f32::MAX;
        for _ in 0..600 {
            play(&mut s, 1);
            let (x, y) = game_ref(&s).boss.pos();
            nearest = nearest.min(sqrtf((x + 410.0) * (x + 410.0) + (y - s.y) * (y - s.y)));
        }
        assert!(nearest < 120.0, "persigue al jugador: {nearest}");
        game(&mut s).castle.gate = Gate::Intro; // que no salga otro rompemuelas mientras mueren
        game(&mut s).castle.t = -100.0;
        hit_main(&mut s, 221.0);
        assert_eq!(game_ref(&s).boss.id(), 0);
        assert_eq!(count(&s, PieceKind::MiniJawbreaker), minis.saturating_sub(1), "la ultima muere ya");
        secs(&mut s, 1.0);
        assert_eq!(count(&s, PieceKind::MiniJawbreaker), 0);
        husk_leaves(&mut s);
    }
}
