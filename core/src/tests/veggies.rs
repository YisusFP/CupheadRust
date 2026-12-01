// The Root Pack: Papa, Cebolla, Rabano, Zanahoria, intro y puntuacion.
use super::*;

#[test]
fn dead_player_halts_boss_transition_and_bashful_radish() {
    let mut s = fresh_state(42);
    s.hp = 0;
    s.enemy.phase = 1;
    s.enemy.anim_id = 7;
    s.enemy.anim_time = 3.70;
    game_update(&mut s, &empty_input(), 1.0 / 60.0);
    assert_eq!(s.enemy.phase, 1);
    assert!(!s.veggies.radish.active);
}

#[test]
fn potato_third_burst_interrupts_shoot_at_575ms() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    s.enemy.anim_id = 1;
    s.enemy.anim_time = 0.0;
    s.enemy.burst_index = 2; // Ronda rápida: delay = 0.20s -> interrumpe a 0.575s
    s.enemy_shot_count = 0;
    let mut ticks = 0;
    while s.enemy_shot_count < 2 && ticks < 100 {
        game_update(&mut s, &empty_input(), dt);
        ticks += 1;
    }
    // 1.º disparo @ 0.375s (~23 ticks), re-disparo 2.º @ 0.575+0.375 = 0.95s (~58 ticks < 65)
    assert_eq!(s.enemy_shot_count, 2);
    assert!(ticks < 65);
}

#[test]
fn radish_death_emits_end_voice_and_pop_sfx_and_carrot_ko_delays_explosion() {
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(11);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.enemy.hp = 100.0;
    s.veggies.radish = Radish {
        active: true,
        dead: false,
        anim_id: 1,
        facing: 1,
        x: 100.0,
        y: -186.0,
        vx: 0.0,
        hp: 2.0,
        max_hp: 230.0,
        timer: 0.0,
        anim_time: 0.0,
        hit_flash: 0.0,
        rot: 0.0,
    };
    let (rx, ry, _, _) = radish_hurtbox(&s.veggies.radish);
    s.bullets[0] = Bullet { active: true, x: rx, y: ry, vx: 0.0, vy: 0.0 };

    let mut saw_end = false;
    let mut saw_voice = false;
    let mut saw_die = false;
    for _ in 0..170 {
        game_update(&mut s, &empty_input(), dt);
        if (s.sfx_flags & SFX_RADISH_END) != 0 {
            saw_end = true;
        }
        if (s.sfx_flags & SFX_RADISH_VOICE_DIE) != 0 {
            saw_voice = true;
        }
        if (s.sfx_flags & SFX_RADISH_DIE) != 0 {
            saw_die = true;
        }
    }
    assert!(saw_end && saw_voice && saw_die);

    // En Knockout de la Zanahoria, la explosion espera koAnim (1.125s) y suena 1 sola vez
    let mut c = fresh_state(11);
    c.enemy.phase = 2;
    c.enemy.anim_id = 0;
    c.enemy.hp = 2.0;
    c.bullets[0] = Bullet { active: true, x: c.enemy.x, y: c.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut c, &empty_input(), dt);
    assert!(c.level_won);
    assert_eq!(c.sfx_flags & SFX_BOSS_EXPLO, 0);

    let mut early_explo = false;
    let mut late_explo_count = 0;
    for tick in 1..200 {
        game_update(&mut c, &empty_input(), dt);
        if (c.sfx_flags & SFX_BOSS_EXPLO) != 0 {
            if (tick as f32) * dt < 1.0 {
                early_explo = true;
            }
            late_explo_count += 1;
        }
    }
    assert!(!early_explo);
    assert_eq!(late_explo_count, 1);
}

pub(super) fn kill_potato_and_wait_next_phase(s: &mut GameState) {
    let dt = 1.0 / 60.0;
    game_update(s, &empty_input(), dt);
    s.enemy.anim_id = 0;
    s.enemy.anim_time = 0.0;
    s.enemy.hp = 1.0;
    s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 };
    for _ in 0..400 {
        game_update(s, &empty_input(), dt);
        if s.enemy.phase != 0 {
            break;
        }
    }
}

#[test]
fn difficulty_defaults_to_regular_and_is_clamped() {
    let mut s = fresh_state(5);
    assert_eq!(s.difficulty, DIFF_NORMAL);
    game_set_difficulty(&mut s, 7);
    assert_eq!(s.difficulty, DIFF_HARD);
    game_set_difficulty(&mut s, DIFF_EASY);
    assert_eq!(s.difficulty, DIFF_EASY);
}

#[test]
fn simple_skips_onion_and_goes_from_potato_to_carrot() {
    let mut s = fresh_state(21);
    game_set_difficulty(&mut s, DIFF_EASY);
    kill_potato_and_wait_next_phase(&mut s);
    assert_eq!(s.enemy.phase, 2);
    assert_eq!(s.enemy.anim_id, 4);
    assert!(!s.veggies.radish.active);
}

#[test]
fn regular_still_goes_from_potato_to_onion() {
    let mut s = fresh_state(21);
    kill_potato_and_wait_next_phase(&mut s);
    assert_eq!(s.enemy.phase, 1);
}
