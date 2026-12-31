//! Calibracion contra Steam (Regular). Las trazas viven fuera del repo (`core/src/tests/traces` del arbol
//! principal); aqui solo quedan los numeros, con su traza y cuadro. `223940` = `trace_flyingmermaid_20261221_223940`.
use super::super::props::PROPS;
use super::super::shots::shape;
use super::*;

/// Congela el patron para probar un actor suelto.
fn freeze(s: &mut GameState) {
    let g = game(s);
    (g.seq.wait, g.queen.want) = (1e9, 0);
}

pub(super) fn idle_queen(seed: u32) -> Box<GameState> {
    let mut s = new_fight(DIFF_NORMAL, seed);
    freeze(&mut s);
    run_until(&mut s, 5.0, "reposo", |s| game_ref(s).queen.act == queen::IDLE);
    s
}

fn shot(s: &GameState, k: Kind) -> Proj {
    *game_ref(s).shots.active().iter().find(|p| p.kind != 0 && p.tag == k as u8).expect("sin proyectil")
}

pub(super) fn near(a: f32, b: f32, tol: f32, what: &str) {
    assert!((a - b).abs() <= tol, "{what}: {a} != {b} (±{tol})");
}

/// `223940` f160: la sirena queda en reposo 2.667 s despues de empezar.
#[test]
fn intro_ends_on_trace_frame() {
    let mut s = new_fight(DIFF_NORMAL, 1);
    freeze(&mut s);
    let n = run_until(&mut s, 5.0, "reposo", |s| game_ref(s).queen.act == queen::IDLE);
    near(n as f32, 160.0, 2.0, "cuadro de reposo");
    near(game_ref(&s).queen.y, 120.0, 0.5, "y");
    near(game_ref(&s).queen.x, 375.0, 0.5, "x");
}

/// `223940`: grito desde f435, primera tanda de fantasmas en f521.
#[test]
fn yell_timing() {
    let mut s = idle_queen(2);
    game(&mut s).queen.want = queen::YELL;
    run_until(&mut s, 3.0, "grito", |s| game_ref(s).queen.act == queen::YELL);
    let n = run_until(&mut s, 3.0, "fantasmas", |s| shots(s, Kind::Yell) > 0);
    near(n as f32, 86.0, 4.0, "cuadros hasta el grito");
    assert_eq!(shots(&s, Kind::Yell), 3);
}

/// `223940`: la tortuga aparece en f279 con collider en f359; la bala sale en f476 desde (24.85, -108.2) con la
/// tortuga en x = -18.15.
#[test]
fn turtle_wakes_and_fires() {
    let mut s = idle_queen(3);
    let mut g = *game(&mut s);
    g.summon_turtle(&mut s);
    *game(&mut s) = g;
    let n = run_until(&mut s, 3.0, "collider", |s| game_ref(s).turtle.st == critters::ACT);
    near(n as f32, 89.0, 2.0, "despertar");
    // f359..459: se mece entre -271.85 y -261.85
    near(game_ref(&s).turtle.y, -266.85, 5.1, "y");
    run_until(&mut s, 8.0, "bala", |s| shots(s, Kind::Cannon) > 0);
    let (t, ball) = (game_ref(&s).turtle, shot(&s, Kind::Cannon));
    near(ball.x - t.x, 43.0, 0.1, "raiz x");
    near(ball.y - t.y, 162.0, 0.1, "raiz y");
}

/// `223940`: caja del caballito 61.72 x 194.59 centrada en y = -238.4, activa 226 cuadros despues de salir
/// (f1877 -> f2103), con vaiven de ±5 px.
#[test]
fn seahorse_box() {
    let mut s = idle_queen(4);
    game(&mut s).summon_seahorse((-300.0, 0.0));
    let n = run_until(&mut s, 6.0, "collider", |s| game_ref(s).seahorse_ready());
    near(n as f32, 226.0, 3.0, "despertar");
    let sea = game_ref(&s).sea;
    near(sea.y + hits::SEA_BOX.1, -241.93, 5.1, "centro y");
    near(2.0 * hits::SEA_BOX.2, 61.72, 0.1, "ancho");
    near(2.0 * hits::SEA_BOX.3, 194.59, 0.1, "alto");
}

/// `223940` f1360, f1432, f1504: abanicos separados 72 cuadros.
#[test]
fn spreadshot_cadence() {
    let mut s = idle_queen(5);
    let g = game(&mut s);
    // el siguiente pez sera el del abanico
    (g.queen.want, g.queen.fish_order) = (queen::FISH, 1);
    let mut times = [0usize; 2];
    let mut frames = 0;
    let mut last = 0;
    for slot in &mut times {
        frames += run_until(&mut s, 8.0, "abanico", |s| {
            let newest = game_ref(s).shots.active().iter().any(|p| p.tag == Kind::Spread as u8 && p.t < 1.5 * DT);
            newest && game_ref(s).queen.i as usize > last
        });
        last = game_ref(&s).queen.i as usize;
        *slot = frames;
    }
    near((times[1] - times[0]) as f32, 72.0, 2.0, "cadencia");
}

/// `223940` f3237..3308: 20 cuadros con pulsaciones gastan los 2.3 s de piedra.
#[test]
fn stone_breaks_with_presses() {
    let mut s = new_fight(DIFF_NORMAL, 6);
    let time = PROPS[DIFF_NORMAL as usize].stone;
    near(time, 2.3, 1e-3, "StoneTime");
    let stone = &mut game(&mut s).stone;
    stone.petrify(time);
    let mut presses = 0;
    let mut i = idle_input();
    for _ in 0..600 {
        i.jump_pressed = !i.jump_pressed;
        stone.update(&i, DT);
        presses += i.jump_pressed as u32;
        if stone.left <= 0.0 {
            break;
        }
    }
    assert_eq!(presses, 20);
    // sin pulsar no se gasta
    stone.since = 5.0;
    stone.petrify(time);
    (0..600).for_each(|_| stone.update(&idle_input(), DT));
    near(stone.left, time, 1e-3, "sin botones");
}

#[test]
fn stone_freezes_the_plane() {
    let mut s = new_fight(DIFF_NORMAL, 7);
    run_until(&mut s, 1.0, "avion", |s| game_ref(s).queen.clock > 0.5);
    let before = game_ref(&s).rig.plane.motor;
    game(&mut s).stone.petrify(2.3);
    let mut i = idle_input();
    (i.move_x, i.shoot_held) = (1, true);
    (0..20).for_each(|_| frame(&mut s, &i));
    let after = game_ref(&s).rig.plane.motor;
    assert_eq!((before.x, before.y), (after.x, after.y));
}

/// `223940` f3580: la anguila de la escena (386, -991) dispara desde (422, 106) a 215, 188.75, 162.5, 136.25 y 110°.
#[test]
fn eel_volley_from_trace_root() {
    let mut s = idle_queen(8);
    let mut g = *game(&mut s);
    g.start_merdusa(375.0, 120.0);
    g.med.x = 375.0;
    g.eels[7].st = merdusa::E_IDLE;
    g.fire_eel(7);
    let v: std::vec::Vec<Proj> = g.shots.active().iter().filter(|p| p.kind != 0).copied().collect();
    assert_eq!(v.len(), 5);
    for (p, deg) in v.iter().zip([110.0f32, 136.25, 162.5, 188.75, 215.0]) {
        near(p.x, 422.0, 0.5, "raiz x");
        near(p.y, 106.0, 0.5, "raiz y");
        let got = crate::math::atan2f(p.vy, p.vx).to_degrees();
        near((got + 360.0) % 360.0, deg, 0.1, "angulo");
    }
}

/// `224337`/`223940`: espiral de la tortuga 6.92 px/cuadro, rayo del ojo 12.42 y pilar de coral 5.583.
#[test]
fn straight_speeds() {
    let p = &PROPS[DIFF_NORMAL as usize];
    near(p.turtle_spread * DT, 6.92, 0.02, "espiral");
    near(p.blast_speed * DT, 12.42, 0.02, "rayo del ojo");
    near(p.coral_speed * DT, 5.583, 0.01, "coral");
}

/// `223940` f4340 -> f4341: el craneo pasa de (158.08, 178.03) a (154.87, 177.50).
#[test]
fn skull_first_step() {
    let mut s = idle_queen(9);
    let mut g = *game(&mut s);
    g.shots.clear();
    let at = (158.08f32, 178.03f32);
    let (ux, uy) = (-0.99f32, -0.141);
    g.shoot(Kind::Skull, false, at, (ux, uy), -at.0 / at.1);
    g.step_shots((-520.0, 80.0), DT);
    g.step_shots((-520.0, 80.0), DT);
    let sk = g.shots.active()[0];
    near((sk.x - at.0).hypot(sk.y - at.1), (3.21f32).hypot(0.53), 0.4, "paso");
    let Probe::Circle(.., r) = shape(&sk) else { panic!() };
    near(r, 27.0, 1e-3, "radio");
}

/// `223940`, collider - `transform` de la sirena: 20 en reposo (f200), 70 anticipando (f478), -60 gritando (f520).
#[test]
fn queen_collider_follows_the_yell() {
    let mut s = idle_queen(10);
    let center = |s: &GameState| game_ref(s).boss_ball().unwrap().0;
    near(center(&s), 395.0, 0.1, "reposo");
    game(&mut s).queen.want = queen::YELL;
    run_until(&mut s, 3.0, "grito", |s| game_ref(s).queen.act == queen::YELL);
    let n = run_until(&mut s, 3.0, "boca", |s| game_ref(s).queen.phase == 2);
    near(n as f32, 78.0, 3.0, "f435 -> f513");
    run_until(&mut s, 1.0, "grito", |s| game_ref(s).queen.phase == 3);
    near(center(&s), 315.0, 0.1, "gritando");
}

/// `223940`: el collider de la Medusacabeza va de +40 a 0 mientras carga el rayo (f3192..3230) y vuelve.
#[test]
fn merdusa_collider_moves_with_the_beam() {
    let mut s = new_fight(DIFF_NORMAL, 17);
    let g = game(&mut s);
    g.start_merdusa(305.0, 120.0);
    assert_eq!(g.merdusa_offset(), 40.0);
    g.med.act = merdusa::ZAP_START;
    g.med.clock = 14.0 / 60.0;
    near(g.merdusa_offset(), 24.0, 2.0, "f+14");
    g.med.act = merdusa::ZAP;
    assert_eq!(g.merdusa_offset(), 0.0);
}

/// Trayectorias de `223940_shots.csv`: (tipo, salida, velocidad inicial, [(cuadros, x, y)]).
/// (tipo, salida, velocidad, recorrido).
type Path = (Kind, (f32, f32), (f32, f32), &'static [(usize, f32, f32)]);

#[test]
fn trajectories_match_the_shot_capture() {
    let p = &PROPS[DIFF_NORMAL as usize];
    let cases: [Path; 3] = [
        // bala de anguila, f3580 (215°)
        (
            Kind::EelShot,
            (422.0, 106.0),
            (-0.81915 * p.eel_speed, -0.57358 * p.eel_speed),
            &[(5, 387.9, 82.1), (13, 333.3, 43.9), (37, 169.4, -70.9), (61, 5.6, -185.6)],
        ),
        // pez que salta, f1677 (la captura pierde un paso fisico entre el 5.º y el 12.º)
        (
            Kind::Fish,
            (193.3, 38.0),
            (-p.fish_speed, 300.0),
            &[(5, 109.7, 49.7), (12, -6.4, 28.8), (24, -207.0, -109.0), (36, -406.7, -374.1)],
        ),
        // bala de cañon, f476 (revienta a la altura 163)
        (Kind::Cannon, (24.8, -108.2), (210.0, 1133.0), &[(5, 24.8, -20.9), (13, 24.8, 89.9), (25, 24.8, 189.4)]),
    ];
    for (kind, at, v, path) in cases {
        let mut s = idle_queen(18);
        let g = game(&mut s);
        g.shots.clear();
        g.shoot(kind, false, at, v, 0.0);
        g.step_shots((-520.0, 0.0), DT);
        let mut n = 0;
        for &(frame, x, y) in path {
            // la captura ve el primer paso un cuadro despues de nacer
            while n < frame {
                g.step_shots((-520.0, 0.0), DT);
                n += 1;
            }
            let shot = g.shots.active().iter().find(|q| q.kind != 0).expect("se perdio");
            near(shot.x, x, 2.0, "x");
            near(shot.y, y, 2.0, "y");
        }
    }
}

/// `223940`: la cabeza nace en (390, 280) en f4176, arranca 1.75 s despues y sube y baja por los puntos del coral.
#[test]
fn head_follows_the_coral_like_steam() {
    let path = [
        (120, 403.7, 268.3),
        (180, 458.7, 139.8),
        (240, 500.0, 61.1),
        (300, 500.0, -13.3),
        (390, 500.0, 75.7),
        (510, 500.0, -37.5),
        (660, 500.0, 135.6),
        (900, 500.0, 75.1),
        (1170, 500.0, 135.5),
    ];
    let mut s = idle_queen(19);
    let mut g = *game(&mut s);
    g.start_merdusa(375.0, 120.0);
    g.start_head(&mut s);
    assert_eq!((g.head.x, g.head.y), (390.0, 280.0));
    let (mut n, mut worst) = (0, 0.0f32);
    for (frame, x, y) in path {
        while n < frame {
            g.step_head(&mut s, DT);
            n += 1;
        }
        worst = worst.max((g.head.x - x).abs()).max((g.head.y - y).abs());
        std::println!("f+{frame}: ({:.1}, {:.1}) Steam ({x}, {y})", g.head.x, g.head.y);
    }
    assert!(worst < 2.0, "desviacion {worst}");
}

/// `PlayerStatsManager.TakeDamage`: recibir daño real limpia `StoneTime`, pero `in_super` o no recibir golpe no lo hace.
#[test]
fn damage_clears_stone() {
    let mut s = new_fight(DIFF_NORMAL, 21);
    let (cx, cy, ..) = game_ref(&s).rig.plane.hurtbox();
    game(&mut s).stone.petrify(2.3);
    game(&mut s).shoot(Kind::Homer, false, (cx, cy), (1.0, 0.0), 0.0);
    // con super activo no recibe daño real ni rompe la piedra
    game(&mut s).rig.plane.weapons.in_super = true;
    combat(&mut s, DT);
    assert!(game_ref(&s).stone.left > 0.0);
    assert_eq!(game_ref(&s).rig.plane.status.health, 3);
    // sin super y sin i-frames, el golpe quita vida y rompe la piedra en el mismo cuadro
    game(&mut s).rig.plane.weapons.in_super = false;
    game(&mut s).rig.plane.status.clear_invulnerable();
    combat(&mut s, DT);
    assert_eq!(game_ref(&s).stone.left, 0.0);
    assert_eq!(game_ref(&s).rig.plane.status.health, 2);
}

/// `summonPufferFish_cr` comprueba `t < spawnDuration` antes de esperar `delay`: 7 en Simple, 9 en Regular y 9 en Expert.
#[test]
fn pufferfish_wave_counts_match_unity() {
    for (diff, expected) in [(DIFF_EASY, 7), (DIFF_NORMAL, 9), (DIFF_HARD, 9)] {
        let mut s = new_fight(diff, 22);
        let mut g = *game(&mut s);
        (g.seq.wait, g.queen.want) = (1e9, 0);
        g.summon_school(&mut s);
        let mut waves = 1usize;
        let mut prev_i = g.school.i;
        for _ in 0..1200 {
            if !g.school.on {
                break;
            }
            g.step_critters(&mut s, DT);
            if g.school.i != prev_i {
                waves += 1;
                prev_i = g.school.i;
            }
        }
        *game(&mut s) = g;
        assert_eq!(waves, expected, "dificultad {diff}");
    }
}

/// `FlyingMermaid_Fish_A/C.prefab`: `PolygonCollider2D` inclinado de 4 vertices.
#[test]
fn jumping_fish_uses_unity_polygon() {
    let mut s = new_fight(DIFF_NORMAL, 23);
    game(&mut s).shots.clear();
    game(&mut s).shoot(Kind::Fish, false, (0.0, 0.0), (-1000.0, 300.0), 0.0);
    // hurtbox en (120, -75): dentro del poligono real, fuera de la caja antigua 85x45
    let m = &mut game(&mut s).rig.plane.motor;
    (m.x, m.y) = (130.0, -90.0);
    assert!(game(&mut s).touch_player());
    // hurtbox en [32.5..107.5, 35..85]: fuera del poligono real, dentro de la caja antigua 85x45
    let m = &mut game(&mut s).rig.plane.motor;
    (m.x, m.y) = (80.0, 45.0);
    assert!(!game(&mut s).touch_player());
}

/// `FlyingMermaidLevelMerdusa.intro_cr`: el clip acaba en 0.75 s, pero el nivel espera 1.0 s para pedir el primer patron.
#[test]
fn merdusa_sequencer_waits_full_intro_second() {
    let mut s = new_fight(DIFF_NORMAL, 24);
    let mut g = *game(&mut s);
    g.stage = 1;
    g.queen.act = queen::GONE;
    g.seq = Sequencer::default();
    g.start_merdusa(375.0, 120.0);
    for n in 0..70 {
        g.step(&mut s, (-550.0, 74.3), DT);
        if n == 46 {
            assert_eq!(g.med.act, merdusa::IDLE);
            assert!(!g.seq.running && !g.med.want && g.seq.wait == 0.0);
        }
        if n == 61 {
            assert!(g.seq.running || g.med.want || g.seq.wait > 0.0);
        }
    }
}
