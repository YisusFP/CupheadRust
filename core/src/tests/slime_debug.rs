// Overlay de debug de Goopy Le Grande: `slime_debug_shapes` debe reflejar los colliders reales del combate
// (anim_cols + hitboxes.rs), no un circulo fijo. Datos de colliders.rs (generado de los .anim del original).
use super::*;
use crate::levels::slime::*;

fn fresh(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s.slime.sub = SUB_SQUISH;
    s
}

fn shapes(s: &GameState) -> Vec<[f32; 6]> {
    let mut buf = [[0.0f32; 6]; 32];
    let n = slime_debug_shapes(s, buf.as_mut_ptr(), 32) as usize;
    buf[..n].to_vec()
}

fn of_kind(sh: &[[f32; 6]], k: f32) -> Vec<[f32; 6]> {
    sh.iter().copied().filter(|s| s[0] == k).collect()
}

fn near(a: f32, b: f32) -> bool {
    (a - b).abs() < 0.01
}

#[test]
fn slime_debug_shapes_only_on_slime_level() {
    let s = fresh_state(3);
    assert_eq!(shapes(&s).len(), 0);
    let s = fresh(3);
    let sh = shapes(&s);
    // Cuerpo chico en reposo: un circulo que recibe disparos (0) y el mismo que dana (3).
    let (cx, cy, r) = hurtbox_circle(&s);
    assert_eq!(of_kind(&sh, 0.0), vec![[0.0, cx, cy, r, 0.0, 0.0]]);
    assert_eq!(of_kind(&sh, 3.0), vec![[3.0, cx, cy, r, 0.0, 0.0]]);
}

#[test]
fn slime_debug_shapes_drop_body_circle_in_punch_start_turn() {
    // anim_level_slime_small_slime_punch_start_turn: CircleCollider2D apagado entre 0.25 y 0.625.
    let mut s = fresh(5);
    s.slime.mode = MODE_SMALL;
    s.slime.anim = A_SMALL_PUNCH_START_TURN;
    s.slime.anim_time = 0.3;
    let sh = shapes(&s);
    assert!(of_kind(&sh, 0.0).is_empty() && of_kind(&sh, 3.0).is_empty(), "body_off: sin circulo {sh:?}");
    s.slime.anim_time = 0.1;
    let sh = shapes(&s);
    let (cx, cy, r) = hurtbox_circle(&s);
    assert_eq!(of_kind(&sh, 3.0), vec![[3.0, cx, cy, r, 0.0, 0.0]]);
    // El circulo viaja con el clip: no es el (0, 75, 80) fijo.
    assert!(!near(cy, s.enemy.y + 75.0) || !near(r, 80.0));
}

#[test]
fn slime_debug_shapes_show_arm_collider_as_hurtbox_only() {
    // small_slime_punch_hold: cuerpo (-390, 210, r170) y ArmCollider rotado 46.4 deg (-92.4, 126.9, 65 x 309.8).
    let mut s = fresh(7);
    s.slime.mode = MODE_SMALL;
    s.slime.anim = A_SMALL_PUNCH_HOLD;
    s.slime.anim_time = 0.0;
    s.slime.facing = -1; // sin espejo (SetScale(-1) solo mirando a la derecha)
    let (ex, ey) = (s.enemy.x, s.enemy.y);
    let sh = shapes(&s);
    let arm = [1.0, ex - 92.4, ey + 126.9, 32.5, 154.9, 0.8095];
    let boxes = of_kind(&sh, 1.0);
    assert_eq!(boxes.len(), 1, "{sh:?}");
    assert!(boxes[0].iter().zip(arm).all(|(a, b)| near(*a, b)), "{boxes:?}");
    assert!(of_kind(&sh, 2.0).is_empty(), "el ArmCollider no dana por contacto");
    let body = of_kind(&sh, 3.0);
    assert!(body.len() == 1 && near(body[0][1], ex - 390.0) && near(body[0][2], ey + 210.0) && near(body[0][3], 170.0));
    // Mirando a la derecha los offsets x y el angulo se espejan.
    s.slime.facing = 1;
    let b = of_kind(&shapes(&s), 1.0)[0];
    assert!(near(b[1], ex + 92.4) && near(b[5], -0.8095), "{b:?}");
}

#[test]
fn slime_debug_shapes_show_big_slime_root_box() {
    // big_slime_punch_hold: caja raiz (-284.9, 174.9, 329.5 x 42) que recibe disparos y dana.
    let mut s = fresh(9);
    s.slime.mode = MODE_BIG;
    s.slime.anim = A_BIG_PUNCH_HOLD;
    s.slime.anim_time = 0.0;
    s.slime.facing = -1;
    let (ex, ey) = (s.enemy.x, s.enemy.y);
    let sh = shapes(&s);
    let root = [ex - 284.9, ey + 174.9, 164.75, 21.0];
    for k in [1.0, 2.0] {
        let b = of_kind(&sh, k);
        assert_eq!(b.len(), 1, "tipo {k}: {sh:?}");
        assert!(b[0][1..5].iter().zip(root).all(|(a, e)| near(*a, e)), "tipo {k}: {b:?}");
    }
    // Dos CircleCollider2D del BigSlime (el del clip y el fijo r 160 en (0, 130)).
    let circles = of_kind(&sh, 3.0);
    assert_eq!(circles.len(), 2);
    assert!(circles.iter().any(|c| near(c[1], ex) && near(c[2], ey + 130.0) && near(c[3], 160.0)));
    // Fuera del puno no hay caja raiz.
    s.slime.anim = A_BIG_PUNCH_START;
    assert!(of_kind(&shapes(&s), 2.0).is_empty());
}

#[test]
fn slime_debug_shapes_show_active_question_marks_as_parry() {
    let mut s = fresh(11);
    s.slime.mode = MODE_SMALL;
    s.slime.sub = SUB_MORPH;
    s.slime.qmarks_on = true;
    s.slime.qmark_gone = 0b010; // el del centro ya se parrio
    let q = of_kind(&shapes(&s), 4.0);
    assert_eq!(q.len(), 2);
    for (shape, i) in q.iter().zip([0usize, 2]) {
        let (x, y) = qmark_center(&s, i);
        assert_eq!(*shape, [4.0, x, y, QMARK_RADIUS, 0.0, 0.0]);
    }
    s.slime.qmarks_on = false;
    assert!(of_kind(&shapes(&s), 4.0).is_empty());
}

#[test]
fn slime_debug_shapes_follow_tombstone_smash() {
    let mut s = fresh(13);
    s.slime.mode = MODE_TOMB;
    s.slime.body_exploded = true;
    s.slime.tomb_y = SLIME_BOSS_Y;
    // Golpe en la ventana de dano y sin receptor (Disable @0.125 .. Enable @0.5): solo rojo, en TOMB_CLIPS[2].
    s.slime.tomb_smash_timer = 0.3;
    s.slime.tomb_damage = true;
    let sh = shapes(&s);
    let (cx, cy, r) = hurtbox_circle(&s);
    assert_eq!(sh, vec![[3.0, cx, cy, r, 0.0, 0.0]]);
    // Misma ventana sin dealDamage: collider gris (ni dana ni recibe).
    s.slime.tomb_damage = false;
    assert_eq!(shapes(&s), vec![[5.0, cx, cy, r, 0.0, 0.0]]);
    // Despues de EnableDamageReceiver: solo recibe disparos.
    s.slime.tomb_smash_timer = 0.6;
    let (cx, cy, r) = hurtbox_circle(&s);
    assert_eq!(shapes(&s), vec![[0.0, cx, cy, r, 0.0, 0.0]]);
    // El BigSlime aplastado sigue tocando (r 160) hasta Explode().
    s.slime.body_exploded = false;
    let big = of_kind(&shapes(&s), 3.0);
    assert_eq!(big, vec![[3.0, s.enemy.x, s.enemy.y + 130.0, 160.0, 0.0, 0.0]]);
}
