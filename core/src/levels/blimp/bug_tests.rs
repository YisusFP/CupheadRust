//! Pruebas de la auditoria de jugabilidad de Hilda Berg (8 bugs contra el C# original).
use super::consts::*;
use super::game::*;
use super::objects::*;
use super::state::BlimpGame;
use crate::types::{Bullet, GameState, INTRO_STATE_FIGHT};

const DT: f32 = 1.0 / 60.0;

#[test]
fn knockout_pauses_then_restores_flight_without_weapons() {
    let mut st = fresh();
    st.level_won = true;
    st.win_timer = 0.0;
    let input = crate::types::InputState {
        move_x: 1, move_y: 0, shoot_held: true, jump_pressed: false, jump_held: false,
        dash_pressed: false, dash_held: false, ex_pressed: false, lock_held: false,
    };
    let x = game_ref(&st).plane.motor.x;
    crate::game_update(&mut st, &input, DT);
    assert_eq!(game_ref(&st).plane.motor.x, x);
    st.win_timer = crate::types::WIN_KO_LEN;
    crate::game_update(&mut st, &input, DT);
    assert!(game_ref(&st).plane.motor.x > x);
    assert!(!st.is_shooting);
}

#[test]
fn boss_sounds_last_one_update_even_while_paused() {
    let input: crate::types::InputState = unsafe { core::mem::zeroed() };
    let mut st = fresh();
    for _ in 0..400 {
        crate::game_update(&mut st, &input, DT);
    }
    game(&mut st).hp = 0.0;
    let mut heard = [0u32; 32];
    for _ in 0..90 {
        crate::game_update(&mut st, &input, DT);
        let sfx = game_ref(&st).sfx;
        for (b, n) in heard.iter_mut().enumerate() {
            *n += (sfx >> b) & 1;
        }
    }
    assert!(st.level_won);
    assert_eq!(heard[SFX_KNOCKOUT.trailing_zeros() as usize], 1);
    assert!(heard.iter().all(|&n| n <= 2), "{heard:?}");
    // Pausa del parry: el aviso del cuadro anterior no se repite.
    let mut st = fresh();
    crate::game_update(&mut st, &input, DT);
    game(&mut st).sfx = 1;
    st.hitstop_timer = 0.1;
    crate::game_update(&mut st, &input, DT);
    assert_eq!(game_ref(&st).sfx, 0);
}

fn fresh() -> GameState {
    let mut state = core::mem::MaybeUninit::<GameState>::uninit();
    crate::game_init_blimp(state.as_mut_ptr(), 0x1234_5678);
    let mut state = unsafe { state.assume_init() };
    state.intro_state = INTRO_STATE_FIGHT;
    state
}

/// Centro de la caja del avion (donde colocar peligros que lo toquen).
fn plane_center(g: &BlimpGame) -> (f32, f32) {
    let (x, y, _, _) = super::hits::plane_box(g);
    (x, y)
}

fn shot_at(g: &mut BlimpGame, kind: u8, parry: bool) -> usize {
    let (x, y) = plane_center(g);
    // La bala de canonero tiene el collider desplazado (ENEMY_BULLET_OFF): con vx < 0 queda girado 180.
    let (x, y) = if kind == 0 { (x + ENEMY_BULLET_OFF.0, y + ENEMY_BULLET_OFF.1) } else { (x, y) };
    g.shots[0] = Shot { x, y, vx: -500.0, vy: 0.0, t: 0.0, kind, variant: 0, parry, active: true, seen: false };
    0
}

fn star_at(g: &mut BlimpGame, kind: u8) {
    let (x, y) = plane_center(g);
    let ox = super::hits::star_off(kind, false);
    g.stars[0] = Star {
        x: x - ox,
        y,
        speed: 0.0,
        angle: 0.0,
        r: STAR_R[kind as usize],
        kind,
        flip: false,
        active: true,
        t: 0.0,
    };
}

fn arrow_at(g: &mut BlimpGame) {
    let (x, y) = plane_center(g);
    g.arrows[0] = Arrow { x, y, dx: -1.0, dy: 0.0, hp: 10.0, speed: 447.0, death_t: 4.0, active: true, ..Arrow::EMPTY };
}

// 1. Bala y estrella rosas sin parrear quitan 1 HP (BasicProjectile / FlyingBlimpLevelStars.OnCollisionPlayer).
#[test]
fn bug1_pink_bullet_and_pink_star_hurt_on_contact() {
    let mut st = fresh();
    shot_at(game(&mut st), 0, true);
    assert!(super::hits::hits_player(game_ref(&st)), "bala rosa toca al avion");
    combat(&mut st, DT);
    assert_eq!(st.hp, 2, "la bala rosa sin parry quita 1 HP");
    assert!(!game_ref(&st).shots[0].active, "SetTrigger(dead): la bala muere al tocar");

    let mut st = fresh();
    star_at(game(&mut st), 3);
    assert!(super::hits::hits_player(game_ref(&st)), "estrella rosa toca al avion");
    combat(&mut st, DT);
    assert_eq!(st.hp, 2, "la estrella rosa sin parry quita 1 HP");
    assert!(game_ref(&st).stars[0].active, "CollisionDeath.Player = 0: la estrella sigue");
}

// 2. Canonero B: FireSpreadshot (4 balas a 475 en 90 grados) y un solo FlipEnemy al volver.
#[test]
fn bug2_cannon_b_fires_spreadshot_and_turns_once() {
    let mut st = fresh();
    let g = game(&mut st);
    g.state_index = 0; // Main: numBullets 4, BSpeed 475, spreadAngle (0, 90)
    g.enemies[0] =
        Enemy { x: 300.0, y: 0.0, hp: 10.0, state: 2, anim: 2, anim_t: 0.28, variant: 1, active: true, ..Enemy::EMPTY };
    super::enemies::update(g, DT, -400.0, 0.0);
    let shots: Vec<_> = g.shots.iter().filter(|s| s.active).collect();
    assert_eq!(shots.len(), 4, "numBullets balas");
    let mut angles: Vec<f32> = shots.iter().map(|s| crate::math::atan2f(s.vy, s.vx).to_degrees()).collect();
    for s in &shots {
        let v = crate::math::sqrtf(s.vx * s.vx + s.vy * s.vy);
        assert!((v - 475.0).abs() < 0.1, "BSpeed, no ASpeed: {v}");
        assert!(!s.parry);
    }
    angles.iter_mut().for_each(|a| *a = if *a < 0.0 { *a + 360.0 } else { *a });
    angles.sort_by(|a, b| a.partial_cmp(b).unwrap());
    let want = [135.0, 165.0, 195.0, 225.0]; // 180 +- 45, +-15
    for (a, w) in angles.iter().zip(want) {
        assert!((a - w).abs() < 0.05, "angulos {angles:?}");
    }

    let g = game(&mut st);
    g.enemies[1] = Enemy { x: 300.0, y: 0.0, hp: 10.0, state: 3, anim: 1, anim_t: 0.0, active: true, ..Enemy::EMPTY };
    let mut flips = 0;
    let mut last = false;
    for _ in 0..60 {
        super::enemies::update(g, DT, -400.0, 0.0);
        if g.enemies[1].flip != last {
            flips += 1;
            last = g.enemies[1].flip;
        }
    }
    assert_eq!(flips, 1, "Enemy_Turn dispara FlipEnemy una sola vez");
    assert_eq!(g.enemies[1].anim, 0, "despues de Enemy_Turn queda Enemy_Idle");
}

// 3. "50-250" saca dos canoneros (Split('-')) y los buffers no truncan listas de 17-24 entradas.
#[test]
fn bug3_double_waves_and_long_strings() {
    let mut st = fresh();
    let g = game(&mut st);
    g.state_index = 4; // Generic 0.46: "50-250,450-150,..."
    g.spawner = Spawner { running: true, started: true, ..Spawner::EMPTY };
    super::enemies::update(g, DT, -400.0, 0.0);
    let mut ys: Vec<f32> = g.enemies.iter().filter(|e| e.active).map(|e| e.y).collect();
    ys.sort_by(|a, b| a.partial_cmp(b).unwrap());
    assert_eq!(ys, [110.0, 310.0], "360 - 250 y 360 - 50");

    let mut buf = [""; super::enemies::TOKENS];
    let n = super::enemies::split_row(super::props::STATES[0].stars.type_string[0], &mut buf, ',');
    assert_eq!(n, 17, "typeString de estrellas: 17 entradas");
    let n = super::enemies::split_row(super::props::STATES[1].enemy.type_string[0], &mut buf, ',');
    assert_eq!(n, 24, "typeString de canoneros en Taurus: 24 entradas");
}

// 4. El peashot atraviesa las estrellas (FlyingBlimpLevelStars no tiene DamageReceiver).
#[test]
fn bug4_peashot_passes_through_stars() {
    for kind in [0u8, 3] {
        let mut st = fresh();
        let g = game(&mut st);
        g.stars[0] = Star { x: -100.0, y: -250.0, r: STAR_R[kind as usize], kind, active: true, ..Star::EMPTY };
        let ox = super::hits::star_off(kind, false);
        assert!(!super::hits::circle_hits(g, -100.0 + ox, -250.0, 6.0), "circle_hits ignora estrellas");
        st.bullets[0] = Bullet { active: true, x: -100.0 + ox, y: -250.0, vx: 0.0, vy: 0.0 };
        game(&mut st).arsenal.pea[0] = crate::plane::projectiles::PeaMeta {
            start_x: -100.0,
            destroy_distance: 3000,
            shrunk: false,
            ..Default::default()
        };
        super::pweapons::update(&mut st, DT);
        assert!(st.bullets[0].active, "la bala sigue (kind {kind})");
        assert!(game_ref(&st).stars[0].active, "la estrella sigue (kind {kind})");
    }
}

// 5. El orbe de Geminis no daña por contacto (sin DamageDealer ni OnCollisionPlayer).
#[test]
fn bug5_gemini_sphere_has_no_contact_damage() {
    let mut st = fresh();
    let g = game(&mut st);
    let (x, y) = plane_center(g);
    g.gemini = Some(GeminiSphere {
        anim: crate::animctl::Animator::new(&super::anim_gemini_gen::TABLE),
        l1: crate::animctl::Animator::new(&super::anim_gemini_gen::TABLE_L1),
        x: x - GEMINI_SPHERE_OFF.0,
        y: y - GEMINI_SPHERE_OFF.1,
        rot: 0.0,
        dir: 1.0,
        pct: 0.0,
        t: 0.0,
        bullet_cd: 0.0,
        up: true,
        attacking: false,
        small_t: 0.0,
        leave: false,
    });
    assert!(!super::hits::hits_player(game_ref(&st)));
    combat(&mut st, DT);
    assert_eq!(st.hp, 3);
}

// 6. Flecha teledirigida: CollisionDeath.OnlyPlayer() la mata al tocar (aunque el avion sea invulnerable).
#[test]
fn bug6_homing_arrow_dies_on_player_contact() {
    let mut st = fresh();
    arrow_at(game(&mut st));
    combat(&mut st, DT);
    assert_eq!(st.hp, 2);
    assert!(game_ref(&st).arrows[0].hp <= 0.0, "Die() al tocar");
    assert!(!super::hits::hits_player(game_ref(&st)), "con el collider apagado ya no toca");

    // Segundo contacto durante la invulnerabilidad: no quita vida, pero la flecha y la bala igual mueren.
    arrow_at(game(&mut st));
    shot_at(game(&mut st), 0, false);
    combat(&mut st, DT);
    assert_eq!(st.hp, 2);
    assert!(game_ref(&st).arrows[0].hp <= 0.0);
    assert!(!game_ref(&st).shots[0].active);
}

// 7. Punteria a transform.position (canonero, tornado) y WaitForSeconds(1f) del director sin esperar Idle.
#[test]
fn bug7_aim_at_transform_and_director_timer() {
    let mut st = fresh();
    let (mx, my) = (game_ref(&st).plane.motor.x, game_ref(&st).plane.motor.y);
    let g = game(&mut st);
    g.enemies[0] =
        Enemy { x: 300.0, y: 150.0, hp: 10.0, state: 2, anim: 2, anim_t: 0.28, active: true, ..Enemy::EMPTY };
    g.tornado = Tornado { x: 200.0, y: -200.0, t: 0.0, active: true, moving: true };
    update(&mut st, DT);
    let g = game_ref(&st);
    let s = g.shots.iter().find(|s| s.active && s.kind == 0).expect("FireSingle");
    let want = crate::math::atan2f(my - 150.0, mx - 300.0).to_degrees() - 3.0;
    let got = crate::math::atan2f(s.vy, s.vx).to_degrees();
    assert!((got - want).abs() < 0.01, "angulo {got} vs {want}");
    let homing = props_tornado_homing();
    let vy = (my - -200.0) * homing;
    assert!((g.tornado.y - (-200.0 + vy * DT)).abs() < 0.001, "tornado persigue transform.position.y");

    let mut st = fresh();
    let g = game(&mut st);
    g.started = true;
    g.state_index = 2; // Generic: Tornado/Shoot
    g.timer = 1.0;
    g.lady.state = S_SHOOT;
    for _ in 0..61 {
        super::sim::pattern_director(g, DT);
    }
    assert!(g.timer <= 0.0, "el segundo corre aunque la jefa no este Idle");
    assert_eq!(g.lady.state, S_SHOOT, "pero el patron espera a Idle");
    g.lady.state = S_IDLE;
    super::sim::pattern_director(g, DT);
    assert!(g.lady.state == S_SHOOT || g.lady.state == S_TORNADO, "arranca en cuanto esta Idle");
}

fn props_tornado_homing() -> f32 {
    super::props::STATES[0].tornado.homing_speed
}

// 8. La cola de beam_end que sigue dañando tambien se dibuja (BlimpView sin cambiar de tamaño), y el
// clip beam_end se ve entero (UFO_BEAM_END_LEN) aunque el collider se apague a UFO_BEAM_END_TIME.
#[test]
fn bug8_ufo_beam_tail_is_visible_while_it_hurts() {
    let mut st = fresh();
    let g = game(&mut st);
    let (x, _) = plane_center(g);
    g.ufos[0] = Ufo { x, y: 300.0, beam_clock: 0.0, counted: true, kind: 0, state: 2, active: true, ..Ufo::EMPTY };
    assert!(super::hits::hits_player(game_ref(&st)), "la cola del rayo daña");
    let view = |st: &GameState| {
        let mut v = core::mem::MaybeUninit::<super::view::BlimpView>::uninit();
        assert_eq!(super::view::blimp_view(st, v.as_mut_ptr()), 1);
        unsafe { v.assume_init() }.ufos[0]
    };
    let u = view(&st);
    assert_eq!(u.flag & 2, 2, "bit 2: collider del rayo encendido");
    assert_eq!(u.flag & 4, 4, "bit 4: clip beam_end");
    // Se apaga el collider pero el clip sigue.
    game(&mut st).ufos[0].beam_clock = UFO_BEAM_END_TIME + 0.01;
    assert!(!super::hits::hits_player(game_ref(&st)));
    let u = view(&st);
    assert!(u.flag & 2 == 0 && u.flag & 4 == 4 && u.anim > 5);
    // Fin del clip: ya no se dibuja.
    game(&mut st).ufos[0].beam_clock = UFO_BEAM_END_LEN;
    let u = view(&st);
    assert!(u.age <= 0.0 && u.flag & 6 == 0);
    assert_eq!(core::mem::size_of::<super::view::BlimpView>(), 1528, "layout FFI (psfx y ploops al final)");
}
