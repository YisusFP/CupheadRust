//! Jugador: amuletos base, rayo del super y cambio a avion.
use super::*;

#[test]
pub(super) fn base_charms_and_super_beam_and_plane_switch() {
    let dt = 1.0 / 60.0;

    // Heart (4 HP, 0.95x dmg) & Twin Heart (5 HP, 0.90x dmg)
    let mut s1 = fresh_state(1);
    game_set_charm(&mut s1, CHARM_HEALTH_UP_1);
    assert_eq!(s1.hp, 4);
    let hp_before = s1.enemy.hp;
    s1.enemy.anim_id = 0;
    s1.bullets[0] = Bullet { active: true, x: s1.enemy.x, y: s1.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut s1, &empty_input(), dt);
    assert!(((hp_before - s1.enemy.hp) - BULLET_DAMAGE * 0.95).abs() < 1e-3);

    let mut s2 = fresh_state(1);
    game_set_charm(&mut s2, CHARM_HEALTH_UP_2);
    assert_eq!(s2.hp, 5);
    let hp_before2 = s2.enemy.hp;
    s2.enemy.anim_id = 0;
    s2.bullets[0] = Bullet { active: true, x: s2.enemy.x, y: s2.enemy.y, vx: 0.0, vy: 0.0 };
    game_update(&mut s2, &empty_input(), dt);
    assert!(((hp_before2 - s2.enemy.hp) - BULLET_DAMAGE * 0.90).abs() < 1e-3);

    // Coffee (+0.4 meter per 1.0 s)
    let mut sc = fresh_state(1);
    game_set_charm(&mut sc, CHARM_SUPER_BUILDER);
    for _ in 0..61 {
        game_update(&mut sc, &empty_input(), dt);
    }
    assert!((sc.super_meter - 0.4).abs() < 1e-3, "meter={}", sc.super_meter);

    // Smoke Bomb (no damage while dashing)
    let mut ss = fresh_state(1);
    game_set_charm(&mut ss, CHARM_SMOKE_DASH);
    let mut dash_in = empty_input();
    dash_in.dash_pressed = true;
    dash_in.dash_held = true;
    game_update(&mut ss, &dash_in, dt);
    assert!(ss.dash_timer > 0.0);
    assert!(!ss.vfx.iter().any(|v| v.active && v.kind == VFX_DASH_DUST));
    ss.enemy_bullets[0] = EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x: ss.x,
        y: ss.y + 40.0,
        vx: 0.0,
        vy: 0.0,
        kind: 0,
        hp: 0.0,
        anim_time: 0.0,
        death_delay: 0.0,
    };
    game_update(&mut ss, &empty_input(), dt);
    assert_eq!(ss.hp, 3);

    // Whetstone (16 dmg parry bounce, once per jump until landing)
    let mut sw = fresh_state(1);
    game_set_charm(&mut sw, CHARM_PARRY_ATTACK);
    sw.grounded = false;
    sw.y = sw.enemy.y - 40.0;
    sw.x = sw.enemy.x;
    sw.enemy.anim_id = 0;
    let ehp = sw.enemy.hp;
    let mut jp = empty_input();
    jp.jump_pressed = true;
    game_update(&mut sw, &jp, dt);
    assert!((ehp - sw.enemy.hp - 16.0).abs() < 1e-3, "whetstone hp delta={}", ehp - sw.enemy.hp);
    assert!(sw.hitstop_timer > 0.0);

    // Super Art I (Energy Beam): 1.5417s intro con pausa del mundo -> 1.25s rayo -> 0.2917s fin + knock_up
    let mut sb = fresh_state(1);
    game_set_super(&mut sb, SUPER_BEAM);
    sb.super_meter = SUPER_METER_MAX;
    sb.facing = 1;
    sb.x = -200.0;
    sb.y = GROUND_Y + 80.0;
    sb.grounded = false;
    sb.enemy.anim_id = 0;
    let bhp = sb.enemy.hp;
    let mut ex_in = empty_input();
    ex_in.ex_pressed = true;
    game_update(&mut sb, &ex_in, dt);
    assert_eq!(sb.super_meter, 0.0);
    let ft_paused = sb.fight_time;
    let mut bv = SuperBeamView { state: 0, facing: 0, _pad: [0; 2], t: 0.0, x: 0.0, y: 0.0 };
    assert_eq!(game_super_beam_view(&sb, &mut bv), 1);
    assert_eq!(bv.state, 1);
    // Durante el intro, el mundo queda pausado (fight_time congelado)
    for _ in 0..40 {
        game_update(&mut sb, &empty_input(), dt);
    }
    assert!((sb.fight_time - ft_paused).abs() < 1e-4, "intro must freeze world fight_time");
    let mut saw_knock_up = false;
    for _ in 0..170 {
        game_update(&mut sb, &empty_input(), dt);
        if game_super_beam_view(&sb, &mut bv) == 0 {
            break;
        }
        if bv.state == 3 && !saw_knock_up {
            saw_knock_up = (sb.y_norm - SUPER_KNOCK_UP).abs() < 0.05;
        }
    }
    assert_eq!(game_super_beam_view(&sb, &mut bv), 0);
    assert!((bhp - sb.enemy.hp) >= 70.0, "beam dmg={}", bhp - sb.enemy.hp);
    assert!(saw_knock_up, "airborne Super Art I transition to end (state 3) must apply superKnockUp");
    assert_eq!(sb.super_used, 5, "Super Art I must award +5 to super meter stat once on hit");

    // Plane weapon switch (Peashot <-> Bomb when unlocked)
    let mut sp = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    game_init_blimp(sp.as_mut_ptr(), 1);
    let sp = unsafe { sp.assume_init_mut() };
    sp.intro_state = INTRO_STATE_FIGHT;
    game_set_plane_bomb(sp, 1);
    assert_eq!(crate::levels::blimp::game_ref(sp).plane.weapons.current, 0);
    game_switch_weapon(sp);
    game_update(sp, &empty_input(), dt);
    assert_eq!(crate::levels::blimp::game_ref(sp).plane.weapons.current, 1);
}

/// Modo 1 HP: ningun amuleto da vida de mas, el primer golpe mata y despues de empezar ya no se puede cambiar.
#[test]
fn one_hp_mode_ignores_heart_charms_on_foot_and_on_the_plane() {
    let dt = 1.0 / 60.0;
    for charm in [CHARM_NONE, CHARM_HEALTH_UP_1, CHARM_HEALTH_UP_2] {
        let mut s = fresh_state(1);
        game_set_charm(&mut s, charm);
        game_set_one_hp(&mut s);
        assert_eq!(s.hp, 1, "amuleto {charm}");
        assert_eq!(crate::weapons::loadout::charm(&s), charm, "el amuleto sigue puesto");
        crate::combat::apply_player_hit(&mut s, 1);
        assert_eq!(s.hp, 0, "un golpe basta");
    }

    let planes: [(&str, fn(&mut GameState)); 5] = [
        ("Hilda", |s| game_init_blimp(s, 7)),
        ("Djimmi", |s| game_init_djimmi(s, 7)),
        ("Wally", |s| game_init_wally(s, 7)),
        ("Dr. Kahl", |s| game_init_robot(s, 7)),
        ("Cala Maria", |s| game_init_mermaid(s, 7)),
    ];
    for (name, init) in planes {
        let mut s = Box::new(fresh_state(1));
        init(&mut s);
        game_set_charm(&mut *s, CHARM_HEALTH_UP_2);
        assert_eq!(s.hp, 5, "{name}");
        game_set_one_hp(&mut *s);
        // El avion copia su cuenta a `hp` en cada paso: si solo se cambiara `hp`, aqui volveria a 5.
        for _ in 0..5 {
            game_update(&mut *s, &empty_input(), dt);
        }
        assert_eq!(s.hp, 1, "{name}");
    }

    let mut late = fresh_state(1);
    game_update(&mut late, &empty_input(), dt);
    game_set_one_hp(&mut late);
    assert_eq!(late.hp, 3, "con la pelea empezada no hace nada");
}
