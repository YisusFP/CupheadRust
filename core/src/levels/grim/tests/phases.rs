use super::super::heads::TorchStep;
use super::super::marchers::{BREATH_FIRE, BREATH_WARN, CROUCH, JUMP};
use super::*;

#[test]
fn phase_one_spits_meteors_and_rings_and_the_tail_warns_first() {
    let mut s = start(DIFF_HARD, 5);
    apply_damage(&mut s, 1900.0 * 0.1); // tramo Generic: con cola
    let (mut meteors, mut rings, mut pinks, mut warned, mut struck) = (0, 0, 0, 0, false);
    for _ in 0..1500 {
        float_at(&mut s, -200.0, 0.0);
        play(&mut s, &pad(0, 0, false, false));
        meteors += pieces(&s, PieceKind::Meteor).len();
        rings += pieces(&s, PieceKind::Ring).len();
        pinks += pieces(&s, PieceKind::Ring).iter().filter(|p| p.pink).count();
        let tail = game_ref(&s).tail;
        assert_eq!(tail.on, !pieces(&s, PieceKind::Tail).is_empty());
        if tail.on {
            let (x, y, _, half_h) = hits::tail_box(&tail);
            if tail.warning() {
                warned += 1;
                assert!(y + half_h < -255.0, "avisando solo asoma: {}", y + half_h);
            } else if y + half_h > 250.0 {
                struck = true;
                assert!(warned > 60, "aviso de {warned} cuadros");
                assert!(hits_player(&mut s, x, 0.0, 10.0, 10.0));
            }
        }
    }
    assert!(meteors > 100 && rings > 100 && pinks > 20 && struck, "{meteors} {rings} {pinks} {struck}");
}

#[test]
fn a_pink_ring_can_be_parried_in_the_real_game() {
    let mut s = start(DIFF_NORMAL, 9);
    let mut parried = false;
    for _ in 0..900 {
        float_at(&mut s, -300.0, 60.0);
        play(&mut s, &pad(0, 0, false, false));
        let Some(ring) = pieces(&s, PieceKind::Ring).into_iter().find(|p| p.pink) else { continue };
        // el jugador salta justo sobre el anillo
        float_at(&mut s, ring.x, ring.y - 40.0);
        (s.invuln_timer, s.parry_ready) = (0.0, true);
        let before = (s.parries_count, pieces(&s, PieceKind::Ring).iter().filter(|p| p.pink).count());
        play(&mut s, &pad(0, 0, true, false));
        assert_eq!(s.parries_count, before.0 + 1);
        assert_eq!(s.hp, 3);
        assert!(pieces(&s, PieceKind::Ring).iter().filter(|p| p.pink).count() < before.1);
        parried = true;
        break;
    }
    assert!(parried);
}

#[test]
fn phase_two_marches_along_the_bottom_and_warns_before_each_jump() {
    let mut s = start(DIFF_NORMAL, 4);
    reach(&mut s, MARCH_STAGE);
    assert_eq!((game_ref(&s).x, game_ref(&s).stage), (exit::LEFT_DRAGON.0, MARCH_STAGE));
    let mut crouched = [false; marchers::N_MARCHERS];
    let (mut jumps, mut warns, mut fires, mut breath_warn) = (0, 0, 0, 0);
    let mut was = [0u8; marchers::N_MARCHERS];
    for _ in 0..1800 {
        float_at(&mut s, 150.0, 0.0);
        play(&mut s, &pad(0, 0, false, false));
        let g = game_ref(&s);
        for (i, m) in g.marchers.all().iter().enumerate() {
            if m.kind == 0 {
                (crouched[i], was[i]) = (false, 0);
                continue;
            }
            if m.mode == CROUCH && was[i] != CROUCH {
                (crouched[i], warns) = (true, warns + 1);
            }
            if m.mode == JUMP && was[i] != JUMP {
                assert!(crouched[i], "salto sin aviso");
                jumps += 1;
            }
            if m.mode < JUMP {
                assert!(m.body.y < -190.0, "camina por la fila de abajo: {}", m.body.y);
            }
            was[i] = m.mode;
        }
        breath_warn += usize::from(g.breath.stage == BREATH_WARN);
        if g.breath.stage == BREATH_FIRE {
            assert!(breath_warn > 10);
            fires += 1;
        }
    }
    assert!(jumps >= 5 && warns >= jumps && fires > 60, "{jumps} saltos, {warns} avisos, {fires} de fuego");
}

#[test]
fn grim_cannot_be_hurt_while_crossing_to_the_left() {
    let mut s = start(DIFF_NORMAL, 4);
    apply_damage(&mut s, 5000.0); // se detiene antes de la fase 3
    assert!(game_ref(&s).life.hp > 1700.0 * 0.33);
    let mut entering = 0;
    while game_ref(&s).leaving {
        float_at(&mut s, 0.0, 0.0);
        play(&mut s, &pad(0, 0, false, false));
        if game_ref(&s).entering {
            let hp = game_ref(&s).life.hp;
            apply_damage(&mut s, 100.0);
            assert_eq!(game_ref(&s).life.hp, hp);
            entering += 1;
        }
    }
    assert!(entering > 60 && game_ref(&s).stage == MARCH_STAGE);
}

#[test]
fn shooting_a_fireball_splits_it_into_four() {
    let mut s = start(DIFF_NORMAL, 6);
    reach(&mut s, HEADS_STAGE);
    let g = game(&mut s);
    g.balls.clear();
    g.spits.clear();
    let p = g.props().heads.unwrap();
    g.spawn_ball(&p, (150.0, 0.0), (400.0, 0.0));
    (g.balls[0].body.vx, g.balls[0].body.vy, g.heads.torch_wait) = (0.0, 0.0, 99.0);
    g.heads.wait = 99.0;
    let mut frames = 0;
    while pieces(&s, PieceKind::Spit).is_empty() {
        float_at(&mut s, -50.0, -40.0);
        s.facing = 1;
        play(&mut s, &pad(1, 0, false, true));
        s.x = -50.0;
        frames += 1;
        assert!(frames < 120, "las balas no la rompieron");
    }
    let spits = pieces(&s, PieceKind::Spit);
    assert_eq!(spits.len(), 4);
    let mut dirs: Vec<(i32, i32)> = spits.iter().map(|p| (p.vx as i32, p.vy as i32)).collect();
    dirs.sort_unstable();
    assert_eq!(dirs, [(-580, 0), (0, -580), (0, 580), (580, 0)]);
    // la bola revienta donde estaba, ya sin chocar
    let pop = pieces(&s, PieceKind::Fireball)[0];
    assert_eq!((pop.state, pop.x, pop.y), (1, 150.0, 0.0));
    assert!(!hits_player(&mut s, 150.0, 60.0, 5.0, 5.0));
}

#[test]
fn the_central_flamethrower_warns_before_both_bursts() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        let mut s = start(difficulty, 8);
        reach(&mut s, HEADS_STAGE);
        let (mut warn, mut bursts, mut was_on) = (0, Vec::new(), false);
        for _ in 0..1500 {
            float_at(&mut s, -200.0, 200.0);
            play(&mut s, &pad(0, 0, false, false));
            let g = game_ref(&s);
            let (step, flame) = (g.heads.torch, g.flame());
            let burning = matches!(g.torch_clock(), Some((true, _)));
            match flame {
                Some((x, y, ..)) if burning => {
                    if !was_on {
                        bursts.push(core::mem::take(&mut warn));
                    }
                    assert!(hits_player(&mut s, x, y, 5.0, 5.0));
                }
                None if step != TorchStep::Wait => {
                    warn += 1;
                    assert!(!hits_player(&mut s, 400.0, 19.0, 5.0, 5.0), "el aviso no dana");
                }
                _ => {}
            }
            was_on = burning;
        }
        assert!(bursts.len() >= 2 && bursts.iter().all(|&w| w > 60), "{bursts:?}");
    }
}
