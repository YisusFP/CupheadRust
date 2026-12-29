use super::*;
use crate::plane::sfx::{PSFX_PARRY, PSFX_PLANE_PARRY};
use crate::plane::view::{HIDDEN, SHOT_BOMB};
use core::mem::MaybeUninit;
use view::shmup_tutorial_view;

const DT: f32 = 1.0 / 60.0;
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

fn fresh() -> Box<GameState> {
    let mut s = Box::new(MaybeUninit::<GameState>::zeroed());
    crate::game_init_shmup_tutorial(s.as_mut_ptr(), 3);
    unsafe { Box::from_raw(Box::into_raw(s).cast()) }
}

fn run(s: &mut GameState, input: &InputState, frames: u32) {
    for _ in 0..frames {
        crate::game_update(s, input, DT);
    }
}

/// Con el avion ya suelto.
fn started() -> Box<GameState> {
    let mut s = fresh();
    run(&mut s, &IDLE, 130);
    assert!(game_ref(&s).started());
    s
}

fn view(s: &GameState) -> view::ShmupTutView {
    let mut v = MaybeUninit::uninit();
    assert_eq!(shmup_tutorial_view(s, v.as_mut_ptr()), 1);
    unsafe { v.assume_init() }
}

/// Level.startNonBattle_cr: el avion aparece a los 0.65 s con su clip Intro y no obedece hasta los 2.15 s.
#[test]
fn plane_flies_in_before_it_can_be_controlled() {
    let mut s = fresh();
    let push = InputState { move_x: 1, shoot_held: true, ..IDLE };
    run(&mut s, &push, 38);
    assert_ne!(view(&s).plane.flags & HIDDEN, 0);
    run(&mut s, &push, 4);
    let v = view(&s).plane;
    assert_eq!((v.flags & HIDDEN, v.anim), (0, crate::plane::anim_plane_gen::S_INTRO));
    run(&mut s, &push, 86);
    assert_eq!((view(&s).plane.x, view(&s).plane.y), SPAWN, "aun no obedece");
    assert!(s.bullets.iter().all(|b| !b.active));
    run(&mut s, &push, 30);
    assert!(view(&s).plane.x > SPAWN.0 + 50.0 && s.bullets.iter().any(|b| b.active));
}

/// Canvas.controller: enrollado, se abre en 37 cuadros de 24 por segundo y se queda en los 9 ultimos.
#[test]
fn blueprint_unrolls_once_and_then_loops() {
    let mut s = fresh();
    let mut seen = vec![view(&s).paper];
    for _ in 0..600 {
        run(&mut s, &IDLE, 1);
        let v = view(&s);
        if v.paper != *seen.last().unwrap() {
            seen.push(v.paper);
        }
        assert!(v.paper < 46 && v.paper_next < 46);
    }
    assert_eq!(seen[..46], (0..46).collect::<Vec<u8>>());
    assert_eq!(seen[46..64], [(37..46).collect::<Vec<u8>>(), (37..46).collect()].concat());
    assert!(!seen[46..].iter().any(|&f| f < 37), "no se vuelve a enrollar");
}

/// Las esferas estan en los circulos 1 y 2 del dibujo: el Canvas guardado a 0.48703703 pasado a escala 1.
#[test]
fn canvas_positions_are_at_runtime_scale() {
    let live = |x: f32, y: f32| {
        let k = 0.487_037_03;
        (CAM_POS.0 + (x - CAM_POS.0) / k, CAM_POS.1 + (y - CAM_POS.1) / k)
    };
    let saved = [(33.6162, 164.1552), (100.9739, 164.1552), (125.1110, 43.9540)];
    for ((x, y), at) in saved.into_iter().zip([PARRY_POS[0], PARRY_POS[1], EXIT_SIGN]) {
        let (lx, ly) = live(x, y);
        assert!((lx - at.0).abs() < 0.1 && (ly - at.1).abs() < 0.1, "({lx}, {ly}) {at:?}");
    }
    let (dx, dy) = (EXIT_SIGN.0 - EXIT_POS.0, EXIT_SIGN.1 - EXIT_POS.1);
    assert!(dx * dx + dy * dy < 25.0 * 25.0, "el letrero esta en su zona");
}

/// TutorialShmupLevelParryNext: solo la esfera encendida se puede parrear y le pasa el turno a la otra.
#[test]
fn pink_spheres_take_turns_with_the_shared_plane_parry() {
    let mut s = started();
    let jump = InputState { jump_pressed: true, ..IDLE };
    let hover = |s: &mut GameState, i: usize| {
        let m = &mut game(s).rig.plane.motor;
        crate::plane::spawn(m, PARRY_POS[i].0, PARRY_POS[i].1 - 15.0);
    };
    assert_eq!(view(&s).pink, 0);
    hover(&mut s, 1);
    run(&mut s, &jump, 1);
    run(&mut s, &IDLE, 45);
    assert_eq!((view(&s).pink, s.super_meter), (0, 0.0), "la 2 esta apagada");
    for turn in 0..4 {
        let i = turn % 2;
        hover(&mut s, i);
        run(&mut s, &jump, 1);
        let v = view(&s);
        assert_eq!(v.pink as usize, 1 - i);
        assert_eq!(v.plane.psfx & (PSFX_PARRY | PSFX_PLANE_PARRY), PSFX_PARRY | PSFX_PLANE_PARRY);
        assert!((s.super_meter - EX_COST * (turn + 1) as f32).abs() < 1e-3);
        assert!(s.hitstop_timer > 0.0, "pausa del parry");
        run(&mut s, &IDLE, 45);
    }
}

/// Las mini-bombas se cambian con su boton y caen hasta salir de la pantalla, sin estallar en el aire.
#[test]
fn mini_bombs_fall_off_the_screen() {
    let mut s = started();
    crate::game_set_plane_bomb(&mut *s, 1);
    assert_eq!(crate::game_plane_weapon(&*s), 0);
    crate::game_switch_weapon(&mut *s);
    run(&mut s, &IDLE, 1);
    assert_eq!(crate::game_plane_weapon(&*s), 0x101, "un cambio, a bombas");
    run(&mut s, &InputState { shoot_held: true, ..IDLE }, 30);
    let bombs = |s: &GameState| view(s).plane.shots.iter().filter(|p| p.kind == SHOT_BOMB).count();
    assert!(bombs(&s) > 0);
    run(&mut s, &IDLE, 120);
    assert!(view(&s).plane.shots.iter().all(|p| p.kind == 0));
}

/// ShmupTutorialExitSign: se acepta dentro de 100 px, el avion se para y un segundo despues se sale.
#[test]
fn exit_sign_leaves_after_one_second() {
    let mut s = started();
    let jump = InputState { jump_pressed: true, ..IDLE };
    shmup_tutorial_confirm(&mut *s);
    assert!(!game_ref(&s).exit_triggered, "lejos del letrero no hace nada");
    crate::plane::spawn(&mut game(&mut s).rig.plane.motor, EXIT_POS.0 - 60.0, EXIT_POS.1);
    run(&mut s, &InputState { ex_pressed: true, ..IDLE }, 1);
    assert_eq!((view(&s).in_exit, game_ref(&s).exit_triggered), (1, false), "el EX no es aceptar");
    run(&mut s, &jump, 1);
    assert!(game_ref(&s).exit_triggered);
    run(&mut s, &IDLE, 58);
    assert!(!s.level_won);
    let paper = view(&s).paper;
    run(&mut s, &IDLE, 5);
    assert!(s.level_won && s.sfx_flags & SFX_KNOCKOUT == 0);
    assert_ne!(view(&s).paper, paper, "el plano sigue animado");
}
