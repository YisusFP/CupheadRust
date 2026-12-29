// Signos `?` de Goopy contra Steam: los `_boss.csv` traen cada cuadro el collider de los tres Spiker y el tiempo
// normalizado de anim_level_slime_small_slime_transform. El dibujo usa `slime_qmark_centers`, el mismo punto.
use super::*;
use crate::levels::slime::*;
use std::collections::BTreeMap;
use std::path::{Path, PathBuf};

const NAMES: [&str; 3] = ["Spiker;Slime", "Spiker (1);Slime", "Spiker (2);Slime"];
const TRANSFORM_LEN: f32 = 7.5;

/// Un cuadro del morph: tiempo del clip, x del slime y centro de cada signo con el collider activo.
#[derive(Default, Clone, Copy)]
struct Sample {
    t: Option<f32>,
    x: f32,
    marks: [Option<(f32, f32)>; 3],
}

fn captures() -> Vec<PathBuf> {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let mut v: Vec<PathBuf> = std::fs::read_dir(dir)
        .into_iter()
        .flatten()
        .filter_map(|e| Some(e.ok()?.path()))
        .filter(|p| {
            p.file_name()
                .and_then(|n| n.to_str())
                .is_some_and(|n| n.starts_with("trace_slime_") && n.ends_with("_boss.csv"))
        })
        .collect();
    v.sort();
    v
}

fn read(path: &Path) -> BTreeMap<u32, Sample> {
    let mut out: BTreeMap<u32, Sample> = BTreeMap::new();
    for line in std::fs::read_to_string(path).unwrap().lines() {
        let c: Vec<&str> = line.split(',').collect();
        let Some(frame) = c.first().and_then(|f| f.parse::<u32>().ok()).filter(|_| c.len() == 9) else { continue };
        let num = |i: usize| c[i].parse::<f32>().unwrap();
        if c[1] == "A" && c[2] == "Slime" && c[8] == "anim_level_slime_small_slime_transform" {
            let s = out.entry(frame).or_default();
            s.t = Some(num(6) * TRANSFORM_LEN);
            s.x = num(3);
        }
        if let Some(i) = NAMES.iter().position(|n| c[1] == "B" && c[2] == *n && c[7] == "1" && num(5) > 1.0) {
            out.entry(frame).or_default().marks[i] = Some((num(3), num(4)));
        }
    }
    out.retain(|_, s| s.t.is_some() && s.marks.iter().any(Option::is_some));
    out
}

fn morphing(x: f32, t: f32, facing: i8) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 5);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.enemy.x = x;
    s.slime.sub = SUB_MORPH;
    s.slime.morph_timer = t;
    s.slime.qmarks_on = true;
    s.slime.facing = facing;
    s
}

#[test]
fn slime_question_marks_follow_the_steam_colliders() {
    let (mut seen, mut rising, mut sides) = (0, 0, [0; 2]);
    for path in captures() {
        let cap = read(&path);
        // El CSV no trae la escala del jefe: la da el primer lateral visible, y ha de valer para toda la pelea.
        let facing = cap
            .values()
            .find_map(|s| match s.marks {
                [Some(a), _, _] => Some(if a.0 > s.x { 1 } else { -1 }),
                [_, _, Some(c)] => Some(if c.0 < s.x { 1 } else { -1 }),
                _ => None,
            })
            .unwrap();
        sides[(facing > 0) as usize] += 1;
        for (frame, s) in &cap {
            let t = s.t.unwrap();
            let port = morphing(s.x, t, facing);
            for (i, m) in s.marks.iter().enumerate() {
                let Some((x, y)) = *m else { continue };
                let (px, py) = qmark_center(&port, i);
                assert!(
                    (px - x).abs() < 0.05 && (py - y).abs() < 0.05,
                    "{path:?} f{frame} signo {i} t {t}: Steam ({x}, {y}), port ({px}, {py})"
                );
                seen += 1;
                rising += (t > 4.2916665) as usize;
            }
        }
    }
    if seen > 0 {
        assert!(rising > 50 && sides[0] > 0 && sides[1] > 0, "{seen} {rising} {sides:?}");
    }
}

#[test]
fn slime_question_marks_are_drawn_where_they_are_parried() {
    for facing in [-1, 1] {
        for t in [2.6, 4.4, 5.5] {
            let s = morphing(154.0, t, facing);
            let mut c = [[0.0f32; 2]; 3];
            assert_eq!(slime_qmark_centers(&s, c.as_mut_ptr()), 3);
            for (i, c) in c.iter().enumerate() {
                assert_eq!((c[0], c[1]), qmark_center(&s, i));
                // Parry justo en el centro dibujado: se lleva ese signo y no el del otro lado.
                let mut p = morphing(154.0, t, facing);
                p.hit_stun_timer = 0.0;
                p.parry_timer = PARRY_DURATION;
                p.x = c[0];
                assert!(try_parry_qmark(&mut p, c[1]));
                assert_eq!(p.slime.qmark_gone, 1 << i);
            }
            // Steam 171632 (mira a la derecha): Spiker a la derecha y Spiker (2) a la izquierda.
            assert_eq!(c[0][0] > s.enemy.x, facing > 0);
            assert_eq!(c[2][0] < s.enemy.x, facing > 0);
        }
    }
    let other = fresh_state(3);
    assert_eq!(slime_qmark_centers(&other, [[0.0f32; 2]; 3].as_mut_ptr()), 0);
}
