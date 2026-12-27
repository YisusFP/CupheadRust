//! Nivel de avion de punta a punta con `game_update`, rutas, oleadas, armas y recorridos del jefe.
use super::super::super::minion::{MinionMove, MinionSpec};
use super::super::super::path::PathMode;
use super::codec::FLIGHT_FILE;
use super::*;

const IDLE: InputState = InputState {
    move_x: 0,
    jump_pressed: false,
    jump_held: false,
    dash_pressed: false,
    move_y: 0,
    lock_held: false,
    shoot_held: false,
    ex_pressed: false,
    dash_held: false,
};

fn template() -> LevelSpec {
    decode_level(FLIGHT_FILE).unwrap()
}

/// Como lo empieza el juego (`game_init_custom_bytes`), pero ya sin tarjetas.
fn play(spec: LevelSpec) -> std::boxed::Box<GameState> {
    let mut s = test_state(3);
    s.level_id = LEVEL_CUSTOM;
    init(&mut s, leak(spec.sanitized()));
    s
}

fn tick(s: &mut GameState, input: &InputState) {
    crate::game_update(s, input, DT);
}

/// Un nivel de avion vacio, con un jefe que no estorba.
fn empty() -> LevelSpec {
    let arena = ArenaSpec { min_x: -640.0, max_x: 640.0, ground_y: -360.0, ceiling_y: 360.0, hazard_floor: false };
    let boss = BossSpec { x: 500.0, y: 0.0, half_w: 40.0, half_h: 40.0, max_hp: 500.0, ..SAMPLE_SPEC.boss };
    LevelSpec::new(arena, BossSpec { n_phases: 1, ..boss }, &[], &[], 1).with_flight(FlightSpec::PLANE)
}

fn drone() -> MinionSpec {
    MinionSpec { half_w: 20.0, half_h: 20.0, hp: 8.0, phase_mask: 0, ..MinionSpec::NONE }
}

#[test]
fn the_plane_flies_inside_the_arena_and_its_shots_hurt_the_boss() {
    let mut s = play(empty());
    assert!(flying(&s) && plane_view(&s).is_some());
    assert_eq!((s.x, s.y), (-300.0, 0.0));
    for _ in 0..240 {
        tick(&mut s, &InputState { move_x: -1, move_y: 1, ..IDLE });
    }
    // los margenes de PlanePlayerMotor (70 y 65), con los pocos px que el avion se pasa al perseguir su punto
    assert!((s.x + 640.0 - 70.0).abs() < 8.0 && (s.y - (360.0 - 65.0)).abs() < 8.0, "{} {}", s.x, s.y);
    for _ in 0..240 {
        let down = if s.y > 0.0 { -1 } else { 0 };
        tick(&mut s, &InputState { move_y: down, shoot_held: true, ..IDLE });
    }
    let g = game_ref(&s);
    assert!(g.life.hp < g.life.max_hp && s.super_meter > 0.0, "hp {} barra {}", g.life.hp, s.super_meter);
}

#[test]
fn ex_bombs_and_the_super_reach_the_boss_and_minions_cover_him() {
    let shield = MinionSpec { x: 300.0, hp: 1.0e6, phase_mask: 1, half_h: 200.0, ..drone() };
    let mut s = play(empty().with_minions(&[shield]));
    for _ in 0..120 {
        tick(&mut s, &InputState { shoot_held: true, ..IDLE });
    }
    assert_eq!(game_ref(&s).life.hp, 500.0, "el esbirro se lleva las balas");
    assert!(game_ref(&s).minions[0].hp < 1.0e6);
    let mut s = play(empty());
    crate::game_set_plane_bomb(&mut *s, 1);
    s.super_meter = SUPER_METER_MAX;
    let mut low = 500.0f32;
    for f in 0..900 {
        // acercarse: la explosion del super solo alcanza lo cercano
        let ahead = s.x < 380.0;
        tick(&mut s, &InputState { move_x: ahead as i8, ex_pressed: f == 120, ..IDLE });
        s.hp = 3;
        set_plane_health(&mut s, 3);
        low = low.min(game_ref(&s).life.hp);
    }
    assert!(low < 500.0, "el super le pega");
}

#[test]
fn a_ground_level_never_touches_the_plane() {
    let mut s = play(SAMPLE_SPEC);
    assert!(!flying(&s) && plane_view(&s).is_none());
    let start = s.y;
    for _ in 0..60 {
        tick(&mut s, &InputState { move_y: 1, ..IDLE });
    }
    assert_eq!(s.y, start, "arriba no lo levanta del suelo");
}

#[test]
fn touching_and_parrying_work_in_the_air() {
    let pink = TriggerSpec {
        kind: EmitterKind::Aimed,
        phase_mask: 1,
        at_time: 0.1,
        speed: 600.0,
        radius: 20.0,
        parryable: true,
        ..TriggerSpec::NONE
    };
    let mut spec = empty();
    (spec.triggers[0], spec.n_triggers) = (pink, 1);
    let mut s = play(spec);
    let mut f = 0;
    while s.hp == 3 && f < 200 {
        tick(&mut s, &IDLE);
        f += 1;
    }
    assert_eq!((s.hp, live(&s)), (2, 0), "la bala pega una vez y desaparece");
    let mut s = play(spec);
    for _ in 0..200 {
        let near = game_ref(&s).projs.active().iter().any(|p| p.kind == 2 && p.x - s.x < 110.0);
        tick(&mut s, &InputState { jump_pressed: near, ..IDLE });
    }
    assert_eq!((s.hp, s.parries_count), (3, 1));
    assert!(s.super_meter >= EX_COST);
}

#[test]
fn routes_pass_through_every_point_at_an_even_pace() {
    let pts = [[0.0, 0.0], [100.0, 0.0], [100.0, 300.0], [400.0, 300.0]];
    for shape in [RouteShape::Line, RouteShape::Curve] {
        let r = RouteSpec::new(shape, &pts, 7.0);
        for (t, p) in [(0.0, pts[0]), (1.0, pts[1]), (4.0, pts[2]), (7.0, pts[3]), (99.0, pts[3]), (-1.0, pts[0])] {
            let (x, y) = r.at(t, (0.0, 0.0));
            assert!((x - p[0]).abs() < 0.01 && (y - p[1]).abs() < 0.01, "{shape:?} {t}: {x} {y}");
        }
        // sin saltos: en un cuadro nunca avanza mucho mas que su rapidez media (100 px/s)
        let mut last = r.at(0.0, (0.0, 0.0));
        for f in 1..=420 {
            let p = r.at(f as f32 * DT, (0.0, 0.0));
            let d = sqrtf((p.0 - last.0) * (p.0 - last.0) + (p.1 - last.1) * (p.1 - last.1));
            assert!(d < 2.0 * 100.0 * DT, "{shape:?} cuadro {f}: {d}");
            last = p;
        }
    }
    let r = RouteSpec::new(RouteShape::Curve, &pts, 7.0);
    let (back, whole) = (r.with_mode(PathMode::PingPong), r.with_mode(PathMode::Loop));
    assert_eq!(back.at(9.0, (0.0, 0.0)), back.at(5.0, (0.0, 0.0)));
    assert!(r.done(7.0) && !back.done(70.0) && !whole.done(70.0));
    // el bucle cierra sin quiebre: la velocidad antes y despues de la vuelta es casi la misma
    let v = |t: f32| (whole.at(t + 0.001, (0.0, 0.0)).0 - whole.at(t, (0.0, 0.0)).0) / 0.001;
    assert!((v(6.998) - v(7.001)).abs() < 8.0, "{} {}", v(6.998), v(7.001));
    let here = RouteSpec::new(RouteShape::Orbit, &[[0.0, 0.0], [50.0, 20.0]], 4.0).from_spawn();
    let (x, y) = here.at(1.0, (10.0, 5.0));
    assert!((x - 10.0).abs() < 0.01 && (y - 25.0).abs() < 0.01);
    for bad in [RouteSpec::NONE, RouteSpec::new(RouteShape::Curve, &[[3.0, 4.0]; 5], 0.0)] {
        let (x, y) = bad.at(1.0, (3.0, 4.0));
        assert_eq!((x, y), (3.0, 4.0), "sin recorrido se queda en su sitio");
    }
}

#[test]
fn a_wave_sends_its_members_one_by_one_along_the_route() {
    let route = RouteSpec::new(RouteShape::Line, &[[600.0, 200.0], [-600.0, 200.0]], 2.0);
    let wave = WaveSpec { at_time: 0.5, gap: 0.25, count: 4, route: 0, phase_mask: 1, ..WaveSpec::NONE };
    let mut s = play(empty().with_minions(&[drone()]).with_routes(&[route]).with_waves(&[wave]));
    let count = |s: &GameState| game_ref(s).live_minions().count();
    let (mut seen, mut peak) = (std::vec::Vec::new(), 0);
    for f in 0..240 {
        tick(&mut s, &IDLE);
        if count(&s) > peak {
            peak = count(&s);
            seen.push(f);
        }
        for (i, m, _) in game_ref(&s).live_minions() {
            assert!(m.y == 200.0 && (m.t == 0.0 || (game_ref(&s).flyers[i].vx + 600.0).abs() < 1.0));
        }
    }
    assert_eq!((peak, seen.len()), (4, 4));
    assert!(seen.windows(2).all(|w| (14..=16).contains(&(w[1] - w[0]))), "{seen:?}");
    assert_eq!(count(&s), 0, "al terminar la ruta se van");
    // en fila y con el tope de su ficha
    let row = WaveSpec { count: 6, dy: 40.0, phase_mask: 1, ..WaveSpec::NONE };
    let few = MinionSpec { max_alive: 4, ..drone() };
    let mut s = play(empty().with_minions(&[few]).with_waves(&[row]));
    tick(&mut s, &IDLE);
    let ys: std::vec::Vec<f32> = game_ref(&s).live_minions().map(|(_, m, _)| m.y).collect();
    assert_eq!(ys, [0.0, 40.0, 80.0, 120.0]);
}

#[test]
fn guns_fire_from_the_minion_on_its_own_clock() {
    let shot = TriggerSpec { speed: 100.0, radius: 5.0, manual: true, phase_mask: 1, ..TriggerSpec::NONE };
    let still = MinionSpec { x: 100.0, y: 150.0, phase_mask: 1, at_time: 0.5, ..drone() };
    let gun = GunSpec { at_time: 0.2, repeat_every: 0.5, ..GunSpec::NONE };
    let mut spec = empty().with_minions(&[still]).with_guns(&[gun, GunSpec { at_time: 0.0, ..GunSpec::NONE }]);
    (spec.triggers[0], spec.n_triggers) = (shot, 1);
    let mut s = play(spec);
    let mut at = std::vec::Vec::new();
    for f in 0..120 {
        let before = game_ref(&s).fired;
        tick(&mut s, &IDLE);
        if game_ref(&s).fired > before {
            at.push(f);
            let p = game_ref(&s).projs.active().iter().rev().find(|p| p.t == 0.0).unwrap();
            assert_eq!((p.x, p.y), (100.0, 150.0));
        }
    }
    // aparece en el cuadro 30: el arma 1 tira una vez al nacer; la 0, a los 0.2 s y cada 0.5 s
    assert_eq!(at.len(), 4, "{at:?}");
    assert!(
        at[1] - at[0] >= 11 && (29..=31).contains(&(at[2] - at[1])) && (29..=31).contains(&(at[3] - at[2])),
        "{at:?}"
    );
}

#[test]
fn the_boss_rides_a_route_until_he_is_told_to_move() {
    let eight = RouteSpec::new(RouteShape::Eight, &[[300.0, 0.0], [50.0, 100.0]], 4.0);
    let ride = RideSpec { at_time: 0.5, enter_secs: 1.0, phase_mask: 1, ..RideSpec::NONE };
    let stop = MoveSpec { at_time: 3.0, x: 100.0, y: -50.0, secs: 0.5, phase_mask: 1, ..MoveSpec::NONE };
    let mut s = play(empty().with_routes(&[eight]).with_rides(&[ride]).with_moves(&[stop]));
    let mut last = boss_pos(&s);
    for f in 0..300 {
        tick(&mut s, &IDLE);
        let p = boss_pos(&s);
        assert!((p.0 - last.0).abs() < 10.0 && (p.1 - last.1).abs() < 10.0, "salto en el cuadro {f}");
        last = p;
        if f == 150 {
            assert!((p.0 - 300.0).abs() <= 50.1 && p.1.abs() <= 100.1, "va en la ruta: {p:?}");
        }
    }
    assert_eq!(last, (100.0, -50.0));
}

#[test]
fn the_template_plays_to_the_end_on_every_difficulty() {
    for d in [Difficulty::Simple, Difficulty::Regular, Difficulty::Expert] {
        let run = || {
            let mut s = play(template());
            s.difficulty = d as u8;
            apply_difficulty(&mut s);
            let (mut f, mut minions, mut phases) = (0, 0, 0);
            while !s.level_won && f < 60 * 240 {
                let dy = boss_pos(&s).1 - s.y;
                let up = if dy.abs() < 12.0 { 0 } else { dy.signum() as i8 };
                let held = InputState { move_y: up, shoot_held: true, ex_pressed: f % 300 == 299, ..IDLE };
                tick(&mut s, &held);
                (s.hp, s.death_timer) = (3, 0.0);
                set_plane_health(&mut s, 3);
                minions = minions.max(game_ref(&s).live_minions().count());
                phases = phases.max(game_ref(&s).life.phase + 1);
                f += 1;
            }
            (s.level_won, f, minions, phases, s.rng)
        };
        let end = run();
        assert!(end.0 && end.2 >= 4, "{d:?}: {end:?}");
        assert_eq!(end.3, if d == Difficulty::Simple { 2 } else { 3 });
        assert_eq!(end, run(), "la misma partida sale igual");
    }
}

#[test]
fn new_tables_survive_the_file_and_damaged_references_are_harmless() {
    let t = template();
    assert_eq!((t.n_routes, t.n_waves, t.n_rides, t.n_guns, t.flight.on), (4, 3, 2, 1, true));
    let mut out = [0; MAX_LEVEL_BYTES];
    let n = encode_level(&t, &mut out).unwrap();
    assert_eq!(&out[..n], FLIGHT_FILE, "Python y Rust escriben igual");
    // numeros de cosas que no existen
    let mut bad = t;
    for w in bad.waves.iter_mut() {
        (w.minion, w.route) = (w.minion + 90, 77);
    }
    (bad.waves[1].minion, bad.rides[0].route, bad.guns[0].trigger) = (0, 200, 200);
    let mut s = play(bad);
    for _ in 0..1200 {
        tick(&mut s, &IDLE);
    }
    let chase = MinionMove::Chase { speed: 100.0, fly: true };
    let lone = MinionSpec { motion: chase, phase_mask: 1, x: 300.0, ..drone() };
    let mut s = play(empty().with_minions(&[lone]));
    for _ in 0..60 {
        tick(&mut s, &IDLE);
    }
    assert!(game_ref(&s).minions[0].x < 210.0, "sin ruta sigue el movimiento de su ficha");
}
