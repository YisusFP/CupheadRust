//! Escena, motor compartido, trampolin, plataformas, monedas, salida e interfaz C.
use super::super::enemies::{self, data::*};
use super::super::scene_gen::{COINS, COLLIDERS, DUNK_COLS, EXIT_X, MOVERS, TRAMP_MOVER};
use super::super::view::*;
use super::*;
use crate::levels::LEVEL_WORDS;

/// Fila 0 de las tres trazas: en el suelo en y = -99.67.
#[test]
fn circus_spawns_on_ground() {
    let s = start(7);
    assert_eq!(s.level_id, LEVEL_CIRCUS);
    assert!(s.grounded && near(s.y, -99.67, 0.05), "y={}", s.y);
}

#[test]
fn circus_state_fits_level_data() {
    assert!(size_of::<ForestGame>() <= LEVEL_WORDS * 8, "{}", size_of::<ForestGame>());
    assert!(align_of::<ForestGame>() <= 8);
}

/// Steam: el rebote sube 27 px en el primer cuadro (y_norm -1.6) y devuelve parry y dash.
#[test]
fn circus_trampoline_launches_player() {
    let mut s = start(7);
    let x = MOVERS[TRAMP_MOVER].ox;
    camera_to(&mut s, x, 200.0);
    // debajo del jugador y quieta
    (game(&mut s).en.tramp.x, game(&mut s).en.tramp.vx) = (x, 0.0);
    let mut low = f32::MAX;
    let mut rise = 0.0;
    s.grounded = false;
    for _ in 0..90 {
        s.invuln_timer = 1.0;
        let y = s.y;
        s.air_dash_used = true;
        tick(&mut s);
        low = low.min(s.y);
        if game_ref(&s).en.sfx & enemies::SFX_TRAMPOLINE != 0 {
            assert!(!s.air_dash_used && !s.grounded);
            let y0 = s.y;
            tick(&mut s);
            rise = s.y - y0;
            break;
        }
        assert!(s.y <= y + 0.01);
    }
    assert!(near(rise, 27.0, 0.05), "rise={rise} low={low}");
    // suelo solido en y = 48; por encima de 61 la caja del jugador aun no toca
    assert!((48.0..=61.0).contains(&low), "low={low}");
}

/// Trampolin.cs: 650 px/s2 hasta 850 px/s, sin salir de los 2000 px a cada lado.
#[test]
fn circus_trampoline_chases_player() {
    let mut s = start(7);
    let ox = MOVERS[TRAMP_MOVER].ox;
    let mut prev = game_ref(&s).en.tramp;
    let mut top = 0.0f32;
    for _ in 0..400 {
        tick_at(&mut s, ox + 2500.0, 600.0);
        let t = game_ref(&s).en.tramp;
        assert!(t.vx - prev.vx <= 650.0 * DT + 0.01);
        top = top.max(t.vx);
        prev = t;
    }
    assert!(near(top, 850.0, 0.01), "{top}");
    assert!(near(prev.x, ox + 2000.0, 0.5) && prev.sleep, "{}", prev.x);
}

/// Las plataformas de pingpong_cr repiten 4 filas (3 cuadros sin moverse) en cada extremo; media vuelta son 106 filas.
#[test]
fn circus_platforms_follow_steam_cadence() {
    let mut s = start(7);
    let k = MOVERS.iter().position(|m| m.speed > 0.0 && m.delay == 0.0).unwrap();
    let (mut stops, mut still, mut last) = (Vec::new(), 0, game_ref(&s).movers[k]);
    for f in 0..460 {
        tick(&mut s);
        let m = game_ref(&s).movers[k];
        if (m.x, m.y) == (last.x, last.y) {
            still += 1;
        } else {
            if still > 0 {
                stops.push((f, still));
            }
            still = 0;
        }
        last = m;
    }
    assert!(stops.len() >= 3 && stops.iter().all(|s| s.1 == 3), "{stops:?}");
    assert!(stops.windows(2).all(|w| w[1].0 - w[0].0 == 106), "{stops:?}");
}

/// Pausa del parry: un tween a medias se congela y los cuadros quietos de un extremo se siguen gastando.
#[test]
fn circus_parry_pause_freezes_tweens() {
    let mut s = start(7);
    let before = game_ref(&s).en.bells[0].m;
    s.hitstop_timer = 11.0 * DT;
    for _ in 0..9 {
        tick(&mut s);
    }
    let m = game_ref(&s).en.bells[0].m;
    assert_eq!((before.y, before.t), (m.y, m.t));
}

/// Una tabla golpeada por el canon cae a los 0.1667 s y vuelve a ser suelo tras 1.1 + 0.25 s.
#[test]
fn circus_dunk_platform_drops_and_returns() {
    let mut s = start(7);
    camera_to(&mut s, DUNKS[0].0, 600.0);
    let en = &mut game(&mut s).en;
    enemies::shots::spawn(&mut en.shots, enemies::shots::K_CANNON, 0, false, DUNKS[0], (0.0, 0.0));
    let on = |s: &GameState| game_ref(s).col_enabled(DUNK_COLS[0]);
    let mut off = None;
    let mut back = None;
    for f in 0..120 {
        tick_at(&mut s, DUNKS[0].0, 600.0);
        // un solo golpe: la bala se va
        game(&mut s).en.shots.iter_mut().for_each(|q| q.free());
        if !on(&s) && off.is_none() {
            off = Some(f);
        }
        if on(&s) && off.is_some() && back.is_none() {
            back = Some(f);
        }
    }
    let (off, back) = (off.unwrap(), back.unwrap());
    assert_eq!(off, 10);
    // Steam: 81 a 83 filas apagada
    assert!((81..=83).contains(&(back - off)), "{off} {back}");
}

#[test]
fn circus_coins_are_collected_once() {
    let mut s = start(7);
    for (i, c) in COINS.iter().enumerate() {
        camera_to(&mut s, c.0, c.1);
        assert!(super::super::coins(&s).0 & 1 << i != 0, "moneda {i}");
    }
    assert_eq!(super::super::coins(&s).0, 0b1_1111);
    let mut s = start(7);
    circus_set_saved_coins(&mut *s, 0b10);
    camera_to(&mut s, COINS[1].0, COINS[1].1);
    assert_eq!(super::super::coins(&s), (0b10, 0));
}

/// PlatformingLevelExit: al pasar EXIT_X mueren los enemigos y el nivel termina sin perder el rango pacifista.
#[test]
fn circus_exit_ends_level_as_pacifist() {
    let mut s = start(7);
    camera_to(&mut s, 19814.0, 900.0); // StartHotdog
    let (x, y) = (EXIT_X - 200.0, 640.0);
    camera_to(&mut s, x, y);
    s.grounded = false;
    let right = InputState { move_x: 1, ..idle() };
    for _ in 0..900 {
        s.invuln_timer = 1.0;
        crate::game_update(&mut *s, &right, DT);
        if super::super::exit_state(&s) == super::super::EXIT_DONE {
            break;
        }
    }
    assert_eq!(super::super::exit_state(&s), super::super::EXIT_DONE, "x={} y={}", s.x, s.y);
    assert!(super::super::is_pacifist(&s) && game_ref(&s).en.level_ended);
    // el puesto de hot dogs se queda haciendo su muerte y la maquina repite la suya
    assert!(game_ref(&s).en.hotdog.anim >= 2 && game_ref(&s).en.arcade.anim == 2);
    assert!(game_ref(&s).en.shots.iter().all(|q| !q.active()));
}

/// Steam 220901 f6821: en Platform_Floating_A2 el medio alto de la caja es 58.33 en vez de 52.5.
#[test]
fn circus_platform_a2_stretches_player() {
    let mut s = start(7);
    let k = PRETZELS[3].0 as i32;
    let col = COLLIDERS.iter().position(|c| c.platform && c.mover as i32 == k).unwrap();
    game(&mut s).terrain.parent = col as _;
    let (_, sy) = super::super::parent_scale(&s);
    assert!(near(sy * 52.5, 58.333, 0.01), "{sy}");
}

/// 220752 f1652: una bala mata a un muneco a 934 px del centro; la pared de la camara no la para.
#[test]
fn circus_bullets_pass_camera_walls() {
    let mut s = start(7);
    camera_to(&mut s, 12000.0, 500.0);
    let c = super::super::camera_pos(&s);
    for x in [800.0, 860.0, 934.0] {
        assert!(!super::super::projectile_hits_solid(&s, c.0 + x, 500.0, 10.0), "{x}");
    }
}

#[test]
fn circus_views_match_state() {
    let mut s = start(7);
    let mut v: CircusView = unsafe { core::mem::zeroed() };
    let mut e = unsafe { Box::<CircusEnemyView>::new_zeroed().assume_init() };
    let mut shapes = [[0.0; 6]; 256];
    assert_eq!(circus_view(&*s, &mut v), 1);
    assert_eq!(circus_enemy_view(&*s, &mut *e), 1);
    assert_eq!((v.coin_count, v.exit_state), (5, 0));
    assert_eq!(v.mover_x[TRAMP_MOVER], game_ref(&s).en.tramp.x);
    let n = |k: u8| e.items[..e.count as usize].iter().filter(|i| i.kind == k).count();
    assert_eq!((n(CK_BELL), n(CK_RUNNER), n(CK_BALL), n(CK_PRETZEL), n(CK_POLE_BOT)), (3, 4, 4, 4, 20));
    assert_eq!((n(CK_CANNON), n(CK_ARCADE), n(CK_HOTDOG)), (1, 1, 1));
    // Steam: los Animator de la escena llevan 1.2469 s en la fila 0
    assert!(near(v.clock, 1.2469, 0.03), "{}", v.clock);
    assert!(circus_debug_shapes(&*s, shapes.as_mut_ptr(), 256) > 0);
    assert!(circus_debug_shapes(&*s, shapes.as_mut_ptr(), 2) == 2);
    s.level_id = LEVEL_TREE;
    assert_eq!(circus_view(&*s, &mut v), 0);
    assert_eq!(circus_enemy_view(core::ptr::null(), &mut *e), 0);
}
