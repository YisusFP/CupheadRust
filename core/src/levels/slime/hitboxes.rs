// Extraido de mod.rs (sin cambios de logica).
use super::*;

// CircleCollider2D principal del cuerpo en este instante (animado por los clips: ver anim_cols.rs).
pub fn hurtbox_circle(state: &GameState) -> (f32, f32, f32) {
    anim_cols::current(state).circles[0]
}

pub fn vulnerable(state: &GameState) -> bool {
    if !state.enemy.alive || state.level_won {
        return false;
    }
    let s = &state.slime;
    // El BigSlime muriendo conserva su DamageReceiver hasta Explode(): Steam sigue restando vida durante
    // Death_Ground/Death_Loop (122534: 371.3 -> 267.3 entre 2544 y 2788) y ese dano ya cuenta para la lapida.
    if s.mode == MODE_TOMB && s.tomb_smash_timer > 0.0 {
        // anim_level_slime_tombstone_smash.anim: DisableDamageReceiver @0.125, EnableDamageReceiver @0.5.
        // El clip corre con su propio reloj mientras la lapida ya esta en la pasada siguiente.
        if (0.125..0.5).contains(&s.tomb_smash_timer) {
            return false;
        }
    }
    true
}

pub fn circle_hits(state: &GameState, cx: f32, cy: f32, r: f32) -> bool {
    anim_cols::current(state).hit_by_circle(cx, cy, r)
}

// Signos de interrogacion (Spiker): SlimeLevelQuestionMark hereda de AbstractProjectile (sin BasicProjectile),
// asi que OnCollisionPlayer nunca llama a damageDealer.DealDamage y CollisionDeath.Player es 0.
// Solo responden a OnParry; no hacen dano por contacto.
/// Posicion final (anim_level_slime_small_slime_transform.anim, 4.8333 s en adelante) de SpikerParent, (1), (2),
/// relativa al transform del slime (pies en el suelo). Antes, desde QuestionMarksOn (2.5 s) hasta 4.2917 s,
/// estan en QMARK_START; entre ambos tiempos suben con las curvas del clip (ver qmark_local).
/// Steam 155128/155411: Spiker (1) en (x, 66) = suelo + 313 y los laterales en (x +-156.2, suelo + 197).
pub const QMARK_POS: [(f32, f32); 3] = [(-209.0, 226.4), (0.0, 403.02), (209.0, 226.4)];
pub const QMARK_START: [(f32, f32); 3] = [(-156.2, 197.0), (0.0, 313.0), (156.2, 197.0)];
pub const QMARK_RADIUS: f32 = 28.0;
const QMARK_RISE: (f32, f32) = (4.2916665, 4.8333335);

pub fn qmark_active(state: &GameState, i: usize) -> bool {
    let s = &state.slime;
    i < 3 && s.mode != MODE_TOMB && s.sub == SUB_MORPH && s.qmarks_on && (s.qmark_gone & (1u8 << i)) == 0
}

/// Hermite de Unity entre dos claves (valor, pendiente).
fn hermite(t: f32, t0: f32, v0: f32, m0: f32, t1: f32, v1: f32, m1: f32) -> f32 {
    let d = t1 - t0;
    let u = ((t - t0) / d).clamp(0.0, 1.0);
    let (u2, u3) = (u * u, u * u * u);
    (2.0 * u3 - 3.0 * u2 + 1.0) * v0 + (u3 - 2.0 * u2 + u) * d * m0 + (-2.0 * u3 + 3.0 * u2) * v1 + (u3 - u2) * d * m1
}

/// m_LocalPosition de SpikerParent i en el tiempo `t` del clip Transform.
pub fn qmark_local(i: usize, t: f32) -> (f32, f32) {
    let (a, b) = (QMARK_START[i], QMARK_POS[i]);
    if t <= QMARK_RISE.0 {
        return a;
    }
    if t >= QMARK_RISE.1 {
        return b;
    }
    if i == 1 {
        // SpikerParent (1): 313 @4.2917 -> 430.1 @4.4167 (pendiente 515.1) -> 484.7 @4.625 -> 403.02 @4.8333
        let y = if t < 4.4166665 {
            hermite(t, QMARK_RISE.0, 313.0, 0.0, 4.4166665, 430.1, 515.09985)
        } else if t < 4.625 {
            hermite(t, 4.4166665, 430.1, 515.0998, 4.625, 484.7, 0.0)
        } else {
            hermite(t, 4.625, 484.7, 0.0, QMARK_RISE.1, 403.02, 0.0)
        };
        return (0.0, y);
    }
    // Laterales: claves con pendiente 0 en ambos extremos.
    let x = hermite(t, QMARK_RISE.0, a.0, 0.0, QMARK_RISE.1, b.0, 0.0);
    let y = hermite(t, QMARK_RISE.0, a.1, 0.0, QMARK_RISE.1, b.1, 0.0);
    (x, y)
}

/// Centro del signo en mundo: collider y pivote del sprite (Spiker esta en (0, 0) de su SpikerParent).
/// Los SpikerParent son hijos del slime, que se espeja con SetScale(facing == Right ? -1 : 1): mirando a la
/// derecha `Spiker` (0) queda a la derecha y `Spiker (2)` a la izquierda (Steam 171632: x 154 -> 310.2 y -2.2).
pub fn qmark_center(state: &GameState, i: usize) -> (f32, f32) {
    let (x, y) = qmark_local(i, state.slime.morph_timer);
    let mirror = if state.slime.facing > 0 { -1.0 } else { 1.0 };
    (state.enemy.x + x * mirror, state.ground_y + y)
}

/// Centros de los tres signos para `draw_slime_question_marks` (render_slime.cpp): el dibujo usa el mismo
/// punto que el parry. Devuelve cuantos escribio (0 fuera de Goopy).
#[unsafe(no_mangle)]
#[allow(clippy::not_unsafe_ptr_arg_deref)]
pub extern "C" fn slime_qmark_centers(state: *const GameState, out: *mut [f32; 2]) -> u32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_SLIME {
        return 0;
    }
    let buf = unsafe { core::slice::from_raw_parts_mut(out, 3) };
    for (i, c) in buf.iter_mut().enumerate() {
        let (x, y) = qmark_center(st, i);
        *c = [x, y];
    }
    3
}

// Parry sobre un signo: misma recompensa que parriar un proyectil (PlayerParryEffect).
pub fn try_parry_qmark(state: &mut GameState, player_cy: f32) -> bool {
    if state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }
    for i in 0..3 {
        if !qmark_active(state, i) {
            continue;
        }
        let (cx, cy) = qmark_center(state, i);
        let dx = cx - state.x;
        let dy = cy - player_cy;
        let reach = PARRY_RADIUS + QMARK_RADIUS;
        if dx * dx + dy * dy > reach * reach {
            continue;
        }
        state.slime.qmark_gone |= 1u8 << i;
        crate::levels::common::do_parry(state, cx, cy);
        return true;
    }
    false
}

// Dano al tocar: los CircleCollider2D del cuerpo (que en los clips de punetazo viajan con el puno) y el
// BoxCollider2D raiz del Big Slime durante el golpe; `ArmCollider` del slime pequeno es solo hurtbox
// (DamageReceiverChild), sin DamageDealer. Los signos de interrogacion solo se parrean (sin dano).
pub fn contact_hits_player(state: &GameState, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let s = &state.slime;
    if !state.enemy.alive || state.level_won {
        return false;
    }
    if s.mode == MODE_TOMB {
        let cols = anim_cols::current(state);
        // El BigSlime aplastado sigue tocando (DamageDealer sin condicion) hasta Explode() en y <= 70.
        if !s.body_exploded && cols.big_body_hits_player(px, py, phw, phh) {
            return true;
        }
        // La lapida solo dana con dealDamage (EnableDamageDealer @0.1667 .. Disable @0.4583 del clip Smash),
        // que corre mientras la maquina de estados ya esta en la pasada siguiente.
        if !s.tomb_damage {
            return false;
        }
        return cols.hits_player(px, py, phw, phh);
    }
    anim_cols::current(state).hits_player(px, py, phw, phh)
}
