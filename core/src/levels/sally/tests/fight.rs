use super::*;

#[derive(Default)]
struct Seen {
    stages: Vec<u8>,
    kinds: Vec<PieceKind>,
    secret: bool,
    husband: bool,
    hp_at: [f32; 4],
}

/// Corre hasta el K.O. quitando `dmg` cada 10 cuadros al jefe en escena, con el jugador flotando fuera de todo.
fn run_to_ko(s: &mut GameState, dmg: f32, seen: &mut Seen) -> u32 {
    for f in 0..60 * 400 {
        // alterna de lado para que ratones, paraguas y rosas tengan a quien seguir
        let x = if (f / 600) % 2 == 0 { -300.0 } else { 300.0 };
        float(s, x, -120.0);
        if f % 10 == 0 {
            apply_damage(s, dmg);
        }
        let v = view(s);
        if seen.stages.last() != Some(&v.stage) {
            seen.stages.push(v.stage);
            seen.hp_at[v.stage as usize] = v.hp;
        }
        for p in v.pieces() {
            if !seen.kinds.contains(&p.kind) {
                seen.kinds.push(p.kind);
            }
        }
        seen.secret |= v.secret;
        seen.husband |= v.husband_on;
        assert!(v.x.abs() <= 900.0 && v.y <= 900.0 && v.angel_x.abs() <= 700.0, "cuadro {f}: {} {}", v.x, v.y);
        if v.dead {
            return f;
        }
    }
    panic!("sin K.O.: fase {} vida {}", view(s).stage, view(s).hp);
}

#[test]
fn normal_route_reaches_ko_through_every_act() {
    let mut s = start(DIFF_NORMAL, 3);
    let mut seen = Seen::default();
    let f = run_to_ko(&mut s, 2.0, &mut seen);
    assert_eq!(seen.stages, [0, 1, 2, 3]);
    assert!(!seen.secret && !seen.husband);
    use PieceKind::*;
    for k in [Fan, Heart, Mouse, Window, Bottle, Meteor, Wave, Bolt, Umbrella, Rose] {
        assert!(seen.kinds.contains(&k), "falta {k:?} tras {f} cuadros: {:?}", seen.kinds);
    }
    assert!(!seen.kinds.contains(&Ruler) && !seen.kinds.contains(&Cherub));
    assert!(s.level_won);
    // umbrales 0.72 / 0.43 / 0.14 de 1400
    for (at, hp) in seen.hp_at.iter().zip([1400.0, 1008.0, 602.0, 196.0]) {
        assert!(*at <= hp + 0.1 && *at > hp - 3.0, "{at} / {hp}");
    }
}

/// Se para sobre el querubin `side` hasta que queda enganchado.
fn sink(s: &mut GameState, side: usize) {
    let x = [-478.35, 488.65][side];
    (s.x, s.y, s.y_norm, s.grounded) = (x, 160.0, 0.0, false);
    for f in 0..180 {
        s.invuln_timer = 1.0;
        frame(s);
        if game_ref(s).church.latched(side) {
            // Steam 232116: toca en f303 (y 475.63) y queda en 399.63 hacia f360
            assert!((55..75).contains(&f), "{f}");
            return;
        }
    }
    panic!("no bajo: y={} suelo={} cupido={}", s.y, s.ground_y, game_ref(s).church.cupid_y[side]);
}

#[test]
fn secret_route_drops_the_chandelier_and_changes_house_and_goddess() {
    let mut s = start(DIFF_NORMAL, 7);
    sink(&mut s, 0);
    assert!(!view(&s).secret);
    sink(&mut s, 1);
    for _ in 0..600 {
        float(&mut s, 0.0, -120.0);
        if view(&s).secret {
            break;
        }
    }
    let v = view(&s);
    assert!(v.secret && v.chandelier_t >= 0.0);
    // Steam 232116 f1834: la vida salta a 1007
    assert!((v.hp - 1007.0).abs() < 0.01, "{}", v.hp);
    let mut seen = Seen::default();
    run_to_ko(&mut s, 2.0, &mut seen);
    assert_eq!(seen.stages, [1, 2, 3]);
    use PieceKind::*;
    for k in [Ruler, Cherub, FireWheel] {
        assert!(seen.kinds.contains(&k), "falta {k:?}: {:?}", seen.kinds);
    }
    assert!(!seen.kinds.contains(&Bottle) && seen.husband);
}

#[test]
fn simple_has_no_secret_route_and_ends_at_the_goddess() {
    let mut s = start(DIFF_EASY, 11);
    (s.x, s.y, s.grounded) = (-478.35, 160.0, false);
    for _ in 0..300 {
        s.invuln_timer = 1.0;
        frame(&mut s);
    }
    assert_eq!(view(&s).cupid_y, [477.0; 2]);
    let mut seen = Seen::default();
    run_to_ko(&mut s, 3.0, &mut seen);
    assert_eq!(seen.stages, [0, 1, 2]);
    assert!(!seen.kinds.contains(&PieceKind::Rose));
}

#[test]
fn expert_reaches_ko_with_several_seeds() {
    for seed in [1, 2, 5, 8] {
        let mut s = start(DIFF_HARD, seed);
        assert_eq!(view(&s).max_hp, 1700.0);
        run_to_ko(&mut s, 3.0, &mut Seen::default());
    }
}

#[test]
fn view_crosses_the_ffi() {
    let mut s = start(DIFF_NORMAL, 1);
    let mut out = core::mem::MaybeUninit::<SallyView>::uninit();
    assert_eq!(crate::sally_view(&*s, out.as_mut_ptr()), 1);
    let v = unsafe { out.assume_init() };
    assert_eq!((v.x, v.y, v.hp, s.level_id), (340.0, 53.0, 1400.0, LEVEL_SALLY));
    s.level_id = LEVEL_GRIM;
    assert_eq!(crate::sally_view(&*s, core::ptr::null_mut()), 0);
}

#[test]
fn a_shot_window_dies_without_hurting_the_boss() {
    let mut s = start(DIFF_NORMAL, 3);
    apply_damage(&mut s, 400.0);
    for _ in 0..3000 {
        float(&mut s, -300.0, -120.0);
        if !pieces(&s, PieceKind::Window).is_empty() {
            break;
        }
    }
    let w = pieces(&s, PieceKind::Window)[0];
    let hp = view(&s).hp;
    assert!(circle_hits(&mut s, w.x, w.y + 20.0, 4.0));
    apply_damage(&mut s, 15.0);
    assert!(pieces(&s, PieceKind::Window)[0].warning);
    assert_eq!(view(&s).hp, hp);
}

#[test]
fn a_mouse_breaks_on_the_player() {
    let mut s = start(DIFF_NORMAL, 9);
    let (x, y) = (s.x, s.y);
    let g = game(&mut s);
    let p = g.props();
    shots::mouse(&mut g.shots, (x, y + 40.0), 1.0, p);
    assert!(super::super::hits_player(&mut s, x, y + 57.0, 25.0, 52.0));
    assert!(pieces(&s, PieceKind::Mouse).is_empty());
    assert_eq!((pieces(&s, PieceKind::Burst).len(), pieces(&s, PieceKind::Debris).len()), (1, 3));
    for _ in 0..90 {
        game(&mut s).step_shots((x, y), DT);
    }
    assert!(pieces(&s, PieceKind::Burst).is_empty() && pieces(&s, PieceKind::Debris).is_empty());
}

#[test]
fn the_groom_stops_walking_while_sally_is_hit() {
    // `OnDamageTaken` toca `OhNo` (1.08 s) y `husband_move_cr` espera a que acabe
    let mut s = start(DIFF_NORMAL, 9);
    for _ in 0..30 {
        frame(&mut s);
    }
    game(&mut s).target = Target::Sally;
    apply_damage(&mut s, 4.0);
    let at = view(&s).groom_x;
    for _ in 0..60 {
        frame(&mut s);
    }
    assert!(view(&s).groom == 4 && view(&s).groom_x == at);
    for _ in 0..10 {
        frame(&mut s);
    }
    assert!(view(&s).groom_x != at);
}
