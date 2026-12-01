//! Pruebas del nivel de Hilda Berg: estructura, intro, linea de tiempo, daño y fase de luna.
use super::consts::*;
use super::game::*;
use super::state::BlimpGame;
use crate::levels::LEVEL_WORDS;
use crate::types::*;

const DT: f32 = 1.0 / 60.0;

fn fresh() -> GameState {
    let mut state = core::mem::MaybeUninit::<GameState>::uninit();
    crate::game_init_blimp(state.as_mut_ptr(), 0x1234_5678);
    let mut state = unsafe { state.assume_init() };
    state.intro_state = INTRO_STATE_FIGHT;
    state
}

fn step_secs(state: &mut GameState, secs: f32) {
    let n = (secs / DT).round() as i32;
    for _ in 0..n {
        update(state, DT);
    }
}

#[test]
fn blimp_view_size_for_ffi() {
    std::println!(
        "BlimpView={} BlimpObj={} enemies_off={} shots_off={} stars_off={} arrows_off={} ufos_off={} clouds_off={}",
        core::mem::size_of::<super::view::BlimpView>(),
        core::mem::size_of::<super::view::BlimpObj>(),
        core::mem::offset_of!(super::view::BlimpView, enemies),
        core::mem::offset_of!(super::view::BlimpView, shots),
        core::mem::offset_of!(super::view::BlimpView, stars),
        core::mem::offset_of!(super::view::BlimpView, arrows),
        core::mem::offset_of!(super::view::BlimpView, ufos),
        core::mem::offset_of!(super::view::BlimpView, clouds),
    );
}

#[test]
fn blimp_game_fits_reserved_space() {
    let n = core::mem::size_of::<BlimpGame>();
    assert!(n <= LEVEL_WORDS * 8, "BlimpGame ocupa {} bytes", n);
    std::println!("BlimpGame = {} bytes", n);
}

#[test]
fn init_places_plane_and_boss_hp() {
    let st = fresh();
    assert_eq!(st.level_id, LEVEL_BLIMP);
    assert_eq!(st.hp, 3);
    let g = game_ref(&st);
    assert_eq!(g.hp, HP);
    assert!((g.plane.motor.x - PLANE_START.0).abs() < 0.01);
    assert_eq!(g.lady.state, S_INTRO);
}

#[test]
fn intro_ends_and_blimp_flies_on_its_loop() {
    let mut st = fresh();
    step_secs(&mut st, 8.0);
    let g = game_ref(&st);
    assert!(g.started);
    assert!(g.lady.state != S_INTRO, "sigue en intro");
    assert!(g.lady.speed > 4.9, "speed {}", g.lady.speed);
    // PathMovement lo saca del punto de reposo (circulo de radio loopSize)
    assert!(g.lady.y > LADY_START.1 - 90.0);
}

#[test]
fn peashot_circle_hits_boss_and_damage_applies() {
    let mut st = fresh();
    step_secs(&mut st, 1.0);
    let (bx, by) = {
        let g = game_ref(&st);
        (g.lady.x + LADY_CIRCLE.0, g.lady.y + LADY_CIRCLE.1)
    };
    assert!(circle_hits(&mut st, bx, by, 5.0));
    let before = game_ref(&st).hp;
    apply_damage(&mut st, 40.0);
    assert_eq!(game_ref(&st).hp, before - 40.0);
}

#[test]
fn timeline_moves_to_taurus_below_95_percent() {
    let mut st = fresh();
    game(&mut st).hp = HP * 0.94;
    update(&mut st, DT);
    assert_eq!(game_ref(&st).state_index, 1, "deberia estar en Taurus");
}

#[test]
fn shooter_spawns_cannon_ships() {
    let mut st = fresh();
    step_secs(&mut st, 0.5);
    let g = game_ref(&st);
    assert!(g.spawner.started);
    assert!(g.enemies.iter().any(|e| e.active), "no aparecio ningun canonero");
}

#[test]
fn moon_phase_starts_after_damage_and_is_invincible_during_morph() {
    let mut st = fresh();
    game(&mut st).hp = HP * 0.30; // por debajo de 0.34: estado Moon
    for _ in 0..(12.0 / DT) as i32 {
        update(&mut st, DT);
        if game_ref(&st).moon_started {
            break;
        }
    }
    let g = game_ref(&st);
    assert!(g.moon_started, "la luna no aparecio");
    assert_eq!(g.moon.state, 1, "la luna empieza en Morph");
    // MoonLady.StartIntro enciende el CircleCollider2D (Steam 095737 frame 4014: b_box r=84.7 con
    // centro = MoonLadySpawnPoint + (10.42, -80.8), clip Moon_Morph_Start); OnDamageTaken lo ignora en Morph.
    let (cx, cy, r) = super::hits::boss_circle(g).expect("collider de la luna encendido en Morph");
    assert!((r - 84.7).abs() < 1e-3 || (r - 92.8).abs() < 1e-3, "radio {r}");
    assert!(!super::hits::boss_takes_damage(g));
    let hp = g.hp;
    assert!(circle_hits(&mut st, cx, cy, 5.0), "las balas chocan con la luna en Morph");
    apply_damage(&mut st, 4.0);
    assert_eq!(game_ref(&st).hp, hp, "sin daño en Morph");
}

#[test]
fn moon_idle_collider_matches_steam_b_box() {
    // Steam 095737 frames 4467-4686: luna en MorphEndPoint (227, -2) con Moon_Idle -> b_box (568.75, -16.1) r 188.92.
    let mut st = fresh();
    game(&mut st).hp = HP * 0.30;
    for _ in 0..(30.0 / DT) as i32 {
        update(&mut st, DT);
        let g = game_ref(&st);
        if g.moon_started && g.moon.state == 2 && g.moon.anim.state == super::anim_moon_gen::S_MOON_IDLE {
            break;
        }
    }
    let g = game_ref(&st);
    assert_eq!(g.moon.anim.state, super::anim_moon_gen::S_MOON_IDLE);
    let (cx, cy, r) = super::hits::boss_circle(g).unwrap();
    assert!((cx - 568.75).abs() < 0.05 && (cy - -16.1).abs() < 0.05 && (r - 188.92).abs() < 0.05, "{cx} {cy} {r}");
}

#[test]
fn taurus_child_collider_follows_taurus_attack_clip() {
    use super::anim_lady_gen as la;
    let mut st = fresh();
    step_secs(&mut st, 1.0);
    let g = game(&mut st);
    g.lady.anim.play(la::S_TAURUS_IDLE);
    assert!(super::hits::taurus_box(g).is_none(), "apagado fuera de Taurus_Attack (m_Enabled 0 en la escena)");
    g.lady.anim.play(la::S_TAURUS_ATTACK);
    g.lady.anim.t = 0.40;
    assert!(super::hits::taurus_box(g).is_none(), "se enciende en t = 0.4167");
    g.lady.anim.t = 0.7083333;
    let (cx, cy, hw, hh) = super::hits::taurus_box(g).expect("encendido al embestir");
    // clip: offset.x -306.7, size (860.6, 134.37); el clip mueve el hijo a (-37, 1) desde 0.5 s
    // (m_PositionCurves de TaurusCollider). Steam 130144 fila 1266: caja en y = transform.y + 1.
    assert!((cx - (g.lady.x - 37.0 - 306.7)).abs() < 0.1, "cx {cx}");
    assert!((cy - (g.lady.y + 1.0)).abs() < 0.01, "cy {cy}");
    assert!((hw - 430.3).abs() < 0.1 && (hh - 67.185).abs() < 0.01, "{hw} {hh}");
}

#[test]
fn zero_hp_ends_the_fight() {
    let mut st = fresh();
    step_secs(&mut st, 1.0);
    {
        let g = game(&mut st);
        g.hp = 1.0;
    }
    let (bx, by) = {
        let g = game_ref(&st);
        (g.lady.x + LADY_CIRCLE.0, g.lady.y + LADY_CIRCLE.1)
    };
    assert!(circle_hits(&mut st, bx, by, 5.0));
    apply_damage(&mut st, 10.0);
    update(&mut st, DT);
    assert!(st.level_won);
    assert_eq!(game_ref(&st).lady.state, S_DEATH);
}

#[test]
fn plane_takes_one_damage_and_becomes_invulnerable() {
    let mut st = fresh();
    step_secs(&mut st, 1.0);
    let hp0 = st.hp;
    // el avion tocando el cuerpo de la jefa
    let g = game(&mut st);
    let (bx, by) = (g.lady.x + LADY_CIRCLE.0, g.lady.y + LADY_CIRCLE.1);
    g.plane.motor.x = bx;
    g.plane.motor.y = by;
    g.plane.motor.target_x = bx;
    g.plane.motor.target_y = by;
    super::combat(&mut st, DT);
    assert_eq!(st.hp, hp0 - 1);
    assert!(game_ref(&st).plane.invulnerable());
    super::combat(&mut st, DT);
    assert_eq!(st.hp, hp0 - 1, "la invulnerabilidad debe bloquear el segundo golpe");
}

#[test]
fn full_fight_walks_through_every_phase_without_panics() {
    let mut st = fresh();
    let mut seen_taurus = false;
    let mut seen_generic = false;
    let mut seen_moon = false;
    for i in 0..(300.0 / DT) as i32 {
        update(&mut st, DT);
        // daño sostenido al jefe (ritmo de peashot) para recorrer la linea de tiempo
        if i % 10 == 0 {
            let target = super::hits::boss_circle(game_ref(&st));
            if let Some((bx, by, _)) = target {
                if circle_hits(&mut st, bx, by, 5.0) {
                    apply_damage(&mut st, 6.0);
                }
            }
        }
        let g = game_ref(&st);
        seen_taurus |= g.state_index == 1 || (g.lady.constellation == C_TAURUS && g.lady.state != S_IDLE);
        seen_generic |= matches!(props_name(&st), Some(1));
        seen_moon |= g.moon_started;
        if st.level_won {
            break;
        }
    }
    assert!(seen_taurus, "nunca se vio Taurus");
    assert!(seen_generic, "nunca se vio la fase Generic");
    assert!(seen_moon, "nunca aparecio la luna");
    assert!(st.level_won, "la pelea no termino en K.O.");
    let g = game_ref(&st);
    assert_eq!(g.moon.state, super::moon::STATE_DEATH);
    assert_eq!(g.lady.state, S_GONE, "la jefa anterior sigue oculta en el K.O. de Luna");
    let ko_clock = g.ko_clock;
    step_secs(&mut st, 0.5);
    let g = game_ref(&st);
    assert_eq!(g.lady.state, S_GONE);
    assert!((g.ko_clock - ko_clock - 0.5).abs() < 0.001, "el reloj del K.O. sigue avanzando");
}

fn props_name(state: &GameState) -> Option<u8> {
    let g = game_ref(state);
    let name = super::props::STATES[g.state_index as usize].name;
    if name == super::props::States::Generic { Some(1) } else { None }
}

#[test]
fn lady_intro_runs_lady_lead_seconds_before_the_fight() {
    // FlyingBlimpLevel.Start -> blimpLady.LevelInit: Intro_Start + Intro_Continue + Intro_End = 2.958 s,
    // menos que los 3.4167 s de startBattle_cr; al empezar el combate ya se mueve en su circulo.
    let mut st = fresh();
    preroll_lady(&mut st, (LADY_LEAD * 60.0).round() as u32);
    let g = game_ref(&st);
    assert!(g.lady_started && !g.started);
    assert_eq!(g.lady.anim.state, super::anim_lady_gen::S_IDLE);
    assert!(g.lady.speed > 0.0, "move_cr ya arranco");
    update(&mut st, DT);
    assert!(game_ref(&st).started);
}

#[test]
fn gemini_stops_looping_when_the_level_state_changes() {
    // gemini_cr: do { ... } while (isLooping); check_state_cr pone isLooping = false al cambiar de estado.
    let mut st = fresh();
    step_secs(&mut st, 5.0);
    let g = game(&mut st);
    super::attacks::start_gemini(g);
    g.lady.looping = true;
    for _ in 0..600 {
        super::attacks::gemini_update(game(&mut st), DT);
    }
    assert_eq!(game_ref(&st).lady.state, S_GEMINI, "mientras siga en Gemini repite");
    game(&mut st).lady.looping = false;
    for _ in 0..600 {
        super::attacks::gemini_update(game(&mut st), DT);
        if game_ref(&st).lady.sub == 99 {
            break;
        }
    }
    assert_eq!(game_ref(&st).lady.sub, 99, "termina con Big_Cloud (end_constellation)");
}

#[test]
fn peashot_hits_make_the_lady_hit_flash_blink() {
    let mut st = fresh();
    step_secs(&mut st, 4.0);
    let inp = InputState {
        move_x: 0,
        move_y: 0,
        jump_pressed: false,
        jump_held: false,
        dash_pressed: false,
        dash_held: false,
        lock_held: false,
        shoot_held: true,
        ex_pressed: false,
    };
    let (mut on, mut off) = (0, 0);
    let hp0 = game_ref(&st).hp;
    for _ in 0..240 {
        {
            // el avion delante de la jefa, a su altura
            let g = game(&mut st);
            let (bx, by) = (g.lady.x + LADY_CIRCLE.0 - 400.0, g.lady.y + LADY_CIRCLE.1 - 15.0);
            (g.plane.motor.x, g.plane.motor.y, g.plane.motor.target_x, g.plane.motor.target_y) = (bx, by, bx, by);
        }
        st.hp = 3;
        crate::game_update(&mut st, &inp, DT);
        if game_ref(&st).lady_flash.on() { on += 1 } else { off += 1 }
    }
    assert!(game_ref(&st).hp < hp0, "los peashots dañan a la jefa");
    assert!(on > 0 && off > 0, "HitFlash parpadea: {on} cuadros teñidos, {off} normales");
}

/// anim_level_flying_blimp_blimp_gemini_continue (0.875 s, sin bucle): SwitchCloneBottomLayer y SwitchSphereLayer(2)
/// a 0.125 s, SwitchCloneTopLayer a 0.7917 s; sale por exitTime a Gemini (0.4583 s, solo SwitchSphereLayer(2)) y
/// Gemini vuelve a Gemini_Continue: ciclo de 1.3333 s (80 cuadros). Escena: GeminiTop 3, cuerpo 1, GeminiSphere 0.
#[test]
fn gemini_layers_follow_clip_events() {
    use super::anim_lady_gen as la;
    let mut g = BlimpGame::new();
    assert!(g.lady.clone_top && g.lady.sphere_order == 0, "orden de la escena");
    g.lady.anim.play(la::S_GEMINI_CONTINUE);
    let mut flips = Vec::new();
    let mut prev = g.lady.clone_top;
    for f in 1..=110u32 {
        super::lady::step_animators(&mut g, 1.0 / 60.0);
        if g.lady.clone_top != prev {
            flips.push((f, g.lady.clone_top));
            prev = g.lady.clone_top;
        }
    }
    assert_eq!(g.lady.sphere_order, 2);
    // 0.125 s -> cuadro 8, 0.7917 s -> 48 y el siguiente Gemini_Continue (+80 cuadros): 88.
    assert_eq!(flips.len(), 3, "{flips:?}");
    assert_eq!((flips[0].1, flips[1].1, flips[2].1), (false, true, false));
    assert!(flips[0].0.abs_diff(8) <= 1 && flips[1].0.abs_diff(48) <= 1 && flips[2].0.abs_diff(88) <= 1, "{flips:?}");
}
