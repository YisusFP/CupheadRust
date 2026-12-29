//! Peleas completas en las 3 dificultades: un piloto que apunta a la jefa, dispara y se sacude la piedra.
use super::*;

/// Vuela a la altura del blanco, sin dejar de disparar.
fn pilot(s: &GameState, n: usize) -> InputState {
    let g = game_ref(s);
    let mut i = idle_input();
    i.shoot_held = true;
    let p = g.rig.plane.motor;
    if let Some((_, y, _)) = g.boss_ball() {
        i.move_y = if y > p.y + 15.0 {
            1
        } else if y < p.y - 15.0 {
            -1
        } else {
            0
        };
    }
    i.move_x = if p.x < -400.0 {
        1
    } else if p.x > -360.0 {
        -1
    } else {
        0
    };
    i.jump_pressed = g.stone.left > 0.0 && n.is_multiple_of(2);
    i
}

struct Run {
    /// Bits: 1 grito, 2 invocacion, 4 peces, 8 Medusacabeza, 16 rayo, 32 anguila, 64 cabeza, 128 craneo,
    /// 256 rayo del ojo, 512 piedra.
    seen: u32,
    seconds: f32,
    won: bool,
}

fn fight(difficulty: u8, seed: u32) -> Run {
    let mut s = new_fight(difficulty, seed);
    let mut seen = 0;
    let mut n = 0;
    while !s.level_won && n < 60 * 600 {
        heal(&mut s);
        let input = pilot(&s, n);
        frame(&mut s, &input);
        let g = game_ref(&s);
        let flags = [
            g.queen.act == queen::YELL,
            g.queen.act == queen::SUMMON,
            g.queen.act == queen::FISH,
            g.med.act != merdusa::OFF,
            g.zapping(),
            g.eels.iter().any(|e| e.up()),
            g.head.act != head::OFF,
            shots(&s, Kind::Skull) > 0,
            shots(&s, Kind::Blast) > 0,
            g.stone.left > 0.0,
        ];
        for (b, on) in flags.iter().enumerate() {
            seen |= (*on as u32) << b;
        }
        n += 1;
    }
    Run { seen, seconds: n as f32 * DT, won: s.level_won }
}

fn check(difficulty: u8, need: u32) {
    for seed in [11, 12, 13] {
        let r = fight(difficulty, seed);
        assert!(r.won, "sin K.O. en {} s (visto {:#x})", r.seconds, r.seen);
        assert_eq!(r.seen & need, need, "semilla {seed}: faltan partes (visto {:#x})", r.seen);
        std::println!("dificultad {difficulty} semilla {seed}: {:.1} s, {:#x}", r.seconds, r.seen);
    }
}

/// Simple: sirena y Medusacabeza (`DieEasyMode`), sin cueva.
#[test]
fn simple_full_fight() {
    check(DIFF_EASY, 1 | 8 | 32);
    assert_eq!(fight(DIFF_EASY, 11).seen & 64, 0);
}

#[test]
fn regular_full_fight() {
    check(DIFF_NORMAL, 1 | 8 | 32 | 64);
}

#[test]
fn expert_full_fight() {
    check(DIFF_HARD, 1 | 8 | 32 | 64);
}

#[test]
fn view_reports_the_fight() {
    let mut s = new_fight(DIFF_NORMAL, 14);
    run_until(&mut s, 30.0, "piezas", |s| MermaidView::of(s).n_pieces > 0);
    let v = MermaidView::of(&s);
    assert!(v.hp > 0.0 && v.hp <= v.max_hp);
    assert_eq!(v.difficulty, DIFF_NORMAL);
}

#[test]
fn set_difficulty_restarts() {
    let mut s = new_fight(DIFF_NORMAL, 15);
    s.difficulty = DIFF_HARD;
    apply_difficulty(&mut s);
    assert_eq!(game_ref(&s).life.max_hp, super::super::props::PROPS[DIFF_HARD as usize].hp);
}

/// Cada umbral de vida de `LevelProperties` cambia de forma (Regular: .55 Medusacabeza, .3 cabeza).
#[test]
fn life_thresholds_change_form() {
    let mut s = new_fight(DIFF_NORMAL, 16);
    set_life(&mut s, 0.54);
    run_until(&mut s, 40.0, "Medusacabeza", |s| game_ref(s).med.act == merdusa::IDLE);
    assert_eq!(game_ref(&s).queen.act, queen::GONE);
    set_life(&mut s, 0.29);
    run_until(&mut s, 10.0, "cabeza", |s| game_ref(s).head.act == head::IDLE);
    assert_eq!(game_ref(&s).med.act, merdusa::OFF);
}

/// El K.O. estalla abajo y a la izquierda del ancla de su forma, y no en el centro de su caja.
#[test]
fn the_knockout_bursts_below_and_left_of_each_form() {
    for difficulty in [0, 1] {
        let mut s = new_fight(difficulty, 5);
        for n in 0..60 * 600 {
            if s.level_won {
                break;
            }
            heal(&mut s);
            let input = pilot(&s, n);
            frame(&mut s, &input);
        }
        let g = *game_ref(&s);
        let (x, y) = if difficulty == 0 { (g.med.x, g.med.y) } else { (g.head.x - 30.0, g.head.y - 80.0) };
        // aqui nadie envejece los efectos: se vacia la lista y al final quedan todas las explosiones
        s.vfx.iter_mut().for_each(|f| f.active = false);
        for _ in 0..60 * 3 {
            frame(&mut s, &idle_input());
        }
        let bursts: std::vec::Vec<_> = s.vfx.iter().filter(|f| f.active && f.kind == VFX_BOSS_EXPLO).collect();
        assert!(bursts.len() >= 5, "{}", bursts.len());
        for fx in bursts {
            assert!(fx.x < x + 60.0 && fx.x > x - 330.0, "x {} de {x}", fx.x);
            assert!(fx.y < y + 60.0 && fx.y > y - 330.0, "y {} de {y}", fx.y);
        }
    }
}

/// La vista avisa del rayo antes de que empiece su animacion: ahi suena `zap_loop_start` (`StartZap`).
#[test]
fn the_view_announces_the_ray_before_its_animation() {
    let mut s = new_fight(1, 5);
    let (mut asked, mut started) = (0, 0);
    for n in 0..60 * 200 {
        heal(&mut s);
        let input = pilot(&s, n);
        frame(&mut s, &input);
        let v = MermaidView::of(&s);
        if v.zapping & 2 != 0 {
            asked = n;
        }
        if v.zapping & 1 != 0 {
            started = n;
            break;
        }
    }
    // `Zap_Start` dura .625 s
    assert!(asked > 0 && started >= asked + 37, "{asked} {started}");
}

/// Simple: si el K.O. llega a mitad del rayo, se apaga y ya no convierte al avion en piedra.
#[test]
fn a_knockout_during_the_ray_turns_it_off() {
    let mut s = new_fight(DIFF_EASY, 5);
    set_life(&mut s, 0.3);
    run_until(&mut s, 60.0, "Medusacabeza", |s| game_ref(s).med.act == merdusa::IDLE);
    game(&mut s).med.want = true;
    run_until(&mut s, 5.0, "rayo", |s| game_ref(s).zapping());
    let mut g = *game(&mut s);
    g.stone = plane::Stone::NONE;
    g.damage_target(&mut s, 0, 1e6);
    *game(&mut s) = g;
    for _ in 0..120 {
        frame(&mut s, &idle_input());
        let g = game_ref(&s);
        assert!(s.level_won && !g.zapping() && g.stone.left <= 0.0);
    }
}
