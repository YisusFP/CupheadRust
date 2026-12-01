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
pub const QMARK_POS: [(f32, f32); 3] = [(-209.0, 226.4), (0.0, 403.0), (209.0, 226.4)];
pub const QMARK_RADIUS: f32 = 28.0;

pub fn qmark_active(state: &GameState, i: usize) -> bool {
    let s = &state.slime;
    i < 3 && s.mode != MODE_TOMB && s.sub == SUB_MORPH && s.qmarks_on && (s.qmark_gone & (1u8 << i)) == 0
}

pub fn qmark_center(state: &GameState, i: usize) -> (f32, f32) {
    (state.enemy.x + QMARK_POS[i].0, state.ground_y + QMARK_POS[i].1)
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
        state.sfx_flags |= SFX_PARRY;
        state.slime.qmark_gone |= 1u8 << i;
        state.parry_timer = 0.0;
        state.parry_ready = true;
        state.parries_count = state.parries_count.saturating_add(1);
        state.grounded = false;
        state.jump_holding = false;
        state.y_norm = PARRY_POWER;
        state.hitstop_timer = HITSTOP_TIME;
        state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
        if state.super_meter >= SUPER_METER_MAX {
            state.sfx_flags |= SFX_PARRY_FULL;
        } else {
            state.sfx_flags |= SFX_PARRY_POWER;
        }
        crate::vfx::spawn_vfx(state, VFX_PARRY, 0, cx, cy, 0.0, 0.0, 0.0, 0.0, 1);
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
