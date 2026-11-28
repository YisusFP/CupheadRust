// Pruebas del director de las ranas.
use super::sim::*;
use super::consts::*;
mod a {
    use super::super::sim::*;
    use super::super::consts::*;
    use super::super::morph::*;

    fn run(sim: &mut FrogsSim, secs: f32) {
        let mut t = 0.0;
        while t < secs {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            t += 1.0 / 60.0;
        }
    }

    #[test]
    fn main_phase_alternates_rage_and_fireflies() {
        let mut sim = FrogsSim::new(42);
        let mut saw_fireball = false;
        let mut saw_firefly = false;
        for _ in 0..(60 * 60) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            saw_fireball |= sim.fireballs.iter().any(|f| f.alive);
            saw_firefly |= sim.fireflies.iter().any(|f| f.alive);
        }
        assert!(saw_fireball && saw_firefly);
    }

    #[test]
    fn only_short_takes_damage_in_main() {
        let mut sim = FrogsSim::new(1);
        sim.damage_tall(10.0);
        assert_eq!(sim.hp, FROGS_HP);
        sim.damage_short(10.0);
        assert_eq!(sim.hp, FROGS_HP - 10.0);
    }

    #[test]
    fn roll_phase_starts_at_76_percent_and_short_rolls_across_screen() {
        let mut sim = FrogsSim::new(9);
        sim.damage_short(FROGS_HP * 0.25);
        sim.step(1.0 / 60.0, 0.0, 0.0);
        assert_eq!(sim.state, State::Roll);
        let mut min_x = sim.short.x;
        let mut flipped = false;
        for _ in 0..(60 * 40) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            min_x = min_x.min(sim.short.x);
            flipped |= sim.short.facing_right;
        }
        assert!(min_x < -700.0, "rodo hasta -783: {}", min_x);
        assert!(flipped);
        sim.damage_tall(1.0); // en Roll el alto tambien recibe dano
        assert!(sim.hp < FROGS_HP * 0.76);
    }

    #[test]
    fn fan_pushes_player_left_during_roll_phase() {
        let mut sim = FrogsSim::new(5);
        sim.damage_short(FROGS_HP * 0.25);
        let mut min_force: f32 = 0.0;
        for _ in 0..(60 * 60) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            min_force = min_force.min(sim.fan_force);
        }
        assert!((min_force - TALL_FAN.power).abs() < 1.0);
    }

    #[test]
    fn clap_bullets_bounce_off_ground_and_ceiling() {
        let mut sim = FrogsSim::new(3);
        sim.damage_short(FROGS_HP * 0.25);
        let mut bounces = 0;
        for _ in 0..(60 * 60) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            bounces = bounces.max(sim.claps.iter().map(|c| c.bounced).max().unwrap_or(0));
            assert!(sim.claps.iter().filter(|c| c.alive).all(|c| c.y >= GROUND_Y - 80.0 && c.y <= CEILING_Y + 80.0));
        }
        assert!(bounces >= 1);
    }

    #[test]
    fn sim_runs_long_without_panicking() {
        let mut sim = FrogsSim::new(77);
        run(&mut sim, 120.0);
    }
}

mod b {
    use super::super::sim::*;
    use super::super::consts::*;
    use super::super::morph::*;

    fn to_morph(seed: u32) -> FrogsSim {
        let mut sim = FrogsSim::new(seed);
        sim.damage_short(FROGS_HP * 0.25);
        sim.step(1.0 / 60.0, 0.0, 0.0);
        sim.hp = FROGS_HP * 0.33;
        sim
    }

    #[test]
    fn frogs_morph_into_machine_after_hp_drops_below_34_percent() {
        let mut sim = to_morph(4);
        let mut machine_at = -1.0;
        for i in 0..(60 * 40) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            if machine_at < 0.0 && sim.morphed.active {
                machine_at = i as f32 / 60.0;
            }
        }
        assert_eq!(sim.state, State::Morph);
        assert!(machine_at > 4.7 && sim.short.hidden && sim.tall_hidden);
        assert!(!sim.morphed.demon);
        assert!(sim.final_form);
        // la rana ya no recibe dano
        sim.hp = 100.0;
        sim.damage_short(10.0);
        assert_eq!(sim.hp, 100.0);
    }

    #[test]
    fn demon_trigger_switches_machine_to_demon_pattern() {
        let mut sim = to_morph(6);
        sim.hit_demon_trigger();
        for _ in 0..(60 * 40) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
        }
        assert!(sim.morphed.active && sim.morphed.demon);
    }

    #[test]
    fn machine_takes_damage_only_while_attacking() {
        let mut sim = to_morph(7);
        for _ in 0..(60 * 90) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
            if sim.morphed.handle_enabled {
                break;
            }
        }
        assert!(sim.morphed.handle_enabled);
        let before = sim.hp;
        sim.damage_morphed(10.0);
        assert_eq!(sim.hp, before);
        sim.morphed.parry_switch();
        for _ in 0..(60 * 6) {
            sim.step(1.0 / 60.0, -300.0, -200.0);
        }
        assert!(sim.morphed.damageable);
        sim.damage_morphed(10.0);
        assert_eq!(sim.hp, before - 10.0);
    }
}
