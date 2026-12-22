//! Colliders del jefe contra Steam (Normal). Cada constante cita traza y cuadro de `trace_dragon_20261221_*`.
use super::super::anim::Clip;
use super::super::dragon::{TailState, tail_dx};
use super::super::pose;
use super::super::props::Tail;

/// Semiejes envolventes y centro de Head, Neck y Body en el cuadro `frame` de un clip.
fn dragon(clip: Clip, frame: u32) -> [(f32, f32, f32, f32); 3] {
    pose::dragon_parts(clip as u8, frame as f32 / 60.0, (276.0, -25.0)).map(|p| {
        let (w, h) = p.extents();
        (p.x, p.y, w, h)
    })
}

fn near(got: (f32, f32, f32, f32), want: (f32, f32, f32, f32), tol: f32, what: &str) {
    let off = [got.0 - want.0, got.1 - want.1, got.2 - want.2, got.3 - want.3];
    assert!(off.iter().all(|d| d.abs() <= tol), "{what}: {got:?}, Steam {want:?}");
}

#[test]
fn head_neck_and_body_follow_each_animation_like_in_steam() {
    // 215844 f8, f24 (dragon_idle cuadros 0 y 16)
    let [head, neck, body] = dragon(Clip::Idle, 0);
    near(head, (402.4, 184.4, 119.0, 76.2), 1.0, "idle head");
    near(neck, (517.2, 49.9, 146.9, 169.9), 1.0, "idle neck");
    near(body, (476.3, -160.0, 135.0, 135.0), 1.0, "idle body");
    let [head, neck, _] = dragon(Clip::Idle, 16);
    near(head, (403.1, 194.9, 119.0, 76.2), 1.8, "idle head f16");
    near(neck, (508.2, 55.4, 146.9, 169.9), 1.5, "idle neck f16");
    // 215844 f621: meteor_anticipation_loop, la cabeza atras y el cuello ancho
    let [head, neck, body] = dragon(Clip::MeteorLoop, 0);
    near(head, (581.5, 228.1, 114.9, 65.0), 1.0, "antic head");
    near(neck, (620.8, 69.0, 200.0, 100.0), 1.0, "antic neck");
    near(body, (605.4, -83.5, 180.0, 180.0), 1.0, "antic body");
    // 215844 f0: intro
    near(dragon(Clip::Intro, 0)[0], (518.3, 267.4, 114.9, 65.0), 1.0, "intro head");
}

#[test]
fn the_left_dragon_damage_box_matches_every_stage() {
    let rect = |p: Option<pose::Part>| p.map(|p| (p.x, p.y, p.hw, p.hh)).unwrap();
    let check = |parts: [Option<pose::Part>; 2], body, head, what: &str| {
        near(rect(parts[0]), body, 1.0, what);
        near(rect(parts[1]), head, 1.0, what);
    };
    // 215844 f2034 (llegando), f2059 (aterrizado, 23 cuadros despues de f2036) y f2074 (dragon_main)
    check(
        pose::side_entering(-350.0, true, -1.0),
        (-656.7, 103.3, 205.8, 145.0),
        (-251.8, -145.2, 20.0, 132.55),
        "llega",
    );
    check(
        pose::side_entering(-350.0, false, 23.0 / 60.0),
        (-731.0, -81.4, 200.8, 243.6),
        (-251.8, -213.2, 20.0, 132.55),
        "aterriza",
    );
    check(pose::side_marching(), (-694.9, -105.5, 147.6, 202.1), (-381.5, -195.2, 20.0, 132.55), "desfile");
    // 215844 f3741 y f3899
    check(pose::side_folding(true), (-565.2, -55.5, 147.6, 202.1), (-251.8, -145.2, 20.0, 132.55), "intro tres");
    check(pose::side_heads(), (-565.2, -105.3, 147.6, 294.9), (-251.8, -242.2, 20.0, 132.55), "tres cabezas");
    // 215844 f3515: al cruzar el umbral se apaga el DamageBox
    assert!(pose::side_folding(false)[0].is_none());
}

#[test]
fn the_flame_grows_and_reaches_past_the_right_edge() {
    // 215844 Torch: f4770 (2 cuadros tras el estallido), f4776 (8) y f4782 (14)
    near(pose::torch_box(2.0 / 60.0), (-37.1, 23.8, 86.85, 25.32), 0.1, "nace");
    near(pose::torch_box(8.0 / 60.0), (315.76, 21.83, 429.83, 41.63), 0.1, "crece");
    near(pose::torch_box(14.0 / 60.0), (361.8, 19.0, 438.55, 47.71), 0.1, "completa");
    // f4830: retirandose
    near(pose::TORCH_TAIL, (421.0, 19.0, 379.8, 35.52), 0.1, "se retira");
}

#[test]
fn fireball_colliders_wobble_and_turn_with_the_shot() {
    // 215844 bola nacida f4080, vuela a 51.7 grados; desvio del collider respecto del transform
    let (c, s) = (0.6198, 0.7848);
    // primer cuadro de `fireorb_loop` (f4121): desvio (-10.3, 10.2), radio 36.4
    let (dx, dy, r) = pose::orb(18.0 / 24.0, c * 400.0, s * 400.0);
    assert!((dx + 10.3).abs() < 0.2 && (dy - 10.2).abs() < 0.2 && (r - 36.4).abs() < 0.2, "{dx} {dy} {r}");
    // nace chica (f3960: radio 14.4 a los 0.04 s del clip)
    let (_, _, r) = pose::orb(1.0 / 60.0, 400.0, 0.0);
    assert!(r > 6.9 && r < 14.5, "{r}");
}

#[test]
fn the_tail_collider_sways_like_in_steam() {
    // 215715 f0, f6, f12, f18, f24, f30: x de `Tail` con la cola en x = 0.
    for (frame, x) in [(0, -53.28), (6, -29.42), (12, -30.0), (18, -54.67), (24, -59.94), (30, -53.27)] {
        let got = tail_dx(frame as f32 / 60.0);
        assert!((got - x).abs() <= 1.5, "f{frame}: {got}, Steam {x}");
    }
}

#[test]
fn the_tail_rises_and_leaves_like_in_steam() {
    // 215715: la cola empieza en f919; `Tail` y (centro) en f924, f942, f1032, f1038 y f1128.
    let p = Tail { active: true, warn: 1.5, in_t: 0.15, out_t: 1.0, hold: 0.5, delay: (3.5, 5.5) };
    let mut tail = TailState::default();
    tail.start(&p, 0.0);
    let mut frame = 919;
    for (at, y, tol) in
        [(924, -760.2, 2.0), (942, -665.0, 2.0), (1032, -586.0, 2.0), (1038, -85.0, 2.0), (1128, -810.0, 2.0)]
    {
        while frame < at {
            tail.step(1.0 / 60.0);
            frame += 1;
        }
        let got = tail.y + 380.0;
        assert!((got - y).abs() <= tol, "f{at}: {got}, Steam {y}");
    }
}
