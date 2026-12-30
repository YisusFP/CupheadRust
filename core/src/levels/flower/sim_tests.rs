use super::anim_man_gen as am;
use super::sim::*;

fn run(s: &mut FlowerSim, secs: f32) {
    let n = (secs * 60.0) as i32;
    for _ in 0..n {
        s.step(1.0 / 60.0, -300.0, -150.0, -200.0, -1);
    }
}

#[test]
fn flower_runs_attacks_without_stalling() {
    for seed in 1..6u32 {
        let mut s = FlowerSim::new(seed * 7919);
        run(&mut s, 0.5);
        s.intro_event();
        run(&mut s, 3.0);
        s.start_fight();
        let mut states = std::collections::BTreeSet::new();
        for _ in 0..(120 * 60) {
            s.step(1.0 / 60.0, -300.0, -150.0, -200.0, -1);
            states.insert(s.man.state);
        }
        assert!(
            states.contains(&am::S_TOPLASERATTACK) || states.contains(&am::S_BOTTOMLASERATTACK),
            "seed {} sin laser: {:?}",
            seed,
            states
        );
        assert!(states.contains(&am::S_GATTLINGGUNLOOP), "seed {} sin ametralladora", seed);
    }
}

#[test]
fn phase_two_starts_vines_and_pollen() {
    let mut s = FlowerSim::new(99);
    s.intro_event();
    run(&mut s, 3.0);
    s.start_fight();
    s.hp = 0.40 * 1300.0;
    let mut seen = std::collections::BTreeSet::new();
    let mut hands = false;
    for _ in 0..(40 * 60) {
        s.step(1.0 / 60.0, -300.0, -150.0, -200.0, -1);
        seen.insert(s.man.state);
        hands |= s.hands.iter().any(|h| h.alive);
    }
    assert!(s.phase2);
    assert!(seen.contains(&am::S_TRANSITIONINTOPHASE2));
    assert!(seen.contains(&am::S_POLLENATTACKSTART), "{:?}", seen);
    assert!(hands, "sin manos de enredadera");
}

#[test]
fn acorn_bullets_spin_before_launch_and_pollen_parry_cadence_matches_unity() {
    let mut s = FlowerSim::new(42);
    s.intro_event();
    run(&mut s, 0.5);
    s.spawn_bullets();
    for _ in 0..10 {
        s.step(1.0 / 60.0, -300.0, -150.0, -200.0, -1);
    }
    let unlaunched: Vec<_> = s.buls.iter().filter(|b| b.alive && !b.launched).collect();
    assert!(!unlaunched.is_empty());
    for b in &unlaunched {
        assert!(b.spin_t > 0.1, "spin_t debe avanzar antes del lanzamiento");
        assert_eq!(b.t, 0.0, "b.t no debe avanzar hasta lanzar");
    }

    // Pollen parry cadence: Normal cycles "R,R,P,R,P" (2 pink out of 5)
    let mut normal = FlowerSim::new(7);
    normal.st = 3; // PhaseTwo
    normal.pol_type = 0;
    let mut pinks_normal = 0;
    for _ in 0..5 {
        for q in &mut normal.pollen {
            q.alive = false;
        }
        normal.launch_pollen();
        if normal.pollen[normal.last_pollen as usize].pink {
            pinks_normal += 1;
        }
    }
    assert_eq!(pinks_normal, 2);

    // Hard cycles "R,R,P,R,R,R,P" (2 pink out of 7)
    let mut hard = FlowerSim::new_mode(7, crate::types::DIFF_HARD);
    hard.st = 2; // PhaseTwo
    hard.pol_type = 0;
    let mut pinks_hard = 0;
    for _ in 0..7 {
        for q in &mut hard.pollen {
            q.alive = false;
        }
        hard.launch_pollen();
        if hard.pollen[hard.last_pollen as usize].pink {
            pinks_hard += 1;
        }
    }
    assert_eq!(pinks_hard, 2);
}

/// Steam (26 laseres): Laser_Attack_Pause dura 60 cuadros en 18 y 67 en 8.
#[test]
fn laser_pause_ends_with_the_loop_of_its_clip() {
    let mut sim = FlowerSim::new(5);
    let (mut frames, mut runs) = (0, 0);
    run(&mut sim, 0.5);
    sim.intro_event();
    run(&mut sim, 3.0);
    sim.start_fight();
    for _ in 0..12_000 {
        run(&mut sim, 0.017);
        if matches!(sim.man.state, am::S_TOPLASERATTACKPAUSE | am::S_BOTTOMLASERATTACKPAUSE) {
            frames += 1;
        } else if frames > 0 {
            assert!((59..=61).contains(&frames), "{frames}");
            (frames, runs) = (0, runs + 1);
        }
    }
    assert!(runs >= 3, "{runs}");
}
