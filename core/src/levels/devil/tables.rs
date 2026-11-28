// Colliders del Devil leidos de las tablas generadas desde los AnimationClip originales (colliders.rs).
// Ningun collider es fijo: el original los anima por fotograma (offset/tamano/radio/enabled).
use super::colliders::{DRAGON_ATTACK, DRAGON_OFFSETS, HEAD_CLIPS, SIT_CLIPS};
use super::*;

/// Circulo del diablo sentado (fase 1) en mundo, o None si su collider esta apagado en ese fotograma.
pub(super) fn sitting_circle(body_anim: u8, t: f32) -> Option<(f32, f32, f32)> {
    let clip = match body_anim {
        ANIM_IDLE => 0,
        ANIM_RAM_START => 1,
        ANIM_RAM_LOOP => 2,
        ANIM_RAM_END => 3,
        ANIM_SPIDER_START => 4,
        ANIM_SPIDER_LOOP => 5,
        ANIM_SPIDER_END => 6,
        ANIM_DRAGON_START => 7,
        ANIM_DRAGON_END => 8,
        ANIM_TRIDENT_START => 9,
        ANIM_TRIDENT_END => 10,
        // Clips con el collider apagado (Enabled=0) mientras la araña o el dragon salen.
        ANIM_DRAGON_LEFT | ANIM_DRAGON_RIGHT | ANIM_DRAGON_MID_L | ANIM_DRAGON_MID_R
        | ANIM_SPIDER_FALL | ANIM_SPIDER_SPLAT | ANIM_SPIDER_UP => return None,
        // Sin curvas de collider: Unity conserva el valor del reposo.
        _ => return SIT_CLIPS[0].rows.first().map(|c| (c.1, c.2, c.3)),
    };
    let c = SIT_CLIPS[clip].at(t);
    c.0.then_some((c.1, c.2, c.3))
}

/// Cajas (x, y, mitad_ancho, mitad_alto) de la cabeza gigante: BoxCollider2D raiz y CollisionChild.
pub(super) fn giant_boxes(d: &DevilState, t: f32) -> [Option<(f32, f32, f32, f32)>; 2] {
    let idx = match d.p3_head_anim {
        a @ P3_HEAD_INTRO..=P3_HEAD_CRY => (a - P3_HEAD_INTRO) as usize,
        P3_HEAD_DEAD => 13,
        _ => return [None, None],
    };
    let g = HEAD_CLIPS[idx].at(t);
    let hx = d.p3_head_x;
    [
        g.0.then_some((hx + g.1, g.2, g.3 * 0.5, g.4 * 0.5)),
        g.5.then_some((hx + g.6, g.7, g.8 * 0.5, g.9 * 0.5)),
    ]
}

/// Collider `i` del dragon (0..11) en mundo; los tamanos salen del clip dragon_morph_attack.
pub(super) fn dragon_box(d: &DevilState, i: usize) -> Option<(f32, f32, f32, f32)> {
    let (on, w, h) = DRAGON_ATTACK.at(d.dragon_timer).0[i];
    let facing = if d.dragon_left { 1.0 } else { -1.0 };
    let (ox, oy) = DRAGON_OFFSETS[i];
    on.then_some((d.dragon_x + ox * facing, d.dragon_y + oy, w * 0.5, h * 0.5))
}
