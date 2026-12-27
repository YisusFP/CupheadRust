//! Pruebas de Rugged Ridge. Los numeros de Steam salen de las trazas platforming_level_3_2 (20261221_233234 y
//! 20261221_233333), copiados a mano como constantes: aqui no se abre ningun archivo.
use super::enemies::data::*;
use super::enemies::{cyclops, dragon, fan, flamer, miner, satyr, wall};
use super::game::{EXIT_DONE, game, game_ref};
use super::machines::{EL_DONE, EL_LOOP, EL_WAIT};
use super::scene_gen::*;
use super::view::*;
use crate::types::*;

const DT: f32 = 1.0 / 60.0;
const IDLE: InputState = InputState {
    move_x: 0,
    move_y: 0,
    jump_pressed: false,
    jump_held: false,
    dash_pressed: false,
    dash_held: false,
    lock_held: false,
    shoot_held: false,
    ex_pressed: false,
};

fn spawn(seed: u32) -> Box<GameState> {
    let mut s = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init_mountain(s.as_mut_ptr(), seed);
    unsafe { s.assume_init() }
}

/// Con la tarjeta de inicio ya corrida (las trazas empiezan en Level.Started, ~1.2 s despues de Start).
fn start(seed: u32) -> Box<GameState> {
    let mut s = spawn(seed);
    while s.intro_state != INTRO_STATE_FIGHT {
        crate::game_update(&mut *s, &IDLE, DT);
    }
    s
}

/// Un cuadro sin que los enemigos puedan tocar al jugador.
fn tick(s: &mut GameState, inp: &InputState) {
    s.hp = 3;
    s.invuln_timer = 1.0;
    crate::game_update(s, inp, DT);
}

/// Pone al jugador y la camara en (x, y).
fn teleport(s: &mut GameState, x: f32, y: f32) {
    (s.x, s.y) = (x, y);
    s.grounded = false;
    s.y_norm = 0.0;
    let g = game(s);
    g.parent = -1;
    g.local_par = -1;
    (g.cam.x, g.cam.y) = super::camera::closest_point((x, y), (x, y));
}

fn near(a: f32, b: f32, tol: f32) -> bool {
    (a - b).abs() <= tol
}

#[test]
fn state_fits_level_data_and_spawns_on_the_first_ledge() {
    assert!(core::mem::size_of::<super::game::ForestGame>() <= 4224);
    assert!(core::mem::align_of::<super::game::ForestGame>() <= 8);
    let s = spawn(7);
    assert_eq!(s.level_id, LEVEL_MOUNTAIN);
    assert!(s.grounded && near(s.y, 8.753, 0.01), "y={}", s.y);
    assert_eq!(super::camera_pos(&s), (-86.0, 145.0));
}

/// 233333 f150-f170: dos pixeles por cuadro (120 px/s) con el jugador en Scale_Left; f200: de vuelta en reposo.
#[test]
fn scale_sinks_under_the_player_and_returns() {
    let mut s = start(1);
    teleport(&mut s, 99.0, 60.0);
    for _ in 0..30 {
        tick(&mut s, &IDLE);
    }
    let y = |s: &GameState, k: usize| game_ref(s).movers[MV_SCALE + k].y - MOVERS[MV_SCALE + k].oy;
    let y0 = y(&s, 0);
    let feet = s.y;
    for _ in 0..10 {
        tick(&mut s, &IDLE);
    }
    assert!(near(y(&s, 0) - y0, -20.0, 0.01) && near(s.y - feet, -20.0, 0.01), "{} {}", y(&s, 0) - y0, s.y - feet);
    for _ in 0..90 {
        tick(&mut s, &IDLE);
    }
    assert!(near(y(&s, 0), -120.0, 0.01) && near(y(&s, 1), 120.0, 0.01));
    assert_eq!(game_ref(&s).mach.scale[0], super::machines::SCALE_LEFT_DOWN);
    teleport(&mut s, -500.0, 60.0);
    for _ in 0..70 {
        tick(&mut s, &IDLE);
    }
    assert!(near(y(&s, 0), 0.0, 0.01) && near(y(&s, 1), 0.0, 0.01));
    assert_eq!(game_ref(&s).mach.scale[0], super::machines::SCALE_STILL);
}

/// 233333: triggerPoint en f1916, primer paso en f1970, 126 pasos hasta f2095, 17 s de fondo en bucle y 247 pasos
/// frenando; termina con ScrollingPieces corrido (-2646.45, 2646.46). La camara se suelta 1 s despues.
#[test]
fn elevator_follows_steam_timeline() {
    let mut s = start(3);
    for _ in 0..70 {
        tick(&mut s, &IDLE);
    }
    teleport(&mut s, 10090.0, 190.0);
    tick(&mut s, &IDLE);
    assert_eq!(game_ref(&s).mach.phase, EL_WAIT);
    assert!(!game_ref(&s).col_enabled(DOOR_COLS[1]));
    s.x = 10130.0;
    let (mut n, mut first, mut stop, mut resume, mut last) = (0, 0, 0, 0, 0);
    let mut prev = game_ref(&s).scroll().0;
    while game_ref(&s).mach.phase != EL_DONE && n < 2000 {
        tick(&mut s, &IDLE);
        n += 1;
        let x = game_ref(&s).scroll().0;
        if x != prev {
            if first == 0 {
                first = n;
            } else if stop > 0 && resume == 0 {
                resume = n;
            }
            last = n;
        } else if first > 0 && stop == 0 {
            stop = n;
        }
        prev = x;
        if n == 600 {
            assert_eq!(game_ref(&s).mach.phase, EL_LOOP);
            assert!(game_ref(&s).cam.locked && game_ref(&s).col_enabled(DOOR_COLS[1]));
        }
    }
    assert!((54..=56).contains(&first), "primer paso {first}");
    assert_eq!(stop - first, 126);
    assert!((1021..=1023).contains(&(resume - stop + 1)), "bucle {}", resume - stop);
    assert_eq!(last - resume + 1, 247);
    let sc = game_ref(&s).scroll();
    assert!(near(sc.0, -2646.45, 0.5) && near(sc.1, 2646.46, 0.5), "{sc:?}");
    assert!(!game_ref(&s).cam.locked && !game_ref(&s).mach.moving);
    // LevelCoin hija de DragUp: 9625.56, 1022.47 en Steam
    let c = game_ref(&s).coin_pos(super::game::SCROLL_COIN);
    assert!(near(c.0, 9625.56, 0.5) && near(c.1, 1022.47, 0.5), "{c:?}");
}

/// 233333 f390-f492: la bajada, 18 cuadros de Jump_Start, 1 de Jump_Loop y 18 de Jump_End; queda en y 222.40.
#[test]
fn miner_lands_like_steam_and_catches_its_pickaxe() {
    let mut s = start(5);
    let mut seen = [0u32; 8];
    let mut throw = None;
    for f in 0..700u32 {
        tick(&mut s, &IDLE);
        let g = game_ref(&s);
        let m = &g.en.miners[0];
        if !m.alive() {
            continue;
        }
        if m.anim.st == miner::A_CATCH && seen[miner::A_CATCH as usize] == 0 {
            // Attack 1225 -> Catch 1386
            assert!((160..=162).contains(&seen[miner::A_ATTACK as usize]), "{seen:?}");
            break;
        }
        seen[m.anim.st as usize] += 1;
        if let Some(p) = g.en.picks.iter().find(|p| p.active && p.owner == 0)
            && throw.is_none()
        {
            throw = Some((f, p.from, p.to));
        }
    }
    assert_eq!((seen[1], seen[2], seen[3]), (18, 1, 18));
    let m = &game_ref(&s).en.miners[0];
    assert!(near(m.y, 222.401, 0.01), "y={}", m.y);
    let (_, a, b) = throw.expect("no lanzo el pico");
    let d = crate::math::sqrtf((b.0 - a.0) * (b.0 - a.0) + (b.1 - a.1) * (b.1 - a.1));
    assert!(near(d, 650.0, 0.1) && near(a.1, m.y + 131.0, 0.01));
}

/// 233333 f367-f438: ida con easeOutSine desde (1875.94, 136.22), 71 posiciones y vuelta.
#[test]
fn pickaxe_matches_steam_samples() {
    let from = (1875.94, 136.2176);
    let to = (1280.4888, -124.4258);
    let mut p =
        miner::Pick { active: true, x: from.0, y: from.1, from, to, back: (1989.94, 313.8), ..Default::default() };
    let want =
        [(1, 1862.7513, 130.4442), (10, 1745.1107, 78.9501), (40, 1414.6998, -65.6785), (59, 1301.0888, -115.4087)];
    let mut k = 0;
    for f in 1..=60 {
        miner::pick_fixed(&mut p, DT);
        if want[k].0 == f {
            assert!(near(p.x, want[k].1, 0.05) && near(p.y, want[k].2, 0.05), "f{f}: {} {}", p.x, p.y);
            k = (k + 1).min(want.len() - 1);
        }
    }
}

/// 233333 f4590-f4674: y del salto y aterrizaje en 166.43 tras 98 FixedUpdate.
#[test]
fn satyr_jump_matches_steam() {
    let mut s = start(9);
    teleport(&mut s, 14836.0, 170.0);
    let mut k = 0;
    let want = [(15, 366.346), (27, 569.423), (39, 692.499), (51, 735.576), (75, 581.729), (87, 384.806)];
    for _ in 0..900 {
        teleport(&mut s, 14836.0, 166.43);
        tick(&mut s, &IDLE);
        let e = game_ref(&s).en.satyrs[0];
        if e.active {
            // el primer cuadro visible aun no tuvo FixedUpdate
            if let Some(w) = want.iter().find(|w| w.0 == k) {
                assert!(near(e.b.y, w.1, 0.02), "paso {k}: {} vs {}", e.b.y, w.1);
            }
            if e.anim.st == satyr::A_INTRO_CONTINUE {
                assert!((97..=99).contains(&k), "aterrizo en {k}");
                assert!(near(e.b.y, 166.43, 0.01) && e.col_on);
                return;
            }
            k += 1;
        }
    }
    panic!("no aparecio ningun satiro");
}

/// 233333 f3781-f3817: vuelo, 15 cuadros aplastado, 4 en OffsetRoot y rebote a 1272.8 px/s.
#[test]
fn wall_oil_bounces_like_steam() {
    let mut o = wall::Oil {
        x: 12425.55,
        y: 229.74,
        vy: 270.0,
        ground: 201.465,
        hit_t: -1.0,
        active: true,
        ..Default::default()
    };
    let cam = super::camera::Cam { x: 12000.0, y: 331.0, ..super::camera::init() };
    let (mut rng, mut sfx) = (1, 0);
    let want = [
        (1, 12419.72, 234.24),
        (6, 12390.56, 244.24),
        (16, 12332.23, 201.74),
        (17, 12351.57, 137.07),
        (31, 12351.57, 137.07),
        (32, 12305.57, 221.07),
        (35, 12305.57, 221.07),
        (36, 12299.73, 242.29),
        (87, 12002.25, 219.16),
    ];
    for f in 1..=87 {
        wall::oil_fixed(&mut o, DT);
        let z = (0.0, 0.0);
        let mut c = super::enemies::Ctx { rng: &mut rng, sfx: &mut sfx, cam: &cam, feet: z, center: z };
        wall::oil_update(&mut o, &mut c, DT);
        if let Some(w) = want.iter().find(|w| w.0 == f) {
            assert!(near(o.x, w.1, 0.3) && near(o.y, w.2, 0.3), "f{f}: ({}, {}) vs {w:?}", o.x, o.y);
        }
    }
}

/// Las llamas con StartCondition.Instant llevan dos move_cr: 2.6 rad/s (Mountains) contra 1.3 rad/s (Castle).
#[test]
fn instant_flamers_spin_twice_as_fast() {
    let mut s = start(2);
    for _ in 0..700 {
        tick(&mut s, &IDLE);
    }
    let a0: Vec<f32> = game_ref(&s).en.flamers.iter().map(|f| f.angle).collect();
    for _ in 0..30 {
        tick(&mut s, &IDLE);
    }
    for (i, f) in game_ref(&s).en.flamers.iter().enumerate() {
        let w = (f.angle - a0[i]).rem_euclid(core::f32::consts::TAU) * 2.0;
        let want = if FLAMERS[i].delay < 0.0 { 2.6 } else { 1.3 };
        assert!(near(w, want, 0.05), "llama {i}: {w}");
        let (dx, dy) = (f.x - FLAMERS[i].x, f.y - FLAMERS[i].y - 200.0);
        assert!(near(crate::math::sqrtf(dx * dx + dy * dy), FLAMERS[i].loop_size, 0.05));
    }
}

/// 233333 f1087-f1089: quieto en la caja del leon, 5.8333 px por cuadro hacia la izquierda.
#[test]
fn fan_pushes_only_while_roaring() {
    let mut s = start(4);
    teleport(&mut s, 4900.0, 10.0);
    for _ in 0..10 {
        tick(&mut s, &IDLE);
    }
    let mut pushed = 0;
    for _ in 0..400 {
        teleport(&mut s, 4900.0, 6.75);
        s.grounded = true;
        tick(&mut s, &IDLE);
        let dx = s.x - 4900.0;
        if near(dx, -350.0 * DT, 0.002) {
            pushed += 1;
        } else {
            assert!(near(dx, 0.0, 0.002), "dx={dx}");
        }
    }
    assert!(pushed > 60, "{pushed}");
    let en = &mut game(&mut s).en;
    fan::die(&mut en.fans[0], &mut en.sfx);
    tick(&mut s, &IDLE);
    tick(&mut s, &IDLE);
    assert_eq!(game_ref(&s).fan_force, 0.0);
}

/// LevelPlayerMotor.Move(): sin fuerza con superManager.state != Ready.
#[test]
fn wind_does_not_push_during_the_super() {
    let push = |super_state: u8| {
        let mut s = start(4);
        teleport(&mut s, 4900.0, 6.75);
        for _ in 0..10 {
            tick(&mut s, &IDLE);
        }
        let x = s.x;
        s.grounded = true;
        game(&mut s).fan_force = -350.0;
        let w = crate::weapons::loadout::ws(&mut s);
        (w.super_state, w.super_t, w.super_hit_cd) = (super_state, 0.1, 0.2);
        tick(&mut s, &IDLE);
        s.x - x
    };
    assert!(near(push(0), -350.0 * DT, 0.002));
    assert_eq!(push(2), 0.0);
    // PlayerSuperBeam acabo: el motor vuelve a Ready
    assert!(near(push(3), -350.0 * DT, 0.002));
}

/// Tag "Enemy" sin DamageReceiver encendido: la bala muere (CollisionDeath.Enemies) y no da cartas.
#[test]
fn cyclops_and_wall_body_stop_bullets_without_damage() {
    let mut s = start(6);
    game(&mut s).en.cyclops.phase = cyclops::P_CHASE;
    let b = cyclops::bounds(&game_ref(&s).en.cyclops).unwrap();
    assert!(super::enemies::circle_hits(&mut s, b.0, b.1, 10.0) && !super::enemies::target_damageable(&s));
    let mut s = start(6);
    game(&mut s).en.walls[1].on = true;
    // por encima de la cara, a la izquierda de la plataforma solida
    let (x, y) = (WALLS[1].x + 45.0 - 103.0 - 5.0, WALLS[1].y + 40.0);
    assert!(super::enemies::circle_hits(&mut s, x, y, 10.0) && !super::enemies::target_damageable(&s));
    assert!(super::enemies::circle_hits(&mut s, WALLS[1].head.0 - 65.0, WALLS[1].head.1 - 130.0, 10.0));
    assert!(super::enemies::target_damageable(&s));
}

/// 233333 f4960 y f4993: la cara recibe balas 33 cuadros antes de que el cuerpo choque.
#[test]
fn wall_body_turns_on_after_its_intro() {
    let mut s = start(6);
    teleport(&mut s, WALLS[1].trigger_x - 40.0, 200.0);
    for _ in 0..20 {
        tick(&mut s, &IDLE);
    }
    teleport(&mut s, WALLS[1].trigger_x + 1.0, 200.0);
    let (mut head, mut body) = (0, 0);
    for f in 1..=60 {
        tick(&mut s, &IDLE);
        let w = &game_ref(&s).en.walls[1];
        if head == 0 && wall::head(w, 1, (0.0, 0.0)).is_some() {
            head = f;
        }
        if body == 0 && wall::body(w, 1, (0.0, 0.0)).is_some() {
            body = f;
        }
    }
    assert!(head > 0 && (32..=33).contains(&(body - head)), "{head} {body}");
}

/// 233333: pasa los 1300 px en f5459, corre desde f5461 a 380 px/s y rompe Small_Platform_C (1) en f5520.
#[test]
fn cyclops_chases_breaks_platforms_and_launches_the_player() {
    let mut s = start(6);
    for _ in 0..20 {
        tick(&mut s, &IDLE);
    }
    teleport(&mut s, 20055.0, 700.0);
    let mut broke = 0;
    for f in 1..=66 {
        (s.x, s.y, s.y_norm) = (20055.0, 700.0, 0.0);
        tick(&mut s, &IDLE);
        if broke == 0 && game_ref(&s).en.broken != 0 {
            broke = f;
        }
    }
    assert!((61..=63).contains(&broke), "rompe en {broke}");
    let c = &game_ref(&s).en.cyclops;
    assert!(near(c.x, CYCLOPS.x + 380.0 * DT * 64.0, 0.1), "x={}", c.x);
    // el que estaba encima sale lanzado desde y = 10 sin perder vida
    let k = FIRST_GIANT + 5;
    assert!(game_ref(&s).col_enabled(k as i16));
    let plat = COLLIDERS[k];
    (s.x, s.y, s.grounded) = (plat.cx, plat.cy + plat.hh, true);
    let g = game(&mut s);
    g.parent = k as i16;
    g.en.cyclops.x = plat.cx - 200.0;
    super::enemies::update(&mut s, DT);
    assert!(!game_ref(&s).col_enabled(k as i16) && !s.grounded);
    assert!(s.y == 10.0 && s.y_norm == -1.5 && s.hp == 3);
}

#[test]
fn cyclops_ends_the_chase_and_frees_the_camera() {
    let mut s = start(6);
    for _ in 0..20 {
        tick(&mut s, &IDLE);
    }
    teleport(&mut s, 33800.0, 140.0);
    {
        let g = game(&mut s);
        g.en.cyclops.phase = cyclops::P_CHASE;
        g.en.cyclops.x = CYCLOPS.end_x - 20.0;
        g.cam.scrolling = true;
    }
    for _ in 0..200 {
        tick(&mut s, &IDLE);
    }
    let g = game_ref(&s);
    assert_eq!(g.en.cyclops.phase, cyclops::P_GONE);
    assert!(!g.cam.locked && !g.cam.scrolling && g.cam.offset == 0);
}

#[test]
fn coins_pacifist_rank_and_exit() {
    let mut s = start(8);
    super::set_saved_coins(&mut s, 0b1);
    teleport(&mut s, 3730.0, 60.0);
    tick(&mut s, &IDLE);
    assert_eq!(super::coins(&s), (0b1, 0));
    teleport(&mut s, 14350.0, 560.0);
    tick(&mut s, &IDLE);
    assert_eq!(super::coins(&s), (0b1001, 0b1000));
    assert!(super::is_pacifist(&s) && super::exit_elapsed(&s) < 0.0);
    // matar quita el rango P
    for _ in 0..120 {
        tick(&mut s, &IDLE);
    }
    let b = game_ref(&s).en.miners[2].bounds();
    assert!(super::enemies::circle_hits(&mut s, b.0, b.1, 10.0));
    super::enemies::apply_damage(&mut s, miner::HP - 1.0);
    assert!(super::is_pacifist(&s));
    super::enemies::apply_damage(&mut s, 1.0);
    assert!(!super::is_pacifist(&s) && !game_ref(&s).en.miners[2].alive());
    // salida: camina solo 200 px y gana
    teleport(&mut s, EXIT_X - 20.0, 140.0);
    let right = InputState { move_x: 1, ..IDLE };
    let mut n = 0;
    while super::exit_state(&s) != EXIT_DONE && n < 200 {
        tick(&mut s, &right);
        n += 1;
    }
    assert!(s.level_won && super::exit_elapsed(&s) > 0.0, "n={n}");
}

#[test]
fn pink_fireball_and_wall_face_can_be_parried() {
    let mut s = start(8);
    teleport(&mut s, 10050.0, 400.0);
    game(&mut s).en.fires[0] = dragon::Fire { x: 10050.0, y: 460.0, active: true, pink: true, ..Default::default() };
    s.parry_timer = 0.2;
    s.parry_ready = false;
    let meter = s.super_meter;
    assert!(super::enemies::try_parry(&mut s, 460.0));
    assert!(s.super_meter > meter && !game_ref(&s).en.fires[0].active);
    // la cara es un ParrySwitch: rebote sin cartas y 0.4 s sin collider
    game(&mut s).en.walls[1].on = true;
    s.x = WALLS[1].head.0 - 100.0;
    s.hitstop_timer = 0.0;
    s.parry_timer = 0.2;
    s.parry_ready = false;
    let meter = s.super_meter;
    assert!(super::enemies::try_parry(&mut s, WALLS[1].head.1 - 130.0));
    assert_eq!(s.super_meter, meter);
    assert!(wall::head(&game_ref(&s).en.walls[1], 1, (0.0, 0.0)).is_none());
}

#[test]
fn views_only_answer_for_this_level() {
    let mut s = start(8);
    for _ in 0..90 {
        tick(&mut s, &IDLE);
    }
    let mut v = Box::new(core::mem::MaybeUninit::<MountainView>::zeroed());
    let mut e = Box::new(core::mem::MaybeUninit::<MountainEnemyView>::zeroed());
    let mut shapes = [[0.0f32; 6]; 64];
    assert_eq!(mountain_view(&*s, v.as_mut_ptr()), 1);
    assert_eq!(mountain_enemy_view(&*s, e.as_mut_ptr()), 1);
    let (v, e) = unsafe { (v.assume_init_mut(), e.assume_init_mut()) };
    assert_eq!((v.coin_count, v.giant_gone), (5, [0, 0]));
    assert!(e.items[..e.count as usize].iter().any(|i| i.kind == MK_MINER));
    assert_eq!(e.items[..e.count as usize].iter().filter(|i| i.kind == MK_FLAMER).count(), FLAMERS.len());
    assert!(mountain_debug_shapes(&*s, shapes.as_mut_ptr(), 64) > 5);
    s.level_id = LEVEL_TREE;
    assert_eq!(mountain_view(&*s, v), 0);
    assert_eq!(mountain_enemy_view(&*s, e), 0);
    assert_eq!(mountain_debug_shapes(&*s, shapes.as_mut_ptr(), 64), 0);
}
