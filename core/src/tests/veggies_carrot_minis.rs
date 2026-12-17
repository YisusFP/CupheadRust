// The Root Pack: mini-zanahorias (VeggiesLevelCarrotHomingProjectile.cs, LevelEnd.win_cr)
use super::*;

const DT: f32 = 1.0 / 60.0;

fn tick(s: &mut GameState) {
    s.invuln_timer = 10.0;
    game_update(s, &empty_input(), DT);
}

fn mini(x: f32, y: f32, hp: f32) -> EnemyBullet {
    EnemyBullet {
        scale_pct: 0,
        active: true,
        parryable: false,
        x,
        y,
        vx: 0.0,
        vy: -250.0,
        kind: 2,
        hp,
        anim_time: 0.3,
        death_delay: 0.0,
    }
}

#[test]
fn mini_carrot_dying_window_player_contact_and_level_end() {
    use crate::levels::veggies::carrot_minis::{LEVEL_END_PROJECTILES, collider_on};
    // dying_cr: 0.1s con homing y collider tras el tiro letal, luego Die() -> OnDeath
    let mut s = fresh_state(5);
    s.enemy.phase = 2;
    s.enemy.anim_id = 0;
    s.veggies.carrot_beam_timer = 100.0;
    s.enemy_bullets[0] = mini(-200.0, 300.0, 4.0);
    s.bullets[0] = Bullet { active: true, x: -200.0, y: 300.0, vx: 0.0, vy: 0.0 };
    tick(&mut s);
    let e = s.enemy_bullets[0];
    assert!(e.kind == 2 && e.hp <= 0.0 && e.death_delay > 0.0 && collider_on(&e));
    tick(&mut s);
    assert!(s.enemy_bullets[0].vx != e.vx, "sigue el homing durante dying_cr");
    for _ in 0..5 {
        tick(&mut s);
    }
    assert_eq!(s.enemy_bullets[0].kind, 4);
    // Dead_A (0.5417s) o Dead_B (0.375s) al azar (Steam muestra bomb_death_a y bomb_death_b)
    let b = s.enemy_bullets[0].hp >= 0.5;
    let mut n = 0;
    while s.enemy_bullets[0].active && n < 60 {
        tick(&mut s);
        n += 1;
    }
    assert!(if b { (22..=24).contains(&n) } else { (32..=34).contains(&n) }, "{b} {n}");

    // Contacto con el jugador: dano + explosion en el sitio (no desaparece)
    let mut p = fresh_state(5);
    p.enemy.phase = 2;
    p.veggies.carrot_beam_timer = 100.0;
    p.enemy_bullets[0] = mini(p.x, p.y + 40.0, 4.0);
    game_update(&mut p, &empty_input(), DT);
    assert_eq!(p.hp, 2);
    assert!(p.enemy_bullets[0].active && p.enemy_bullets[0].kind == 4);

    // KO: una mini-zanahoria lanzada despues (collider activo) y un anillo en vuelo mueren en
    // OnLevelEnd (Steam: +140-142 frames desde carrot_die); la congelada por el KO no cambia
    let mut k = fresh_state(5);
    k.enemy.phase = 2;
    k.enemy.anim_id = 0;
    k.enemy.hp = 4.0;
    k.enemy_bullets[0] = mini(500.0, 400.0, 4.0);
    k.bullets[0] = Bullet { active: true, x: k.enemy.x, y: k.enemy.y, vx: 0.0, vy: 0.0 };
    tick(&mut k);
    assert!(k.level_won && !collider_on(&k.enemy_bullets[0]));
    k.enemy_bullets[1] = mini(-500.0, 600.0, 4.0);
    k.enemy_bullets[2] = EnemyBullet { kind: 3, x: 0.0, y: 600.0, vx: 0.0, vy: 0.0, hp: 0.0, ..k.enemy_bullets[1] };
    while k.win_timer < LEVEL_END_PROJECTILES - DT {
        tick(&mut k);
    }
    assert!(k.enemy_bullets[1].kind == 2 && k.enemy_bullets[2].active);
    tick(&mut k);
    assert_eq!(k.enemy_bullets[1].kind, 4);
    assert!(!k.enemy_bullets[2].active && k.vfx.iter().any(|v| v.active && v.kind == VFX_CARROT_RING_DIE));
    assert!(k.enemy_bullets[0].active && k.enemy_bullets[0].kind == 2);
}
