// Isla 1 contra Steam: suelo, polvo y camara de Goopy, pausa de los Animator con las supers, destello de golpe, muerte
// de las plantas de Cagney y camara y restos de los aviones de Hilda.
use super::*;
use core::mem::MaybeUninit;

const DT: f32 = 1.0 / 60.0;

fn fight(init: extern "C" fn(*mut GameState, u32), seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    init(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn step(s: &mut GameState) {
    game_update(s, &empty_input(), DT);
}

/// Un golpe de super al jefe, como lo da el rayo.
fn super_hit(s: &mut GameState) {
    let w = crate::weapons::loadout::ws(s);
    w.arts.hitting = true;
    crate::levels::slime::apply_damage(s, 1.0);
    crate::weapons::loadout::ws(s).arts.hitting = false;
}

fn count(s: &GameState, kind: u8) -> usize {
    s.vfx.iter().filter(|v| v.active && v.kind == kind).count()
}

#[test]
fn goopy_lands_three_units_above_cuphead_ground_with_dust() {
    let mut s = fight(game_init_slime, 11);
    assert_eq!((s.ground_y, s.enemy.y), (SLIME_GROUND_Y, SLIME_BOSS_Y));
    let (mut air, mut dust) = (false, 0);
    for _ in 0..60 * 10 {
        let before = count(&s, VFX_SLIME_DUST);
        step(&mut s);
        if air && !s.slime.in_air {
            assert_eq!(s.enemy.y, SLIME_BOSS_Y);
            assert!(count(&s, VFX_SLIME_DUST) > before, "cada aterrizaje suelta polvo");
            dust += 1;
        }
        air = s.slime.in_air;
    }
    assert!(dust >= 3);
}

#[test]
fn goopy_and_ribby_cameras_follow_cuphead_forty_units() {
    for init in [game_init_slime as extern "C" fn(*mut GameState, u32), game_init_frogs] {
        let mut s = fight(init, 3);
        for (x, cam) in [(0.0, 0.0), (-600.0, -36.0), (600.0, 36.0)] {
            for _ in 0..240 {
                s.x = x;
                step(&mut s);
            }
            assert!((s.cam_x - cam).abs() < 2.0, "nivel {} x {x}: camara {}", s.level_id, s.cam_x);
        }
    }
}

#[test]
fn a_super_freezes_goopy_for_nine_frames() {
    let mut s = fight(game_init_slime, 11);
    while !s.slime.in_air {
        step(&mut s);
    }
    step(&mut s);
    super_hit(&mut s);
    let held = (s.enemy.x, s.enemy.y, s.slime.anim_time);
    let mut frames = 0;
    while (s.enemy.x, s.enemy.y, s.slime.anim_time) == held {
        frames += 1;
        step(&mut s);
    }
    assert_eq!(frames, 10, "nueve cuadros quietos y el siguiente ya se mueve");
}

#[test]
fn boss_flash_is_three_frames_on_and_five_off() {
    // La misma bala cada 5 cuadros: en Steam el parpadeo no se reinicia con cada golpe.
    for init in [game_init as extern "C" fn(*mut GameState, u32), game_init_slime, game_init_flower] {
        let mut s = fight(init, 5);
        for _ in 0..60 * 4 {
            step(&mut s);
        }
        while s.enemy.hit_flash > 0.0 {
            step(&mut s);
        }
        let mut seen = Vec::new();
        for f in 0..24 {
            if f % 5 == 0 {
                // la cabeza de Cagney no esta en `enemy.x/y`
                let (x, y) = if s.level_id == LEVEL_FLOWER { (330.0, 130.0) } else { (s.enemy.x, s.enemy.y) };
                s.bullets[0] = Bullet { active: true, x, y, vx: 0.0, vy: 0.0 };
            }
            step(&mut s);
            seen.push((s.enemy.hit_flash > 0.083) as u8);
        }
        let want: Vec<u8> = (0..24).map(|f| (f % 8 < 3) as u8).collect();
        assert_eq!(seen, want, "nivel {}", s.level_id);
    }
}

#[test]
fn hilda_camera_follows_the_plane_and_planes_break_into_pieces() {
    use crate::levels::blimp::game;
    let mut s = fight(game_init_blimp, 9);
    let mut up = empty_input();
    up.move_y = 1;
    for _ in 0..240 {
        game_update(&mut s, &up, DT);
    }
    let high = game(&mut s).cam_y;
    up.move_y = -1;
    for _ in 0..240 {
        game_update(&mut s, &up, DT);
    }
    let low = game(&mut s).cam_y;
    assert!(high > 25.0 && low < -8.0, "camara entre {low} y {high}");
    let mut seen = 0;
    for _ in 0..60 * 40 {
        for e in game(&mut s).enemies.iter_mut().filter(|e| e.active && e.state != 4) {
            e.hp = -1.0;
        }
        s.hp = 3;
        step(&mut s);
        seen = seen.max(count(&s, VFX_BLIMP_PIECE));
    }
    assert!(seen >= 5, "el avion suelta sus pedazos: {seen}");
}
