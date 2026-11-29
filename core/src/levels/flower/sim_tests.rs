use super::anim_man_gen as am;
use super::sim::*;

fn run(s: &mut FlowerSim, secs: f32) {
    let n = (secs * 60.0) as i32;
    for _ in 0..n {
        s.step(1.0 / 60.0, -300.0, -150.0, -1);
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
            s.step(1.0 / 60.0, -300.0, -150.0, -1);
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
        s.step(1.0 / 60.0, -300.0, -150.0, -1);
        seen.insert(s.man.state);
        hands |= s.hands.iter().any(|h| h.alive);
    }
    assert!(s.phase2);
    assert!(seen.contains(&am::S_TRANSITIONINTOPHASE2));
    assert!(seen.contains(&am::S_POLLENATTACKSTART), "{:?}", seen);
    assert!(hands, "sin manos de enredadera");
}
