// Pruebas de animctl.rs (extraidas sin cambios).
use super::*;

const A: u8 = 0;
const B: u8 = 1;
const C: u8 = 2;
const P_GO: u8 = 0;
static T: AnimTable = AnimTable {
    default: A,
    any: &[],
    states: &[
        // A: espera el trigger P_GO
        State {
            len: 1.0,
            looped: true,
            speed: 1.0,
            trans: &[Tr {
                to: B,
                has_exit: false,
                exit: 1.0,
                self_ok: false,
                conds: &[Cond { p: P_GO, mode: 1, v: 0.0 }],
            }],
            events: &[],
        },
        // B: dura 0.5 s y pasa solo a C; evento a 0.25
        State {
            len: 0.5,
            looped: false,
            speed: 1.0,
            trans: &[Tr { to: C, has_exit: true, exit: 1.0, self_ok: false, conds: &[] }],
            events: &[Ev { t: 0.25, id: 3 }],
        },
        State { len: 2.0, looped: true, speed: 1.0, trans: &[], events: &[] },
    ],
};

#[test]
fn trigger_moves_state_and_exit_time_chains_with_carry() {
    let mut a = Animator::new(&T);
    a.step(&T, 0.4);
    assert_eq!(a.state, A);
    a.set_trigger(P_GO);
    a.step(&T, 0.016);
    assert_eq!(a.state, B);
    assert_eq!(a.triggers, 0, "el trigger se consume");
    let ev = a.step(&T, 0.3);
    assert_eq!(ev & (1 << 3), 1 << 3, "evento a 0.25 s");
    a.step(&T, 0.3); // 0.6 s en B: termina a 0.5 y arrastra 0.1 s a C
    assert_eq!(a.state, C);
    assert!((a.t - 0.1).abs() < 0.02, "t = {}", a.t);
}

#[test]
fn non_looped_clip_holds_last_frame() {
    let mut a = Animator::new(&T);
    a.play(B);
    a.t = 0.9;
    assert!((a.clip_time(&T) - 0.5).abs() < 1e-6);
}

// Estados: 0 reposo con bucle y evento a 0.5 (vuelve cada vuelta), sale a 1 con int==2 al cruzar el final.
static T2: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        State {
            len: 1.0,
            looped: true,
            speed: 1.0,
            trans: &[Tr { to: 1, has_exit: true, exit: 1.0, self_ok: true, conds: &[Cond { p: 3, mode: 6, v: 2.0 }] }],
            events: &[Ev { t: 0.5, id: 7 }],
        },
        State { len: 1.0, looped: true, speed: 1.0, trans: &[], events: &[] },
    ],
};

#[test]
fn looped_events_repeat_and_int_exit_waits_for_lap_end() {
    let mut a = Animator::new(&T2);
    let mut n = 0;
    for _ in 0..30 {
        if a.step(&T2, 0.1) & (1 << 7) != 0 {
            n += 1;
        }
    }
    assert_eq!(n, 3, "el evento se repite en cada vuelta");
    a.set_int(3, 2);
    a.step(&T2, 0.05); // t = 3.05 s -> vuelta recien empezada: cruza el final y sale
    assert_eq!(a.state, 1);
    let mut b = Animator::new(&T2);
    b.step(&T2, 0.3);
    b.set_int(3, 2);
    b.step(&T2, 0.3);
    assert_eq!(b.state, 0, "a media vuelta espera");
    b.step(&T2, 0.5);
    assert_eq!(b.state, 1, "al cruzar el final de la vuelta");
}

// Dash_Hold de BlimpLady: 0.0833 s con bucle (5 cuadros a 60 Hz), salida exit 0.9 + bool Deflate.
static T3: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        State {
            len: 1.0 / 12.0,
            looped: true,
            speed: 1.0,
            trans: &[Tr { to: 1, has_exit: true, exit: 0.9, self_ok: true, conds: &[Cond { p: 0, mode: 1, v: 0.0 }] }],
            events: &[],
        },
        State { len: 0.29166666, looped: false, speed: 1.0, trans: &[], events: &[] },
    ],
};

#[test]
fn looped_exit_point_skipped_by_fixed_step_still_fires() {
    let dt = 1.0f32 / 60.0;
    let mut a = Animator::new(&T3);
    a.t = 0.25 / 12.0; // fase de Steam 130144: 0.25, 0.45, 0.65, 0.85, 0.05...
    a.step(&T3, 0.0);
    a.set_bool(0, true);
    let mut n = 0;
    while a.state == 0 && n < 20 {
        a.step(&T3, dt);
        n += 1;
    }
    assert_eq!(a.state, 1, "sale en la primera vuelta que cruza 0.9");
    assert!(n <= 5, "a lo sumo una vuelta: {n} cuadros");
    assert!(a.t >= 0.0 && a.t < dt, "arrastra solo lo pasado desde 0.9: {}", a.t);
}
