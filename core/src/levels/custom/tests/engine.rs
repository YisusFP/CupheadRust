//! Las plataformas frente al motor real del jugador (`player::update_player`): bajar de una con abajo + salto, saltar
//! de una a otra, caminar fuera del borde y volver a subir desde abajo.
//!
//! Todavia no hay `LEVEL_CUSTOM`, asi que `hooks(level_id)` no devuelve nada y el motor no llama a los hooks del nivel.
//! `engine_frame` intercala las mismas llamadas que hacen `player/update.rs` y `update.rs` con un nivel cableado.
use super::*;
use crate::player::{land_player_pub, update_player};
use crate::types::GROUND_Y;

/// Plataforma que va de (`x0`, `y`) a (`x1`, `y`) en `secs` (0 = quieta en `x0`), sin hundimiento.
fn plat(x0: f32, x1: f32, y: f32, half_w: f32, secs: f32) -> PlatSpec {
    PlatSpec { x0, y0: y, x1, y1: y, half_w, secs, ..PlatSpec::NONE }
}

/// Nivel sin disparos ni jefe que estorbe, con esas plataformas.
fn level(plats: &[PlatSpec]) -> std::boxed::Box<GameState> {
    let mut spec = LevelSpec::new(SAMPLE_SPEC.arena, SAMPLE_SPEC.boss, &[], plats, 3);
    spec.boss.x = 600.0;
    let mut s = setup_with(&spec);
    s.hp = 3;
    s
}

pub(super) fn pad(move_x: i8, move_y: i8, jump_pressed: bool, jump_held: bool) -> InputState {
    InputState {
        move_x,
        jump_pressed,
        jump_held,
        dash_pressed: false,
        move_y,
        lock_held: false,
        shoot_held: false,
        ex_pressed: false,
        dash_held: false,
    }
}

const IDLE: fn() -> InputState = || pad(0, 0, false, false);

/// Un cuadro del juego con el nivel cableado:
/// 1. `platforms_before_player` (`player/update.rs:86`);
/// 2. abajo + salto sobre una plataforma: lo que hace el motor con `drop_plat` (`update.rs:200-208`, hoy solo flor);
/// 3. `update_player` real;
/// 4. si cae, otra vez `platforms_before_player` y aterriza si `y < ground_y + 20` (`update.rs:299-312`);
/// 5. `step` del nivel (`after_player`, plataformas, jefe).
pub(super) fn engine_frame(s: &mut GameState, inp: &InputState) {
    platforms_before_player(s);
    let mut inp = *inp;
    if inp.move_y < 0 && inp.jump_pressed && can_drop_through(s) {
        s.grounded = false;
        s.jump_holding = false;
        s.jump_timer = 0.0;
        s.y_norm = 0.0;
        s.parry_ready = true;
        s.ground_y = GROUND_Y;
        drop_through(s);
        inp.jump_pressed = false; // el motor consume el salto
    }
    update_player(s, &inp, DT);
    if !s.grounded && s.y_norm > 0.0 {
        platforms_before_player(s);
        if s.y < s.ground_y + 20.0 {
            land_player_pub(s);
        }
    }
    step(s, DT);
    // invariante: parado sobre una tapa (no sobre el suelo) siempre hay plataforma anotada
    let g = game_ref(s);
    if s.grounded && s.ground_y > GROUND_Y + 0.1 {
        assert!(g.rider.ride >= 0, "parado en el aire: y={} ground_y={} x={}", s.y, s.ground_y, s.x);
    }
}

fn frames(s: &mut GameState, n: usize, inp: InputState) {
    for _ in 0..n {
        engine_frame(s, &inp);
    }
}

/// Donde debe quedar un jugador que va montado sobre la plataforma `i` al final de un cuadro: `step` ya movio la
/// plataforma, pero el jugador la alcanza en el hook del cuadro siguiente (`carry_player`), un cuadro de retraso como
/// en flor y ranas. Devuelve (`dx` respecto del centro anterior de la plataforma, `y` de la tapa anterior).
fn rider_lag(s: &GameState, i: usize) -> (f32, f32) {
    let p = &game_ref(s).plats[i];
    (s.x - (p.x - p.delta().0), p.top_y() - p.delta().1)
}

/// Pone al jugador parado sobre la plataforma `i` (a `dx` de su centro) y deja que el nivel lo anote.
pub(super) fn stand_on(s: &mut GameState, i: usize, dx: f32) {
    let p = game_ref(s).plats[i];
    s.x = p.x + dx;
    s.y = p.top_y();
    s.ground_y = p.top_y();
    s.grounded = true;
    step(s, DT); // `after_player` anota la plataforma (como al aterrizar)
    assert_eq!(game_ref(s).rider.ride, i as i8);
}

/// Cuadros hasta que el jugador queda parado (maximo `max`); devuelve cuantos pasaron.
fn until_grounded(s: &mut GameState, max: usize, inp: InputState) -> usize {
    for n in 1..=max {
        engine_frame(s, &inp);
        if s.grounded {
            return n;
        }
    }
    panic!("sigue en el aire tras {max} cuadros: x={} y={}", s.x, s.y);
}

#[test]
fn down_plus_jump_drops_through_the_moving_platform_to_the_floor() {
    let mut s = level(&[plat(-100.0, 100.0, -150.0, 80.0, 4.0)]);
    assert!(!can_drop_through(&s), "en el suelo no hay de donde bajar");
    stand_on(&mut s, 0, 20.0);
    frames(&mut s, 30, IDLE());
    {
        // va montado: hereda el movimiento y sigue sobre la tapa
        let (dx, top) = rider_lag(&s, 0);
        assert_eq!(game_ref(&s).rider.ride, 0);
        assert!((dx - 20.0).abs() < 0.05 && (s.y, s.ground_y) == (top, top), "dx={dx} y={} top={top}", s.y);
    }
    assert!(can_drop_through(&s));
    // abajo + salto: cae atravesando la plataforma; no es un salto
    engine_frame(&mut s, &pad(0, -1, true, true));
    assert!(!s.grounded && game_ref(&s).rider.ignore == 0 && game_ref(&s).rider.ride == -1);
    assert!(s.y_norm > 0.0 && s.ground_y == GROUND_Y, "{} {}", s.y_norm, s.ground_y);
    let mut prev_y = s.y;
    let mut fell = 1;
    while !s.grounded {
        engine_frame(&mut s, &IDLE());
        assert!(s.grounded || s.y < prev_y, "no debe frenarse ni volver a subir: {prev_y} -> {}", s.y);
        prev_y = s.y;
        fell += 1;
        assert!(fell < 45, "se quedo pegado a la plataforma: y={} ground_y={}", s.y, s.ground_y);
    }
    assert_eq!((s.ground_y, game_ref(&s).rider.ride), (GROUND_Y, -1), "aterrizo en el suelo del nivel");
    engine_frame(&mut s, &IDLE());
    assert_eq!((s.y, game_ref(&s).rider.ignore), (GROUND_Y, -1), "ya en el suelo se olvida la plataforma");
    // en el suelo, abajo + salto es un salto normal: sube
    assert!(!can_drop_through(&s));
    frames(&mut s, 3, pad(0, -1, true, true));
    assert!(s.y > GROUND_Y + 10.0 && s.y_norm < 0.0, "y={}", s.y);
}

#[test]
fn the_dropped_platform_is_forgotten_once_the_player_leaves_its_reach() {
    let mut s = level(&[plat(0.0, 0.0, -150.0, 60.0, 0.0)]);
    stand_on(&mut s, 0, 80.0); // casi en el borde derecho (alcance 85.01)
    engine_frame(&mut s, &pad(0, -1, true, true));
    assert_eq!(game_ref(&s).rider.ignore, 0);
    // sigue hacia la derecha mientras cae: sale del alcance y deja de ignorarla antes de tocar el suelo
    let mut forgot_in_air = false;
    for _ in 0..40 {
        engine_frame(&mut s, &pad(1, 0, false, false));
        forgot_in_air |= !s.grounded && game_ref(&s).rider.ignore == -1;
        if s.grounded {
            break;
        }
    }
    assert!(forgot_in_air && s.grounded && s.ground_y == GROUND_Y);
}

/// Salta de `a` (quieta) a `b` apretando derecha y comprueba el aterrizaje y la herencia del movimiento de `b`.
fn jump_across(b: PlatSpec) {
    let mut s = level(&[plat(-150.0, -150.0, -150.0, 60.0, 0.0), b]);
    stand_on(&mut s, 0, 50.0);
    engine_frame(&mut s, &pad(1, 0, true, true));
    assert_eq!(game_ref(&s).rider.ride, -1, "en el aire no va montado en nadie");
    let mut f = 0;
    let n = loop {
        f += 1;
        engine_frame(&mut s, &pad(if f <= 28 { 1 } else { 0 }, 0, false, f < 20));
        if s.grounded {
            break f;
        }
        assert!(f < 80, "no aterrizo: x={} y={}", s.x, s.y);
    };
    let g = game_ref(&s);
    assert_eq!(g.rider.ride, 1, "aterrizo en la otra plataforma tras {n} cuadros (x={})", s.x);
    assert_eq!(s.ground_y, rider_lag(&s, 1).1, "la tapa donde aterrizo");
    // hereda lo que se mueve la nueva plataforma, sobre su tapa y sin soltarla
    let (off0, _) = rider_lag(&s, 1);
    let (bx0, by0) = (g.plats[1].x, g.plats[1].top_y());
    for _ in 0..40 {
        engine_frame(&mut s, &IDLE());
        let (off, top) = rider_lag(&s, 1);
        assert_eq!(game_ref(&s).rider.ride, 1);
        assert!((off - off0).abs() < 0.05 || s.y > top, "se desfaso de la plataforma: {off} vs {off0}");
        assert_eq!((s.y, s.ground_y), (top, top));
    }
    let g = game_ref(&s);
    assert!((g.plats[1].x - bx0).abs() > 10.0 || (g.plats[1].top_y() - by0).abs() > 10.0, "la plataforma se movio");
}

#[test]
fn jumping_to_another_moving_platform_lands_on_it_and_inherits_its_motion() {
    // mas alta que la primera y corriendo hacia la derecha a 60 px/s
    jump_across(plat(100.0, 400.0, -120.0, 60.0, 5.0));
    // y una que sube y baja a la misma altura
    jump_across(PlatSpec { x0: 100.0, y0: -200.0, x1: 100.0, y1: -90.0, ..plat(0.0, 0.0, 0.0, 60.0, 4.0) });
}

#[test]
fn walking_off_the_edge_falls_and_the_one_way_platform_can_be_climbed_from_below() {
    let mut s = level(&[plat(0.0, 0.0, -150.0, 60.0, 0.0)]);
    stand_on(&mut s, 0, 40.0);
    // camina a la derecha hasta el borde (alcance 60 + 25.01): al pasarlo deja de estar apoyado
    let mut left = false;
    for _ in 0..12 {
        engine_frame(&mut s, &pad(1, 0, false, false));
        if !s.grounded {
            left = true;
            break;
        }
    }
    assert!(left && s.x > 85.01 && s.x < 85.01 + 9.0, "x={}", s.x);
    assert_eq!((game_ref(&s).rider.ride, s.ground_y), (-1, GROUND_Y));
    assert!(s.jump_timer < 0.0, "ventana de coyote abierta");
    // cae hasta el suelo sin quedarse en el aire ni volver a la plataforma
    until_grounded(&mut s, 45, pad(1, 0, false, false));
    assert_eq!((s.ground_y, game_ref(&s).rider.ride), (GROUND_Y, -1));
    // vuelve por debajo de ella caminando en el suelo (grounded: no se apoya en la tapa de arriba)
    for _ in 0..30 {
        engine_frame(&mut s, &pad(-1, 0, false, false));
        assert!(s.grounded && s.ground_y == GROUND_Y && game_ref(&s).rider.ride == -1);
        if s.x < 40.0 {
            break;
        }
    }
    assert!(s.x < 40.0);
    // salta: atraviesa la plataforma subiendo (sin aterrizar mientras sube) y cae encima de ella
    engine_frame(&mut s, &pad(0, 0, true, true));
    let (mut apex, mut f) = (s.y, 0);
    while !s.grounded {
        f += 1;
        let rising = s.y_norm < 0.0;
        engine_frame(&mut s, &pad(0, 0, false, f < 20));
        apex = apex.max(s.y);
        assert!(!(rising && s.grounded), "no puede aterrizar subiendo (y={})", s.y);
        assert!(f < 80);
    }
    assert!(apex > -150.0 + 20.0, "paso por encima de la tapa: apex={apex}");
    assert_eq!((game_ref(&s).rider.ride, s.ground_y), (0, -150.0));
}

#[test]
fn walking_between_adjacent_platforms_at_the_same_height_never_drops_the_player() {
    let mut s = level(&[plat(-100.0, -100.0, -150.0, 60.0, 0.0), plat(60.0, 60.0, -150.0, 60.0, 0.0)]);
    stand_on(&mut s, 0, 0.0);
    let mut rides = std::vec::Vec::new();
    for _ in 0..25 {
        engine_frame(&mut s, &pad(1, 0, false, false));
        assert!(s.grounded && s.ground_y == -150.0, "x={}", s.x);
        rides.push(game_ref(&s).rider.ride);
    }
    // pasa de la 0 a la 1 una sola vez, sin soltar la tapa
    assert_eq!(rides.first(), Some(&0));
    assert_eq!(rides.last(), Some(&1));
    assert_eq!(rides.windows(2).filter(|w| w[0] != w[1]).count(), 1, "{rides:?}");
    assert!(s.x > 20.0, "cruzo a la segunda: x={}", s.x);
}

#[test]
fn leaving_an_edge_keeps_the_coyote_jump() {
    let mut s = level(&[plat(0.0, 0.0, -150.0, 60.0, 0.0)]);
    stand_on(&mut s, 0, 80.0);
    engine_frame(&mut s, &pad(1, 0, false, false)); // x = 88.2: ya sin apoyo
    assert!(!s.grounded && s.jump_timer < 0.0);
    engine_frame(&mut s, &pad(0, 0, true, true));
    assert!(s.y_norm < 0.0 && s.jump_holding, "salta en el aire dentro de la ventana de coyote");
}

#[test]
fn level_custom_ffi_loads_bytes_supports_difficulty_and_drops_through_in_game_update() {
    let mut s = std::boxed::Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    let s_ptr = s.as_mut_ptr();
    assert_eq!(crate::game_init_custom_bytes(s_ptr, core::ptr::null(), 0, 77), 0);
    let mut s = unsafe { s.assume_init() };
    assert_eq!(s.level_id, LEVEL_CUSTOM);

    let mut arena = ArenaSpec { min_x: 0.0, max_x: 0.0, ground_y: 0.0, ceiling_y: 0.0, hazard_floor: false };
    assert_eq!(crate::custom_arena(&*s, &mut arena), 1);
    assert_eq!(arena, SAMPLE_SPEC.arena);

    let mut v = core::mem::MaybeUninit::<CustomView>::zeroed();
    assert_eq!(crate::custom_view(&*s, v.as_mut_ptr()), 1);
    let v = unsafe { v.assume_init() };
    assert_eq!(v.difficulty, Difficulty::Regular);
    assert_eq!(v.boss.max_hp, SAMPLE_SPEC.boss.max_hp);

    crate::game_set_difficulty(&mut *s, DIFF_HARD);
    assert_eq!(game_ref(&s).difficulty, Difficulty::Expert);

    // Drop-through real via `player::update_player` without manual helper calls.
    stand_on(&mut s, 0, 0.0);
    s.intro_state = INTRO_STATE_FIGHT;
    assert!(can_drop_through(&s));
    crate::game_update(&mut *s, &pad(0, -1, true, true), DT);
    assert!(!s.grounded && game_ref(&s).rider.ignore == 0);
    assert_eq!(s.ground_y, SAMPLE_SPEC.arena.ground_y);

    // Decode from real `.chlvl` bytes (`TRAIN_SPEC`) and reject invalid bytes.
    let mut buf = [0u8; MAX_LEVEL_BYTES];
    let n = encode_level(&TRAIN_SPEC, &mut buf).expect("encode TRAIN_SPEC");
    assert_eq!(crate::game_init_custom_bytes(&mut *s, buf.as_ptr(), n, 99), 0);
    assert_eq!(crate::custom_arena(&*s, &mut arena), 1);
    assert!(arena.hazard_floor);
    assert_eq!(crate::game_init_custom_bytes(&mut *s, b"BAD!".as_ptr(), 4, 99), -2);
}
