// Mini-zanahorias (EnemyBullet kind 2) y su explosion (kind 4):
// VeggiesLevelCarrotHomingProjectile.cs + HomingProjectile.move_cr + LevelEnd.win_cr.
//
// Estados de kind 2 codificados en hp / death_delay:
// - viva:          hp > 0, death_delay = 0
// - muriendo:      0 >= hp > PARENT_DIED_HP, death_delay > 0 (dying_cr: 0.1s con homing y collider)
// - KO del padre:  hp = PARENT_DIED_HP. Collider apagado; sigue el homing durante death_delay
//                  (parentDied_cr: Random(0, 0.5)) y luego queda congelada: End() -> Die() no hace
//                  nada porque el collider ya esta apagado, y StopAllCoroutines corta move_cr.
use crate::math::{atan2f, cosf, sinf};
use crate::rng::next_rand;
use crate::types::*;

pub const PARENT_DIED_HP: f32 = -1000.0;

// anim_level_veggies_carrot_projectile_dead_a / _b: OnDieAnimationComplete @0.5417s / 0.375s
const DEAD_A_LEN: f32 = 13.0 / 24.0;
const DEAD_B_LEN: f32 = 9.0 / 24.0;

// LevelEnd.win_cr: OnLevelEnd() de todos los AbstractProjectile. Steam 203456/215735/215912:
// las mini-zanahorias lanzadas tras el KO explotan 140-142 frames despues de carrot_die.
pub const LEVEL_END_PROJECTILES: f32 = 141.0 / 60.0;

// Collider2D / hitBox activos (recibe balas, toca al jugador, muere en el suelo)
pub fn collider_on(eb: &EnemyBullet) -> bool {
    eb.kind == 2 && eb.hp > PARENT_DIED_HP
}

pub fn is_dying(eb: &EnemyBullet) -> bool {
    collider_on(eb) && eb.hp <= 0.0 && eb.death_delay > 0.0
}

// AbstractProjectile.Die(): RandomizeVariant() -> Dead_A o Dead_B. kind 4 guarda la variante en hp
// (0 = A, 1 = B); Steam muestra ambas (bomb_death_a y bomb_death_b).
pub fn explode(eb: &mut EnemyBullet, vfx_rng: &mut u32) {
    eb.kind = 4;
    eb.vx = 0.0;
    eb.vy = 0.0;
    eb.hp = (next_rand(vfx_rng) & 1) as f32;
    eb.death_delay = 0.0;
    eb.anim_time = 0.0;
}

pub fn explosion_done(eb: &EnemyBullet) -> bool {
    eb.anim_time >= if eb.hp >= 0.5 { DEAD_B_LEN } else { DEAD_A_LEN }
}

// HomingProjectile.move_cr: Slerp hacia el centro del jugador a homingRotation y homingMoveSpeed
fn steer(eb: &mut EnemyBullet, tx: f32, ty: f32, speed: f32, rotation: f32, dt: f32) {
    let cur_a = atan2f(eb.vy, eb.vx);
    let tgt_a = atan2f(ty - eb.y, tx - eb.x);
    let mut diff = tgt_a - cur_a;
    while diff > core::f32::consts::PI {
        diff -= core::f32::consts::TAU;
    }
    while diff < -core::f32::consts::PI {
        diff += core::f32::consts::TAU;
    }
    let new_a = cur_a + diff * (dt * rotation).min(1.0);
    eb.vx = cosf(new_a) * speed;
    eb.vy = sinf(new_a) * speed;
}

pub const STEP_MOVE: u8 = 0;
pub const STEP_EXPLODED: u8 = 1;
// Congelada tras el KO: no se mueve, pero vx/vy conservan la orientacion del sprite
pub const STEP_FROZEN: u8 = 2;

// Paso de homing de una mini-zanahoria (antes de aplicar vx/vy a la posicion).
pub fn step(eb: &mut EnemyBullet, difficulty: u8, tx: f32, ty: f32, vfx_rng: &mut u32, dt: f32) -> u8 {
    let p = crate::levels::veggies::carrot::props(difficulty);
    if !collider_on(eb) {
        if eb.death_delay > 0.0 {
            eb.death_delay -= dt;
            steer(eb, tx, ty, p.homing_speed, p.homing_rotation, dt);
            return STEP_MOVE;
        }
        return STEP_FROZEN;
    }
    if is_dying(eb) {
        eb.death_delay -= dt;
        if eb.death_delay <= 0.0 {
            explode(eb, vfx_rng);
            return STEP_EXPLODED;
        }
    }
    steer(eb, tx, ty, p.homing_speed, p.homing_rotation, dt);
    STEP_MOVE
}

// VeggiesLevelCarrot.die_cr -> OnDeathEvent -> VeggiesLevelCarrotHomingProjectile.OnDeath()
pub fn on_knockout(state: &mut GameState) {
    for eb in &mut state.enemy_bullets {
        if eb.active && eb.kind == 2 {
            eb.hp = PARENT_DIED_HP;
            eb.death_delay = (next_rand(&mut state.rng) % 501) as f32 * 0.001;
        }
    }
}

// OnLevelEnd() -> Die(): las mini-zanahorias con collider explotan; los anillos (BasicProjectile, sin
// OnDeathEvent) pasan a hypno_ring_die. Las congeladas por el KO no cambian.
pub fn level_end_projectiles(state: &mut GameState, dt: f32) {
    let prev = state.win_timer - dt;
    if !(prev < LEVEL_END_PROJECTILES && state.win_timer >= LEVEL_END_PROJECTILES) {
        return;
    }
    for i in 0..MAX_ENEMY_BULLETS {
        let mut eb = state.enemy_bullets[i];
        if !eb.active {
            continue;
        }
        if collider_on(&eb) {
            explode(&mut eb, &mut state.vfx_rng);
            state.enemy_bullets[i] = eb;
        } else if eb.kind == 3 {
            state.enemy_bullets[i].active = false;
            crate::vfx::spawn_vfx(state, VFX_CARROT_RING_DIE, 0, eb.x, eb.y, 0.0, 0.0, 0.0, 0.0, 1);
        }
    }
}
