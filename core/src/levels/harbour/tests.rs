//! Pruebas de Perilous Piers con los valores medidos en las trazas de Steam platforming_level_3_1 (234421, 234501, 234637
//! y 234727). No abren archivos: cada numero cita la traza y la fila de donde salio.
use super::enemies::data::*;
use super::enemies::{SFX_LOBSTER_BLAST, SFX_OCTOPUS_SHOOT, barnacle, lobster_anim, rides, shots, swimmers::*};
use super::game::{EXIT_DONE, EXIT_WALKING, ForestGame, game, game_ref, player_center};
use super::*;

const DT: f32 = 1.0 / 60.0;

fn idle() -> InputState {
    unsafe { core::mem::zeroed() }
}

fn walk(dir: i8) -> InputState {
    InputState { move_x: dir, ..idle() }
}

/// Nivel recien cargado, al empezar a jugar (fila 0 de las trazas).
fn fresh() -> Box<GameState> {
    let mut s = Box::new(unsafe { core::mem::zeroed::<GameState>() });
    crate::game_init_harbour(&mut *s, 7);
    while s.intro_state != INTRO_STATE_FIGHT {
        crate::game_update(&mut *s, &idle(), DT);
    }
    s
}

/// Un cuadro sin que los enemigos toquen a Cuphead.
fn step(s: &mut GameState, inp: &InputState) {
    s.invuln_timer = 1.0;
    crate::game_update(s, inp, DT);
}

/// Pone a Cuphead en el aire en (x, y) con la camara encima.
fn place(s: &mut GameState, x: f32, y: f32) {
    (s.x, s.y, s.grounded, s.y_norm) = (x, y, false, 0.0);
    let g = game(s);
    let c = camera::closest_point((x, y), (x, y), true, false);
    (g.cam.x, g.cam.y, g.cam.pit_cam_y) = (c.0, c.1, c.1);
    (g.parent, g.local_par) = (-1, -1);
    let r = motor::raycasts(game_ref(s), x, y);
    game(s).rays = r;
}

/// Parry a la gema (o boya) en `b`.
fn parry_at(s: &mut GameState, x: f32, y: f32) -> bool {
    (s.x, s.y, s.grounded) = (x, y - 57.0, false);
    s.parry_timer = 0.2;
    s.hit_stun_timer = 0.0;
    enemies::try_parry(s, y)
}

fn parry_gem(s: &mut GameState) -> bool {
    let b = game_ref(s).en.octopus.gem_box();
    b.is_some_and(|b| parry_at(s, b.0, b.1))
}

/// Mata lo que aparece al azar para que no interrumpa las pruebas del paseo.
fn quiet(g: &mut ForestGame) {
    g.en.krill = Default::default();
    g.en.fish = Default::default();
    g.en.stars = Default::default();
}

#[test]
fn starts_like_steam_row_0() {
    let s = fresh();
    // Las cuatro trazas: jugador en (-520, -48.9975) y camara en (-86, 145)
    assert!(s.grounded && (s.x, s.y) == (-520.0, -49.0));
    assert_eq!(camera_pos(&s), (-86.0, 145.0));
    let en = enemies_ref(&s);
    // 234421 y 234727, fila 0
    let crabs = [7370.0, 9070.0, 10335.0];
    let urchins = [4364.668, 4969.334, 6294.337, 8356.669, 10136.643, 12502.723, 18525.986];
    for (c, x) in en.crabs.iter().zip(crabs) {
        assert!((c.x - x).abs() < 0.05 && (c.y + 1052.04).abs() < 0.05, "{} {}", c.x, c.y);
    }
    for (u, x) in en.urchins.iter().zip(urchins) {
        assert!((u.x - x).abs() < 0.05, "{} {x}", u.x);
    }
    assert!((en.urchins[5].y + 919.749).abs() < 0.05);
}

/// 234727: Crab y Crab (2) chocan en la fila 197, dan la vuelta 24 cuadros y Crab gira en el borde del muelle en la 536.
#[test]
fn crabs_and_urchins_follow_steam() {
    let mut s = fresh();
    let mut x = vec![];
    let mut u = vec![];
    for _ in 0..700 {
        let en = enemies_ref(&s);
        x.push((en.crabs[0].x, en.crabs[1].x));
        u.push(en.urchins[0].x);
        step(&mut s, &idle());
    }
    let near = |a: f32, b: f32| assert!((a - b).abs() < 0.05, "{a} {b}");
    for (row, crab) in [(197, 8355.0), (221, 8355.0), (222, 8350.0), (536, 6785.0), (560, 6785.0), (561, 6790.0)] {
        near(x[row].0, crab);
    }
    for (row, crab) in [(71, 9425.0), (95, 9425.0), (96, 9420.0), (197, 8915.0), (222, 8920.0)] {
        near(x[row].1, crab);
    }
    for (row, urchin) in [(53, 3931.332), (71, 3931.332), (72, 3939.665), (146, 4548.005), (165, 4539.672)] {
        near(u[row], urchin);
    }
}

/// 234727 filas 0, 73, 80 y 95: la LevelPlatform del cangrejo sigue las curvas de sus clips.
#[test]
fn crab_platform_follows_its_clips() {
    let mut s = fresh();
    let mut p = vec![];
    for _ in 0..100 {
        step(&mut s, &idle());
        let m = game_ref(&s).movers[5];
        p.push((m.x, m.y));
    }
    for (row, x, y) in
        [(0, 9063.68, -983.268), (73, 9425.948, -976.948), (80, 9440.588, -976.948), (95, 9397.35, -971.418)]
    {
        assert!((p[row].0 - x).abs() < 0.2 && (p[row].1 - y).abs() < 0.05, "fila {row}: {:?}", p[row]);
    }
}

#[test]
fn barnacle_spreads_three_shots_in_range() {
    let mut s = fresh();
    place(&mut s, 1500.0, -49.0);
    let mut volley = vec![];
    for _ in 0..200 {
        step(&mut s, &idle());
        volley = enemies_ref(&s).shots.iter().filter(|b| b.active).map(|b| (b.kind, b.rot, b.x, b.y)).collect();
        if !volley.is_empty() {
            break;
        }
    }
    assert_eq!(
        volley.iter().map(|v| (v.0, v.1)).collect::<Vec<_>>(),
        [90.0, 120.0, 60.0].map(|r| (shots::SHOT_BARNACLE, r))
    );
    // ProjectileRoot: 20.4 px sobre el percebe
    assert!(volley.iter().all(|v| (v.2, v.3) == (1822.0, 67.4)));
    // 35 de vida: nueve balas de 4 (filas H de las cuatro trazas)
    for n in 1..=9 {
        assert!(enemies::circle_hits(&mut s, 1822.0, 10.0, 5.0) && enemies::target_damageable(&s));
        enemies::apply_damage(&mut s, 4.0);
        assert_eq!(enemies_ref(&s).barnacles[0].alive, n < 9);
        assert_eq!(is_pacifist(&s), n < 9);
    }
}

/// Peces: 5.833 px por cuadro y vaiven de 181.82 px (234727, seis peces). Krill: quieto 0.75 s y luego 1500-1600 px/s.
#[test]
fn swimmers_move_like_steam() {
    let mut s = fresh();
    place(&mut s, 490.0, -49.0);
    let mut fish = vec![];
    let mut seen = None;
    for _ in 0..240 {
        step(&mut s, &idle());
        let en = enemies_ref(&s);
        if seen.is_none() {
            seen = en.fish.iter().position(|f| f.active);
        }
        if let Some(f) = seen.map(|i| en.fish[i]).filter(|f| f.active) {
            fish.push((f.x, f.y));
        }
    }
    assert!(((fish[60].0 - fish[0].0).abs() / 60.0 - 5.8333).abs() < 0.001);
    let ys = fish.iter().take(120).map(|f| f.1);
    let span = ys.clone().fold(f32::MIN, f32::max) - ys.fold(f32::MAX, f32::min);
    assert!((span - 181.82).abs() < 0.5, "{span}");

    place(&mut s, 23150.0, -900.0);
    let mut krill = vec![];
    for _ in 0..90 {
        s.y = -900.0;
        s.y_norm = 0.0;
        step(&mut s, &idle());
        let k = enemies_ref(&s).krill[0];
        if k.active {
            krill.push((k.x, k.y));
        }
    }
    let still = krill.iter().take_while(|k| **k == krill[0]).count();
    assert!((45..=48).contains(&still), "{still}");
    let v = (krill[still].1 - krill[still - 1].1) * 60.0;
    assert!((1499.0..=1601.0).contains(&v), "{v}");
    let gravity = (krill[still + 1].1 - 2.0 * krill[still].1 + krill[still - 1].1) * 3600.0;
    assert!((gravity + 1600.0).abs() < 10.0, "{gravity}");
}

/// Las estrellas suben en ochos de 140 px de ancho (234727: x 11612.06-11752.06) hasta 200 px sobre la pantalla.
#[test]
fn starfish_draw_eights() {
    let mut s = fresh();
    place(&mut s, 13400.0, -700.0);
    let g = game(&mut s);
    let mut star = Star::default();
    let mut xs = (f32::MAX, f32::MIN);
    for _ in 0..600 {
        g.en.star_sp[2].step(&STAR_SPAWNERS[2], &mut g.en.stars, &g.terrain.cam, &mut g.en.rng, DT);
        g.en.stars.iter_mut().for_each(|s| s.step(&g.terrain.cam, DT));
        if g.en.stars[0].active {
            star = g.en.stars[0];
            xs = (xs.0.min(star.x), xs.1.max(star.x));
        }
    }
    assert!((xs.1 - xs.0 - 140.0).abs() < 0.5, "{xs:?}");
    assert!(star.t > 5.0);
}

/// 234727: el parry de la gema arranca el autoscroll a 200 px/s, la bala rompe el primer iceberg 40 filas despues, el
/// pulpo se engancha 300 px por detras de la camara y se despide en x 29288.
#[test]
fn octopus_ride_reaches_the_end() {
    let mut s = fresh();
    place(&mut s, 22793.0, -989.0);
    step(&mut s, &idle()); // UpdatePath con la camara ya en su sitio
    assert!(parry_gem(&mut s));
    assert_eq!((s.super_meter, s.parries_count), (0.0, 0), "ParrySwitch no da cartas");
    let x0 = camera_pos(&s).0;
    let (mut frames, mut broken, mut clam_shots, mut attached) = (0, 0u32, 0, None);
    let mut last_life = f32::MAX;
    while game_ref(&s).en.octopus.phase != rides::O_END {
        frames += 1;
        assert!(frames < 2400);
        quiet(game(&mut s));
        let en = enemies_ref(&s);
        let (hx, hy) = (en.octopus.x + rides::HEAD.0, en.octopus.y + rides::HEAD.1);
        // Cuphead se queda sobre la cabeza y repite el parry cuando la gema vuelve y hay un iceberg delante
        if s.hitstop_timer <= 0.0 && en.octopus.gem && ICEBERGS.iter().any(|i| (0.0..900.0).contains(&(i.x - hx))) {
            assert!(parry_gem(&mut s));
            assert!(enemies_ref(&s).sfx & SFX_OCTOPUS_SHOOT != 0);
        }
        s.x = hx - 60.0;
        s.y = hy + 160.0;
        s.y_norm = 0.0;
        step(&mut s, &idle());
        let en = enemies_ref(&s);
        if en.icebergs.count_ones() > broken {
            broken += 1;
            assert_eq!(en.octopus.tuck, 0, "lo rompe la bala, no el pulpo");
        }
        if attached.is_none() && en.octopus.phase == rides::O_RIDE {
            attached = Some(camera_pos(&s).0 - OCTOPUS.0);
        }
        for b in en.shots.iter().filter(|b| b.active && b.kind == shots::SHOT_CLAM && b.life < DT * 0.5) {
            clam_shots += (b.life != last_life) as u32;
            last_life = b.life;
        }
    }
    assert_eq!(broken, 4);
    assert!((300.0..304.0).contains(&attached.unwrap()));
    assert!(clam_shots >= 1);
    let speed = (camera_pos(&s).0 - x0) / (frames as f32 * DT);
    assert!((150.0..=300.0).contains(&speed), "{speed}");
    // end_octopus_cr: 1000 px a 100 px/s y OffsetCamera(false)
    assert!(game_ref(&s).cam.offset && !game_ref(&s).cam.auto);
    for _ in 0..620 {
        place(&mut s, 30000.0, -800.0);
        step(&mut s, &idle());
    }
    assert_eq!(enemies_ref(&s).octopus.phase, rides::O_GONE);
    assert!(!game_ref(&s).cam.offset);
}

#[test]
fn iceberg_tucks_the_octopus_and_shots_speed_it_up() {
    let mut s = fresh();
    place(&mut s, 22793.0, -989.0);
    step(&mut s, &idle());
    assert!(parry_gem(&mut s));
    let y0 = OCTOPUS.1;
    let (mut low, mut fast) = (y0, 0.0f32);
    let mut struck = 0;
    for _ in 0..700 {
        quiet(game(&mut s));
        let en = &mut game(&mut s).en;
        en.octo_shot.active = false;
        en.octopus.on_player_shot();
        s.x = camera_pos(&s).0;
        s.y = -800.0;
        s.y_norm = 0.0;
        step(&mut s, &idle());
        low = low.min(enemies_ref(&s).octopus.y);
        fast = fast.max(game_ref(&s).cam.auto_mult);
        let mut v = unsafe { core::mem::zeroed::<view::HarbourView>() };
        view::harbour_view(&*s, &mut v);
        struck += (v.ride & view::RIDE_STRUCK != 0) as u32;
    }
    assert!(struck > 0);
    let g = game_ref(&s);
    assert!(g.en.icebergs & 1 != 0);
    assert!(low < y0 - 480.0 && g.en.octopus.tuck == 0, "{low}");
    assert!((fast - 1.5).abs() < 0.01, "speedupMultiplier");
}

/// 234727: la langosta sale en x 13047.9 dos filas despues de que Cuphead pase onTrigger, avisa a 250 px del borde y
/// dispara; 80 de dano la hunden y vuelve tras 1 + 1.5 + 5 s con la vida llena.
#[test]
fn lobster_crosses_warns_and_returns() {
    let mut s = fresh();
    place(&mut s, LOBSTER_ON_X + 8.0, -500.0);
    let mut warned = 0.0;
    let mut shot = false;
    for i in 0..260 {
        s.y = -500.0;
        s.y_norm = 0.0;
        step(&mut s, &idle());
        let l = enemies_ref(&s).lobster;
        if i == 1 {
            assert!(!l.right && l.y == -1060.0 && l.x > camera_pos(&s).0 + camera::HALF_W + 330.0);
        }
        if l.anim.state == lobster_anim::S_WARNING_START {
            warned = l.x - (camera_pos(&s).0 - camera::HALF_W);
        }
        shot |= enemies_ref(&s).shots.iter().any(|b| b.active && b.kind == shots::SHOT_LOBSTER);
    }
    assert!((235.0..=251.0).contains(&warned), "{warned}");
    assert!(shot);
    let mut frames = 0;
    // A media pasada, ya fuera del agua
    while enemies_ref(&s).lobster.anim.state != lobster_anim::S_IDLE || enemies_ref(&s).lobster.x < 11600.0 {
        frames += 1;
        assert!(frames < 400);
        s.y = -500.0;
        s.y_norm = 0.0;
        step(&mut s, &idle());
    }
    assert!(!game(&mut s).en.lobster.damage(79.0).0);
    assert!(game(&mut s).en.lobster.damage(4.0).0);
    let mut away = 0;
    let mut blasts = 0;
    while enemies_ref(&s).lobster.hp < 80.0 {
        away += 1;
        s.y = -500.0;
        s.y_norm = 0.0;
        step(&mut s, &idle());
        blasts += (enemies_ref(&s).sfx & SFX_LOBSTER_BLAST != 0) as u32;
        assert!(away < 600);
    }
    assert!((3..=5).contains(&blasts), "una explosion cada 0.3 s: {blasts}");
    assert!((448..=456).contains(&away), "{away}");
}

#[test]
fn buoy_and_pink_parries() {
    let mut s = fresh();
    let l = enemies::rides::buoy_box(0, enemies_ref(&s).clock);
    assert!(parry_at(&mut s, l.0, l.1));
    assert_eq!(s.super_meter, 0.0);
    assert!(!parry_at(&mut s, l.0, l.1), "StartParryCooldown");
    let mut krill = Krill::default();
    (krill.active, krill.x, krill.y) = (true, 500.0, 300.0);
    game(&mut s).en.krill[0] = krill;
    assert!(parry_at(&mut s, 500.0, 300.0));
    assert!(s.super_meter > 0.0 && is_pacifist(&s), "un parry no rompe el rango pacifista");
    krill.color = 1;
    game(&mut s).en.krill[0] = krill;
    assert!(!parry_at(&mut s, 500.0, 300.0));
}

/// 234727 filas 3086-3386: los tentaculos bajan 1.667 px por cuadro desde el segundo tras pisarlos y se sueltan a los 5 s.
#[test]
fn tentacle_sinks_and_drops_the_player() {
    let mut s = fresh();
    place(&mut s, 19788.0, -1000.0);
    let mut steps = 0;
    while !s.grounded {
        step(&mut s, &idle());
        steps += 1;
        assert!(steps < 120);
    }
    step(&mut s, &idle());
    let y0 = s.y;
    for _ in 0..60 {
        step(&mut s, &idle());
    }
    assert!((y0 - s.y - 100.0).abs() < 2.0, "{}", y0 - s.y);
    for _ in 0..245 {
        step(&mut s, &idle());
    }
    assert!(enemies_ref(&s).tentacles[0].gone && game_ref(&s).parent == -1 && !s.grounded);
}

#[test]
fn coins_exit_and_level_end() {
    let mut s = fresh();
    set_saved_coins(&mut s, 0b10);
    place(&mut s, 4325.0, 180.0);
    step(&mut s, &idle());
    assert_eq!((game_ref(&s).coins, game_ref(&s).coin_events), (0b11, 1));
    assert_eq!(exit_elapsed(&s), -1.0);
    place(&mut s, 30050.0, -1180.0);
    let mut frames = 0;
    while game_ref(&s).exit_state != EXIT_DONE {
        step(&mut s, &walk(1));
        frames += 1;
        assert!(frames < 200, "x {}", s.x);
        if game_ref(&s).exit_state == EXIT_WALKING {
            // 234727 fila 5652: OnLevelEnd mata a todos
            let en = enemies_ref(&s);
            assert!(en.level_ended && en.barnacles.iter().all(|b| !b.alive) && en.crabs.iter().all(|c| !c.alive));
        }
    }
    assert!(is_pacifist(&s) && s.level_won && exit_elapsed(&s) > 0.0);
}

#[test]
fn views_only_answer_for_this_level() {
    let mut s = fresh();
    let mut v = unsafe { core::mem::zeroed::<view::HarbourView>() };
    let mut e = Box::new(unsafe { core::mem::zeroed::<view::HarbourEnemyView>() });
    let mut shapes = [[0.0f32; 6]; 256];
    assert_eq!(view::harbour_view(&*s, &mut v), 1);
    assert_eq!((v.cam_x, v.cam_y, v.coin_count), (-86.0, 145.0, 5));
    assert_eq!(view::harbour_enemy_view(&*s, &mut *e), 1);
    // 4 icebergs, 3 boyas, 4 tentaculos, pulpo, 5 percebes, 7 erizos y 3 cangrejos
    assert_eq!(e.count, 27);
    assert!(view::harbour_debug_shapes(&*s, shapes.as_mut_ptr(), 256) > 3);
    s.level_id = LEVEL_TREE;
    assert_eq!(view::harbour_view(&*s, &mut v), 0);
    assert_eq!(view::harbour_enemy_view(&*s, &mut *e), 0);
    assert_eq!(view::harbour_debug_shapes(&*s, shapes.as_mut_ptr(), 256), 0);
}

#[test]
fn state_fits_the_shared_buffer() {
    assert!(core::mem::size_of::<ForestGame>() <= 4224 && core::mem::align_of::<ForestGame>() <= 8);
    assert_eq!(barnacle::HP, 35.0);
    let s = fresh();
    assert_eq!(player_center(&s).0, s.x);
}
