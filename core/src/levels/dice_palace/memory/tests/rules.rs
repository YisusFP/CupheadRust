//! Reglas sueltas y peleas enteras en las tres dificultades.
use super::*;
use crate::plane::fight::Probe;
use board::{N_CARDS, Step};

/// Deja al avion sobre la carta `i` y le hace un parry.
fn flip(s: &mut GameState, i: usize) {
    while s.hitstop_timer > 0.0 {
        crate::game_update(s, &IDLE_INPUT, DT);
    }
    let (x, y) = game_ref(s).board.at(i);
    let press = InputState { jump_pressed: true, jump_held: true, ..IDLE_INPUT };
    for n in 0..200 {
        let g = game(s);
        crate::plane::spawn(&mut g.rig.plane.motor, x + 10.0, y);
        g.rig.plane.status.health = 3;
        crate::game_update(s, if n % 2 == 0 { &press } else { &IDLE_INPUT }, DT);
        if s.hitstop_timer > 0.0 {
            return;
        }
    }
    panic!("carta {i}: sin parry");
}

/// Cuadros hasta que `done`, con el avion a salvo.
fn run_until(s: &mut GameState, what: &str, done: impl Fn(&MemoryState) -> bool) -> usize {
    for n in 0..60 * 20 {
        if done(game_ref(s)) {
            return n;
        }
        game(s).rig.set_health(3);
        crate::game_update(s, &IDLE_INPUT, DT);
    }
    panic!("no ocurrio: {what}");
}

/// Una pareja (o dos cartas distintas) de las que quedan.
fn pick(g: &MemoryState, pair: bool) -> (usize, usize) {
    let left = |i: &usize| g.board.kept & (1 << i) == 0;
    let a = (0..N_CARDS).find(left).unwrap();
    let b = (a + 1..N_CARDS).filter(left).find(|&b| (g.board.deck[a] == g.board.deck[b]) == pair).unwrap();
    (a, b)
}

fn play(s: &mut GameState, pair: bool) {
    run_until(s, "cartas", |g| g.board.step == Step::Play && g.board.y < 214.0);
    let (a, b) = pick(game_ref(s), pair);
    flip(s, a);
    flip(s, b);
}

/// Cerrado frena las balas sin recibir dano ni llenar la barra; abierto, si.
#[test]
fn bullets_only_hurt_it_open() {
    let mut s = start(DIFF_NORMAL, 3);
    let hit = |s: &mut GameState| {
        s.super_meter = 0.0;
        let (x, y) = game_ref(s).toy.body;
        s.bullets[0] = Bullet { active: true, x: x - 40.0, y, vx: 1800.0, vy: 0.0 };
        game(s).rig.arsenal.pea[0] =
            crate::plane::projectiles::PeaMeta { start_x: x - 40.0, destroy_distance: 2000, shrunk: false, variant: 0 };
        let hp = game_ref(s).life.hp;
        update_bullets(s, DT);
        assert!(!s.bullets[0].active, "la frena siempre");
        (hp - game_ref(s).life.hp, s.super_meter)
    };
    assert_eq!(hit(&mut s), (0.0, 0.0));
    play(&mut s, true);
    run_until(&mut s, "abierto", |g| g.toy.hurts);
    assert_eq!(hit(&mut s), (4.0, 0.25), "A f7447: 40 -> 36 y un cuarto de carta");
    assert!(game_ref(&s).touches(Probe::Circle(game_ref(&s).toy.body.0 + 79.0, game_ref(&s).toy.body.1, 0.5)));
}

/// Voltear cartas no mueve la barra (B f99 a f170: 3,5 todo el rato) y las dos distintas vuelven boca abajo.
#[test]
fn a_miss_speeds_it_up_for_six_seconds() {
    let mut s = start(DIFF_NORMAL, 8);
    s.super_meter = 3.5;
    play(&mut s, false);
    assert_eq!(s.super_meter, 3.5);
    let angle = game_ref(&s).toy.angle_i;
    run_until(&mut s, "tiembla", |g| g.toy.clip == anim::SHAKE);
    assert_eq!(run_until(&mut s, "vuelve", |g| g.toy.moving && g.toy.speed == 730.0), 79, "A f2692 a f2771");
    let g = game_ref(&s);
    assert_eq!((g.toy.angle_i, g.board.up, g.board.matches), ((angle + 1) % 12, 0, 0));
    let calm = run_until(&mut s, "se calma", |g| g.toy.clip == anim::CLOSED);
    near(calm as f32, 40.0 + 360.0 - 79.0, 2.0, "castigo");
    assert_eq!(run_until(&mut s, "frena", |g| g.toy.speed == 530.0), 39);
    // otro fallo durante el castigo solo reinicia el reloj
    play(&mut s, false);
    run_until(&mut s, "tiembla", |g| g.toy.clip == anim::SHAKE);
    play(&mut s, false);
    run_until(&mut s, "otro fallo", |g| g.board.step == Step::Wrong);
    assert_eq!(game_ref(&s).toy.speed, 730.0);
    let more = run_until(&mut s, "se calma", |g| g.toy.clip == anim::CLOSED);
    near(more as f32, 361.0, 2.0, "seis segundos desde el segundo fallo");
}

/// Con 800 de vida la tercera pareja cierra en 400 justos (A f4469); con 1000, un punto por debajo de 500.
#[test]
fn a_sixth_of_its_life_per_pair() {
    for (max, matches, hp, closes) in [
        (800.0, 1, 668.0, false),
        (800.0, 1, 664.0, true),
        (800.0, 3, 404.0, false),
        (800.0, 3, 400.0, true),
        (1000.0, 3, 500.0, false),
        (1000.0, 3, 499.0, true),
        (800.0, 5, 136.0, false),
        (800.0, 5, 132.0, true),
    ] {
        let mut life = BossLife::new(max, 1);
        life.hp = hp;
        let mut b = Board::new(props::PROPS[1].decks[0]);
        b.pair_up();
        b.matches = matches - 1;
        assert_eq!(b.update(&life, true), Order::None, "espera a que se despegue del borde");
        assert_eq!(b.update(&life, false), Order::Open);
        assert_eq!(b.update(&life, false) == Order::Close, closes, "{hp} de {max} con {matches} parejas");
    }
}

/// `angleAdditionString`: en Experto se tuerce cada 2 o 4 rebotes; en Simple y Normal, nunca.
#[test]
fn only_expert_bends_its_path() {
    for (difficulty, bends) in [(DIFF_EASY, false), (DIFF_NORMAL, false), (DIFF_HARD, true)] {
        let mut s = start(difficulty, 5);
        let (mut turns, mut last) = (0, game_ref(&s).toy.dir);
        for _ in 0..60 * 10 {
            game(&mut s).rig.set_health(3);
            crate::game_update(&mut *s, &IDLE_INPUT, DT);
            let dir = game_ref(&s).toy.dir;
            turns += ((dir.0.abs() - last.0.abs()).abs() > 0.01) as u32;
            last = dir;
        }
        assert_eq!(turns > 2, bends, "dificultad {difficulty}: {turns}");
    }
}

/// El avion llega con la vida y la barra del palacio, y las devuelve.
#[test]
fn the_plane_carries_the_palace_health() {
    let mut hub = Hub::new(&mut 7);
    (hub.hp, hub.super_meter) = (5, 45.0);
    let mut s = test_state(1);
    crate::game_init_dice(&mut *s, LEVEL_DICE_MEMORY, 1);
    crate::game_set_charm(&mut *s, CHARM_HEALTH_UP_1);
    assert_eq!((s.hp, game_ref(&s).rig.plane.status.health), (4, 4));
    crate::dice_hub_enter(&mut *s, &hub);
    assert_eq!((s.hp, game_ref(&s).rig.plane.status.health, s.super_meter), (5, 5, 45.0));
    while s.intro_state != INTRO_STATE_FIGHT {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    assert_eq!(s.hp, 5);
    // un golpe del mono
    let (x, y) = game_ref(&s).toy.body;
    crate::plane::spawn(&mut game(&mut s).rig.plane.motor, x, y);
    crate::game_update(&mut *s, &IDLE_INPUT, DT);
    crate::dice_hub_leave(&*s, &mut hub);
    assert_eq!((s.hp, hub.hp, hub.super_meter), (4, 4, 45.0));
}

/// Peleas enteras, con algun fallo: todo se queda en pantalla y el K.O. llega en la sexta pareja.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 800.0), (DIFF_NORMAL, 800.0), (DIFF_HARD, 1000.0)] {
        for seed in [1, 5, 99] {
            let mut s = start(difficulty, seed);
            assert_eq!(game_ref(&s).life.max_hp, hp);
            let (mut most, mut frames) = (0, 0);
            for pair in 1..=6 {
                if pair % 2 == 0 && pair < 6 {
                    play(&mut s, false);
                }
                play(&mut s, true);
                run_until(&mut s, "abierto", |g| g.toy.hurts);
                while game_ref(&s).toy.open && !s.level_won {
                    frames += 1;
                    assert!(frames < 60 * 240, "dificultad {difficulty}, semilla {seed}");
                    if frames % 8 == 0 {
                        apply_damage(&mut s, 4.0);
                    }
                    game(&mut s).rig.set_health(3);
                    crate::game_update(&mut *s, &IDLE_INPUT, DT);
                    let v = MemoryView::of(&s);
                    most = most.max(v.notes.iter().filter(|n| n.on).count());
                    assert!(v.x.abs() < 640.0 && v.y.abs() < 330.0 && v.t.is_finite() && v.cam_x.abs() <= 35.0);
                }
                assert_eq!(game_ref(&s).board.matches, pair);
                assert_eq!(s.level_won, pair == 6);
            }
            assert_eq!(game_ref(&s).toy.clip, anim::DEATH);
            assert!((6..=N_NOTES).contains(&most), "{most} notas a la vez");
            (0..60 * 4).for_each(|_| crate::game_update(&mut *s, &IDLE_INPUT, DT));
            assert_eq!(game_ref(&s).notes.used(), 0);
        }
    }
}
