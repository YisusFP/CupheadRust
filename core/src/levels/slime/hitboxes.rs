// Extraido de mod.rs (sin cambios de logica).
use super::*;

// CircleCollider2D de scene_level_slime.unity (offset/radio por fase)
pub fn hurtbox_circle(state: &GameState) -> (f32, f32, f32) {
    let s = &state.slime;
    match s.mode {
        MODE_TOMB => (state.enemy.x, s.tomb_y + 170.0, 100.0),
        MODE_BIG => (state.enemy.x, state.enemy.y + 130.0, 160.0),
        _ => (state.enemy.x, state.enemy.y + 75.0, 80.0),
    }
}

pub fn vulnerable(state: &GameState) -> bool {
    if !state.enemy.alive || state.level_won {
        return false;
    }
    let s = &state.slime;
    if s.mode != MODE_TOMB && s.sub == SUB_DYING {
        return false; // cuerpo muriendo/morph: el timeline ya no otorga otra fase
    }
    if s.mode == MODE_TOMB && s.sub == TOMB_SMASH {
        // anim_level_slime_tombstone_smash.anim: DisableDamageReceiver @0.125, Enable @0.5
        let smash_t = s.timer - 0.475;
        if (0.125..=0.5).contains(&smash_t) {
            return false;
        }
    }
    true
}

pub fn circle_hits(state: &GameState, cx: f32, cy: f32, r: f32) -> bool {
    let (ex, ey, er) = hurtbox_circle(state);
    let dx = cx - ex;
    let dy = cy - ey;
    let rr = er + r;
    dx * dx + dy * dy < rr * rr
}

pub(super) fn circle_hits_player_box(cx: f32, cy: f32, r: f32, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let dx = ((cx - px).abs() - phw).max(0.0);
    let dy = ((cy - py).abs() - phh).max(0.0);
    dx * dx + dy * dy <= r * r
}

// Signos de interrogacion (Spiker): CircleCollider2D r=28 y DamageDealer con _canParry=1.
pub const QMARK_POS: [(f32, f32); 3] = [(-209.0, 226.4), (0.0, 403.0), (209.0, 226.4)];
pub const QMARK_RADIUS: f32 = 28.0;

pub fn qmark_active(state: &GameState, i: usize) -> bool {
    let s = &state.slime;
    i < 3
        && s.mode != MODE_TOMB
        && s.sub == SUB_MORPH
        && s.qmarks_on
        && (s.qmark_gone & (1u8 << i)) == 0
}

pub fn qmark_center(state: &GameState, i: usize) -> (f32, f32) {
    (state.enemy.x + QMARK_POS[i].0, state.ground_y + QMARK_POS[i].1)
}

pub fn qmark_hits_player(state: &GameState, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    for i in 0..3 {
        if !qmark_active(state, i) {
            continue;
        }
        let (cx, cy) = qmark_center(state, i);
        if circle_hits_player_box(cx, cy, QMARK_RADIUS, px, py, phw, phh) {
            return true;
        }
    }
    false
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

// El punetazo NO tiene hitbox extendida en la escena original: `ArmCollider` es un
// BoxCollider2D de 1x1 en (0,0) con DamageReceiverChild (hurtbox), no un DamageDealer.
// Solo el cuerpo (CircleCollider2D) y los signos de interrogacion danan al jugador.
pub fn contact_hits_player(state: &GameState, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let s = &state.slime;
    if !state.enemy.alive || state.level_won {
        return false;
    }
    if s.mode == MODE_TOMB {
        // La lapida solo dana durante el golpe (OnCollisionPlayer exige dealDamage).
        if s.sub != TOMB_SMASH || !s.tomb_damage {
            return false;
        }
        return (px - state.enemy.x).abs() < 280.0 + phw && py < SLIME_GROUND_Y + 200.0 + phh;
    }
    if qmark_hits_player(state, px, py, phw, phh) {
        return true;
    }
    let (ex, ey, er) = hurtbox_circle(state);
    circle_hits_player_box(ex, ey, er, px, py, phw, phh)
}
