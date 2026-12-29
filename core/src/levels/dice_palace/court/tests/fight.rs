//! La pelea final contra la traza 20261222_001942 (Normal, con K.O.) y peleas completas en las tres dificultades.
use super::cards::{CLUB, HEART, N_CARDS};
use super::steam::clip_of;
use super::*;

/// Cuadro en el que la ficha llega a la meta y tanda con la que empieza (`cardString` 7, `cardSideOrder` desde el principio).
const BATTLE_AT: usize = 401;
const FIRST_SET: u8 = 7;

/// El jugador, su vida y la del jefe son los de la traza. Las cartas, los brazos y los clips corren solos: tienen que salir a la
/// vez que en Steam, alcanzar al jugador en los dos golpes que recibio y en ninguno mas, y estar a tiro en cada parry.
#[test]
fn the_final_fight_matches_steam() {
    let Some(t) = trace::load("dicepalacemain_20261222_001942") else { return };
    let clips: Vec<u8> = t.clips.iter().filter(|c| c.1 == "KingDice").map(|c| clip_of(&c.2)).collect();
    let mut s = start(DIFF_NORMAL, 1);
    {
        let mut g = *game(&mut s);
        (g.king.clip, g.king.t) =
            (king::IDLE, t.clips.iter().find(|c| c.0 == BATTLE_AT).unwrap().3 % 1.0 * 32.0 / 24.0);
        g.hub.moved = 13;
        g.start_battle(&mut s);
        (g.volley.side, g.volley.set) = (0, FIRST_SET);
        g.king.on_left = true;
        *game(&mut s) = g;
    }
    let (mut off, mut late, mut streak, mut was_paused, mut hits) = (0, 0, 0, false, Vec::new());
    let (mut born, mut parried) = (Vec::new(), 0);
    let end = t.rows.iter().position(|r| r.boss <= 0.0).unwrap();
    for k in BATTLE_AT..end {
        let r = &t.rows[k];
        // un parry en el cuadro justo del cambio de clip lo retrasa toda la pausa: esos cuadros no cuentan
        streak = if game_ref(&s).king.clip == clips[k] { 0 } else { streak + !r.paused as usize };
        (off, late) = (off + (streak > 0) as usize, late.max(streak));
        (s.x, s.y) = r.at;
        let (px, py, hw, hh) = r.body;
        let safe = k > BATTLE_AT && t.rows[k - 1].hp > r.hp || hits.last().is_some_and(|h| k < h + 121);
        if !safe && !r.paused && hits_player(&mut s, px, py, hw, hh) {
            hits.push(k);
        }
        if r.parry && !was_paused {
            assert!(game(&mut s).parry_card(px, py).is_some(), "f{k}: ninguna carta rosa a tiro");
            parried += 1;
        }
        was_paused = r.paused;
        if !r.paused {
            let before: Vec<bool> = game_ref(&s).cards.all().iter().map(|c| c.kind != 0).collect();
            update(&mut s, DT);
            let g = game_ref(&s);
            for i in (0..N_CARDS).filter(|&i| !before[i] && g.cards.all()[i].kind != 0) {
                born.push((k + 1, g.cards[i]));
            }
        }
    }
    let theirs: Vec<_> = t.births.iter().filter(|b| b.frame < end && b.name.ends_with("_Card")).collect();
    let moving = |a: usize, b: usize| t.rows[a.min(b)..a.max(b)].iter().filter(|r| !r.paused).count();
    let gap = born.iter().zip(&theirs).map(|(a, b)| moving(a.0, b.frame)).max().unwrap();
    std::println!(
        "fuera {off}, tarde {late}, cartas {} ({}), desfase {gap}, parrys {parried}, golpes {hits:?}",
        born.len(),
        theirs.len()
    );
    assert_eq!(born.len(), theirs.len());
    for ((f, c), b) in born.iter().zip(&theirs) {
        assert_eq!(c.kind, if b.name.contains("Pink") { HEART } else { CLUB }, "f{f}");
        near(c.x, b.at.0, 0.01, "carta x");
        near(cards::Card::y(), b.at.1, 0.01, "carta y");
    }
    assert!(gap <= 2 && late <= 1, "desfase {gap}, tarde {late}");
    // la vida baja en f2120 y f4311
    assert_eq!(hits.len(), 2, "{hits:?}");
    assert!(hits[0].abs_diff(2119) <= 1 && hits[1].abs_diff(4310) <= 1, "{hits:?}");
}

/// `F_AV` de la misma traza: caja de los brazos (centro y semiejes del AABB) en el cuadro del clip que dice `_boss.csv`.
#[test]
fn the_arms_sit_where_steam_puts_them() {
    let cases: [(u8, bool, f32, [f32; 4]); 6] = [
        (king::ATTACK, true, 8.91, [-411.75, 65.96, 110.3, 152.96]),
        (king::ATTACK, true, 13.68, [-369.21, -9.99, 196.2, 198.79]),
        (king::ATTACK, true, 23.3, [-465.55, 1.33, 101.57, 235.09]),
        (king::ATTACK_LOOP, true, 4.1, [-465.44, -32.7, 98.32, 270.52]),
        (king::ATTACK_LOOP, true, 8.9, [-470.77, -42.14, 107.79, 270.28]),
        (king::ATTACK_LOOP, false, 14.19, [459.43, -37.96, 112.26, 271.19]),
    ];
    for (clip, left, frame, want) in cases {
        let mut k = king::King::new(0.0);
        (k.clip, k.left, k.t) = (clip, left, frame / 24.0);
        let (x, y, hw, hh, a) = k.arm().expect("brazo");
        let (sn, cs) = (crate::math::sinf(a).abs(), crate::math::cosf(a).abs());
        let got = [x, y, hw * cs + hh * sn, hw * sn + hh * cs];
        got.iter().zip(want).for_each(|(g, w)| near(*g, w, 1.0, "brazo"));
    }
    let mut k = king::King::new(0.0);
    (k.clip, k.t) = (king::ATTACK, 6.5 / 24.0);
    assert!(k.arm().is_none(), "se enciende en el cuadro 7");
}

/// El brazo frena las balas sin contar como golpe; el Rey Dado solo recibe dano en la pelea.
#[test]
fn bullets_stop_at_the_arm_and_only_hurt_during_the_fight() {
    let mut s = start(DIFF_NORMAL, 3);
    let (x, y, ..) = hits::BODY;
    assert!(!circle_hits(&mut s, x, y, 5.0) && !vulnerable(&s), "en el tablero las balas lo atraviesan");
    let mut g = *game(&mut s);
    g.start_battle(&mut s);
    (g.king.clip, g.king.left, g.king.t) = (king::ATTACK_LOOP, true, 76.0 / 60.0);
    *game(&mut s) = g;
    let hp = g.life.hp;
    assert!(circle_hits(&mut s, x, y, 5.0) && target_damageable(&s));
    apply_damage(&mut s, 4.0);
    assert_eq!(game_ref(&s).life.hp, hp - 4.0);
    // Steam f546: la bala que venia de x = -327 muere en -364,5
    assert!(!circle_hits(&mut s, -327.0, -198.0, PEASHOT_RADIUS));
    assert!(circle_hits(&mut s, -364.5, -198.0, PEASHOT_RADIUS) && vulnerable(&s) && !target_damageable(&s));
}

/// `EndBoardGame`: `CleanUpRetry` vacia la cuenta, pero nadie vuelve a tocar las casillas de la escena; el dado se destruye.
#[test]
fn the_board_keeps_its_spaces_during_the_fight() {
    let mut s = start(DIFF_NORMAL, 3);
    let mut g = *game(&mut s);
    (g.hub.safe, g.cleared, g.hub.hearts) = (0b1000_0101, 0b1000_0101, [1, -1, 9]);
    *game(&mut s) = g;
    let before = CourtView::of(&s);
    assert_eq!((before.safe, before.hearts), (0b1000_0101, 1 << 1 | 1 << 9));
    g.start_battle(&mut s);
    *game(&mut s) = g;
    let v = CourtView::of(&s);
    assert!(v.battle);
    assert_eq!((v.safe, v.hearts, v.die), (before.safe, before.hearts, die::HIDDEN));
    assert_eq!(hub(&s).safe, 0, "lo guardado si empieza de cero");
}

/// El parry a una carta da un cuarto de carta y no la rompe; el del dado no da nada.
#[test]
fn parries_pay_like_in_steam() {
    let mut s = start(DIFF_NORMAL, 3);
    while !game_ref(&s).die.on {
        update(&mut s, DT);
    }
    (s.x, s.parry_timer, s.grounded) = (game_ref(&s).die.x, 0.2, false);
    let y = game_ref(&s).die.y + 60.0;
    s.super_meter = 5.0;
    assert!(try_parry(&mut s, y));
    assert_eq!(s.super_meter, 5.0, "Steam 001942 f311: sigue en 0,25");
    assert!(!game_ref(&s).die.on && s.hitstop_timer > 0.0);
    let mut g = *game(&mut s);
    g.start_battle(&mut s);
    let mut v = g.volley;
    v.set = 0;
    g.volley = v;
    *game(&mut s) = g;
    while !game_ref(&s).cards.active().iter().any(|c| c.kind == HEART) {
        update(&mut s, DT);
    }
    let heart = *game_ref(&s).cards.active().iter().find(|c| c.kind == HEART).unwrap();
    let (x, y, _, hh) = heart.area();
    (s.x, s.parry_timer) = (x, 0.2);
    assert!(try_parry(&mut s, y + hh + 60.0));
    assert_eq!(s.super_meter, 7.5, "Steam f567: 3 -> 5,5");
    s.parry_timer = 0.2;
    assert!(!try_parry(&mut s, y + hh + 60.0), "0,4 s sin poder repetir");
    (0..25).for_each(|_| update(&mut s, DT));
    s.x = game_ref(&s).cards.active().iter().find(|c| c.kind == HEART).unwrap().x;
    s.parry_timer = 0.2;
    assert!(try_parry(&mut s, y + hh + 60.0), "vuelve a ser rosa");
}

/// Palacio completo sin minijefes: tiradas hasta la meta y K.O., en las tres dificultades.
#[test]
fn a_whole_visit_ends_in_a_knockout() {
    for (difficulty, hp) in [(DIFF_EASY, 600.0), (DIFF_NORMAL, 600.0), (DIFF_HARD, 750.0)] {
        for seed in [1, 9, 77] {
            let mut s = start(difficulty, seed);
            game(&mut s).hub.safe = 0b111_1111_1111; // todos los minijefes ganados
            let (mut frames, mut most) = (0, 0);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 300, "dificultad {difficulty}, semilla {seed}: {:?}", game_ref(&s).board.step);
                (s.hp, s.invuln_timer) = (3, 1.0);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                let g = game(&mut s);
                if g.die.on {
                    g.die.parry();
                }
                assert_eq!(g.board.next, 0, "no hay casillas con minijefe");
                if g.battle && frames % 6 == 0 {
                    assert_eq!(g.life.max_hp, hp);
                    apply_damage(&mut s, 4.0);
                }
                let v = CourtView::of(&s);
                most = most.max(v.n_cards);
                assert!(v.marker_x.abs() < 440.0 && v.king_t >= 0.0 && s.enemy.hp.is_finite());
            }
            assert!(most as usize <= N_CARDS && most > 8, "{most} cartas a la vez");
            let clip = game_ref(&s).king.clip;
            assert_eq!(clip, king::DEATH);
        }
    }
}

/// Al caer en un minijefe la casilla ya cuenta como ganada, pero su numero se ve hasta que se vuelve al tablero.
#[test]
fn a_square_is_drawn_cleared_only_on_the_next_visit() {
    let mut s = start(DIFF_NORMAL, 5);
    game(&mut s).hub.hearts = [-1; 3];
    while s.level_id == LEVEL_KING_DICE && game_ref(&s).board.next == 0 {
        update(&mut s, DT);
        let g = game(&mut s);
        if g.die.on && g.die.face() == 2 {
            g.die.parry();
        }
        assert_eq!(CourtView::of(&s).safe, 0, "{:?}", game_ref(&s).board.step);
    }
    let hub = hub(&s);
    assert_ne!(hub.safe, 0);
    crate::game_init_dice(&mut *s, LEVEL_KING_DICE, 5);
    crate::dice_hub_enter(&mut *s, &hub);
    assert_eq!(CourtView::of(&s).safe, hub.safe);
}

/// Volver a empezar: la casilla 13 regresa la ficha a la salida y ya no vuelve a hacerlo.
#[test]
fn start_over_sends_the_marker_back_once() {
    let mut s = start(DIFF_NORMAL, 5);
    let g = game(&mut s);
    (g.hub.moved, g.hub.hearts) = (12, [-1; 3]);
    let mut lowest = 14;
    for _ in 0..60 * 30 {
        update(&mut s, DT);
        let g = game(&mut s);
        if g.die.on && g.die.face() == 1 {
            g.die.parry();
        }
        lowest = lowest.min(g.board.to);
        if g.board.step == board::Step::Rewound {
            break;
        }
    }
    let g = game_ref(&s);
    assert_eq!((lowest, g.hub.moved, g.hub.space(12)), (0, 0, Space::Free));
    assert_eq!(g.cues[Cue::StartOver as usize], 1);
    assert_eq!(CourtView::of(&s).safe, 1 << 12, "esta si cambia en el acto");
    assert_eq!(g.cues[Cue::Counter as usize], 14, "una casilla y trece de vuelta");
}
