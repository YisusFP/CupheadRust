//! El arte de un cuadro: que viste cada cosa, en que orden y donde queda entre dos cuadros.
use super::super::scene::{Between, scene, undressed};
use super::*;
use crate::rig::{Art, DrawList, SpriteDraw};
use std::vec::Vec;

const ART: &[u8] = include_bytes!("fixtures/arte/arte.charte");
// el orden en que tools/charte.py numera los sprites de fixtures/arte: segun se nombran en los titeres
const PINK_GROUP: GroupSpec =
    GroupSpec { at_time: 1.0, repeat_every: 0.0, phase_mask: 1, ..GroupSpec::NONE.with_members(&[0]) };

fn draws(s: &GameState, was: Option<Between>) -> Vec<SpriteDraw> {
    let art = Art::open(ART).unwrap();
    let mut buf = std::vec![SpriteDraw::default(); 400];
    let mut out = DrawList::new(&mut buf);
    scene(&art, s, was, &mut out);
    assert_eq!(out.lost, 0);
    out.as_slice().to_vec()
}

fn center(d: &SpriteDraw) -> (f32, f32) {
    ((d.quad[0] + d.quad[4]) * 0.5, (d.quad[1] + d.quad[5]) * 0.5)
}

fn level() -> LevelSpec {
    let shot = TriggerSpec { speed: 300.0, radius: 10.0, phase_mask: 1, manual: true, ..TriggerSpec::NONE };
    LevelSpec { boss: BossSpec { x: 0.0, y: 0.0, ..SAMPLE_SPEC.boss }, ..SAMPLE_SPEC }
        .with_moves(&[])
        .with_groups(&[PINK_GROUP])
        .with_only(shot)
}

impl LevelSpec {
    /// Solo ese disparador.
    fn with_only(mut self, t: TriggerSpec) -> Self {
        (self.triggers[0], self.n_triggers, self.n_plats) = (t, 1, 0);
        self
    }
}

#[test]
fn layers_go_behind_repeat_without_gaps_and_belong_to_their_phase() {
    let mut s = setup_with(&level());
    s.world_time = 1.37;
    let all = draws(&s, None);
    assert!(all.windows(2).all(|w| w[0].z <= w[1].z), "de atras hacia delante");
    let mut back: Vec<_> = all.iter().filter(|d| d.z == -1000).collect();
    back.sort_by(|a, b| a.quad[0].total_cmp(&b.quad[0]));
    assert!(back[0].quad[0] <= -640.0 && back[back.len() - 1].quad[2] >= 640.0, "cubre la pantalla");
    for w in back.windows(2) {
        assert!((w[1].quad[0] - w[0].quad[0] - 64.0).abs() < 0.01);
        assert!(w[0].quad[2] >= w[1].quad[0], "cada copia pisa a la siguiente");
    }
    assert!(!all.iter().any(|d| d.z == -990), "la de las fases 1 y 2 todavia no");
    force_phase(&mut s, 120.0);
    let all = draws(&s, None);
    assert!(all.iter().any(|d| d.z == -990) && !all.iter().any(|d| d.z == -1000));
}

#[test]
fn the_boss_moves_in_one_piece_and_the_attack_starts_before_the_shot() {
    let mut s = setup_with(&level());
    // piezas del jefe por su orden: torso -200, brazo -199, mano -198, ojo -197
    let part = |s: &GameState, z: i16| *draws(s, None).iter().find(|d| d.z == z).unwrap();
    let arm = |s: &GameState| {
        let (a, b) = (center(&part(s, -199)), center(&part(s, -198)));
        crate::math::atan2f(b.1 - a.1, b.0 - a.0).to_degrees()
    };
    run(&mut s, 30);
    assert!(arm(&s).abs() < 1.0);
    // el grupo tira a 1.0 s y su clip empieza 0.25 s antes: al tirar, el brazo apunta hacia arriba
    while game_ref(&s).fired == 0 {
        frame(&mut s);
    }
    assert!((arm(&s) - 90.0).abs() < 8.0, "{}", arm(&s));
    // la mano sigue pegada a la punta del brazo en cada cuadro
    for _ in 0..60 {
        frame(&mut s);
        let (a, h) = (part(&s, -199), part(&s, -198));
        let tip = ((a.quad[2] + a.quad[4]) * 0.5, (a.quad[3] + a.quad[5]) * 0.5);
        let root = ((h.quad[0] + h.quad[6]) * 0.5, (h.quad[1] + h.quad[7]) * 0.5);
        let gap = sqrtf((tip.0 - root.0) * (tip.0 - root.0) + (tip.1 - root.1) * (tip.1 - root.1));
        assert!(gap < 4.0, "{gap}");
    }
    assert!(arm(&s).abs() < 1.0, "volvio");
}

#[test]
fn knockout_plays_its_own_clip_from_the_start() {
    let mut s = setup_with(&level());
    apply_damage(&mut s, 1.0e6);
    let body = |s: &GameState| center(draws(s, None).iter().find(|d| d.z == -200).unwrap()).1;
    let start = body(&s);
    run(&mut s, 59);
    assert!(body(&s) < start - 200.0);
}

#[test]
fn between_two_frames_everything_is_in_between() {
    let mut s = setup_with(&level());
    while game_ref(&s).fired == 0 {
        frame(&mut s);
    }
    run(&mut s, 5);
    let was = s.clone_for_test();
    frame(&mut s);
    s.world_time = was.world_time + DT;
    let shot = |d: &[SpriteDraw]| center(d.iter().find(|d| d.z == 100).unwrap());
    let (a, b) = (shot(&draws(&was, None)), shot(&draws(&s, None)));
    let mid = shot(&draws(&s, Some(Between { was: &was, k: 0.5 })));
    assert!((mid.0 - (a.0 + b.0) * 0.5).abs() < 0.05 && (mid.1 - (a.1 + b.1) * 0.5).abs() < 0.05);
    let end = draws(&s, Some(Between { was: &was, k: 1.0 }));
    assert_eq!(end, draws(&s, None));
    // un cuadro anterior de otra partida no cuenta
    let mut other = was.clone_for_test();
    other.world_time = 90.0;
    assert_eq!(draws(&s, Some(Between { was: &other, k: 0.5 })), draws(&s, None));
}

impl GameState {
    fn clone_for_test(&self) -> std::boxed::Box<GameState> {
        // SAFETY: `GameState` es de numeros y bool: una copia de sus bytes es otra partida.
        std::boxed::Box::new(unsafe { core::ptr::read(self) })
    }
}

#[test]
fn what_is_dressed_leaves_the_plain_view() {
    let mut s = setup_with(&level());
    while game_ref(&s).fired == 0 {
        frame(&mut s);
    }
    let art = Art::open(ART).unwrap();
    let mut v = CustomView::of(&s);
    assert!(v.projs.n == 1 && v.boxes.n > 0);
    undressed(&art, &s, &mut v);
    assert_eq!((v.projs.n, v.boxes.n, v.boss.half_w), (0, 0, 0.0));
}
