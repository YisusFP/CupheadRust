//! Paso de los proyectiles normales (Spread/Charge en ShotPool, Bouncer, Boomerang y Homing).
use super::*;

pub(super) fn step_pool(state: &mut GameState, dt: f32) {
    let expired = ws(state).pool.update(dt);
    // Same effect order, without copying 64 shots every tick.
    for (word, mut bits) in expired.into_iter().enumerate() {
        while bits != 0 {
            let i = word * 32 + bits.trailing_zeros() as usize;
            bits &= bits - 1;
            let b = ws_ref(state).pool.shots[i];
            if b.radius != 24.0 && b.large && !b.ex {
                super::super::sfx::emit(state, super::super::sfx::WSFX_CHARGE_IMPACT);
            }
            let k = if b.radius != 24.0 {
                if b.large { super::super::fx::FX_CHARGE_DIE_FULL } else { super::super::fx::FX_CHARGE_DIE }
            } else if b.large {
                super::super::fx::FX_SPREAD_DIST_LARGE
            } else {
                super::super::fx::FX_SPREAD_DIST
            };
            super::super::fx::push(state, k, b.x, b.y, crate::math::atan2f(b.vy, b.vx).to_degrees());
        }
    }
    let mut batch = None;
    let mut forest_batch = None;
    #[cfg(target_os = "psp")]
    let sample = state.level_id == LEVEL_TREE && crate::weapons::probe::sampling();
    for i in 0..super::super::kinds::MAX_SHOTS {
        let s = ws(state).pool.shots[i];
        if !s.active {
            continue;
        }
        // Separar los tipos en la auditoria aunque compartan el mismo pool.
        let death_kind = if s.ex { 6 } else if s.radius == 24.0 { 0 } else { 5 };
        let floor_y = arena_floor_y(state);
        // CollisionDeath con el suelo (los hijos del Spread EX y Charge cargado agachado no chocan con el suelo)
        let tree_spread = state.level_id == LEVEL_TREE && death_kind == 0;
        #[cfg(target_os = "psp")]
        let before = if tree_spread && sample { crate::weapons::probe::now() } else { 0 };
        let ground = !s.ex
            && !s.ignore_ground
            && if tree_spread {
                batch.get_or_insert_with(crate::levels::tree::projectiles::Batch::default)
                    .hits(state, s.x, s.y, s.radius)
            } else if state.level_id == crate::types::LEVEL_FOREST && death_kind == 0 {
                forest_batch.get_or_insert_with(crate::levels::forest::projectiles::Batch::default)
                    .hits(state, s.x, s.y, s.radius)
            } else if crate::levels::is_platforming(state.level_id) {
                crate::levels::platforming_hits_solid(state, s.x, s.y, s.radius)
            } else {
                s.y - s.radius <= floor_y
            };
        #[cfg(target_os = "psp")]
        let middle = if tree_spread && sample { crate::weapons::probe::now() } else { 0 };
        // Cebolla y Zanahoria usan CircleCollider2D. Conservar el recorrido
        // normal para la colision con secundarios y los demas niveles.
        let charged = !s.ex && s.radius != 24.0 && s.large;
        let round_boss = charged && state.level_id == LEVEL_VEGGIES && state.enemy.phase != 0;
        let mut hit = false;
        if round_boss && state.hp > 0 && !state.level_won && boss_hitbox_active(state) {
            let (x, y, r, _) = boss_hurtbox(&state.enemy);
            if crate::weapons::kinds::charge::full_circle_hit(&s, dt, x, y, r) {
                hit = damage_boss(state, s.damage, true, true);
            }
        }
        // No volver a probar la caja animada con los tres circulos antiguos.
        let probe = |state: &mut GameState, x, y| {
            if round_boss {
                state.hp > 0 && !state.level_won && hit_secondary(state, x, y, s.radius, s.damage, false)
            } else {
                hit_boss(state, x, y, s.radius, s.damage, s.ex)
            }
        };
        hit = hit || probe(state, s.x, s.y);
        #[cfg(target_os = "psp")]
        if tree_spread && sample {
            crate::weapons::probe::record(before, middle);
        }
        if !hit && charged {
            let sp = crate::math::sqrtf(s.vx * s.vx + s.vy * s.vy);
            if sp > 1.0 {
                let (ux, uy) = (s.vx / sp, s.vy / sp);
                hit = probe(state, s.x + ux * 20.0, s.y + uy * 20.0)
                    || probe(state, s.x - ux * 20.0, s.y - uy * 20.0);
            }
        }
        if ground || hit {
            ws(state).pool.shots[i].active = false;
            record_death(state, death_kind, s.x, s.y);
            // BasicProjectile.OnCollisionDie: contra un DamageReceiver suena el golpe; contra el suelo, el fallo.
            // WeaponChargeProjectile.Die: el disparo cargado suena su impacto.
            if !s.ex {
                super::super::sfx::emit(
                    state,
                    if ground { super::super::sfx::WSFX_MISS } else { super::super::sfx::WSFX_SHOOT_HIT },
                );
            }
            if s.radius != 24.0 && s.large && !s.ex {
                super::super::sfx::emit(state, super::super::sfx::WSFX_CHARGE_IMPACT);
            }
            let k = if s.ex {
                super::super::fx::FX_SPREAD_EX_DIE
            } else if s.radius != 24.0 {
                if s.large { super::super::fx::FX_CHARGE_DIE_FULL } else { super::super::fx::FX_CHARGE_DIE }
            } else if s.large {
                super::super::fx::FX_SPREAD_HIT_LARGE
            } else {
                super::super::fx::FX_SPREAD_HIT
            };
            super::super::fx::push(state, k, s.x, s.y, crate::math::atan2f(s.vy, s.vx).to_degrees());
        } else if !on_screen(state, s.x, s.y, SCREEN_PAD) {
            // AbstractProjectile.Destroy se difiere al final del cuadro. ShotCapture
            // todavia ve la posicion de salida, pero no hay impacto ni otro tick.
            record_death(state, death_kind, s.x, s.y);
            ws(state).pool.shots[i].active = false;
        }
    }
}

pub(super) fn step_bouncers(state: &mut GameState, dt: f32) {
    let is_plat = crate::levels::is_platforming(state.level_id);
    let floor_y = if is_plat { -10000.0 } else { arena_floor_y(state) + BOUNCER_BASIC_RADIUS };
    for i in 0..super::super::loadout::MAX_BOUNCERS {
        let mut b = ws(state).bouncers[i];
        if !b.active {
            continue;
        }
        // HitGround llega por el CircleCollider2D (radio 20) contra el suelo: Steam 180552 f20 rebota con el centro
        // en -230.58 (borde -250.58), no con el centro en el suelo.
        bouncer::update(&mut b, floor_y, dt);
        if is_plat
            && b.active
            && b.vy < 0.0
            && b.freeze <= 0.0
            && crate::levels::platforming_hits_solid(state, b.x, b.y, BOUNCER_BASIC_RADIUS)
        {
            bouncer::hit_ground(&mut b);
        }
        if !b.active {
            // se acabaron los rebotes: anim_bouncer_basic_death
            super::super::fx::push(state, super::super::fx::FX_BOUNCER_DIE, b.x, b.y, 0.0);
        }
        // WeaponBouncerProjectile: fuera de ContainsPoint(150, 100) y tambien 300 px mas abajo
        let off = !on_screen(state, b.x, b.y, SCREEN_PAD) && !on_screen(state, b.x, b.y - 300.0, SCREEN_PAD);
        if b.active && hit_boss(state, b.x, b.y, BOUNCER_BASIC_RADIUS, bouncer::DAMAGE, false) {
            b.active = false;
            record_death(state, 1, b.x, b.y);
            super::super::fx::push(state, super::super::fx::FX_BOUNCER_DIE, b.x, b.y, 0.0);
        } else if b.active && off {
            b.active = false;
        }
        ws(state).bouncers[i] = b;
    }
}

pub(super) fn step_boomerangs(state: &mut GameState, dt: f32) {
    // basic_cr / move_cr: coroutine con WaitForFixedUpdate (Steam 180758 f1635: en el parry el tramo recto no avanza
    // y los tramos con easing solo recolocan con el t que ya llevaban).
    let dt = if ws_ref(state).coroutine_paused { 0.0 } else { dt };
    for i in 0..super::super::loadout::MAX_BOOMERANGS {
        let mut b = ws(state).boomerangs[i];
        if !b.active {
            continue;
        }
        boomerang::update(&mut b, dt);
        let off = b.stage == 2 && !on_screen(state, b.x, b.y, SCREEN_PAD); // headedOffscreen
        if hit_projectile(state, b.x, b.y, BOOMERANG_BASIC_RADIUS, boomerang::DAMAGE, false, true) {
            b.active = false;
            record_death(state, 2, b.x, b.y);
            super::super::sfx::emit(state, super::super::sfx::WSFX_SHOOT_HIT);
            super::super::fx::push(state, super::super::fx::FX_BOOMERANG_DIE, b.x, b.y, 0.0);
        } else if off {
            b.active = false;
        }
        ws(state).boomerangs[i] = b;
    }
}

pub(super) fn step_homings(state: &mut GameState, dt: f32) {
    let is_plat = crate::levels::is_platforming(state.level_id);
    let floor_y = arena_floor_y(state);
    let (t, n) = homing_targets(state);
    for i in 0..super::super::loadout::MAX_HOMINGS {
        let mut h = ws(state).homings[i];
        if !h.active {
            continue;
        }
        homing::update(&mut h, &t[..n], dt);
        // UpdateHoming: ContainsPoint(position, destroyPadding) con destroyPadding 50 (Level_Weapon_Homing_Basic.prefab).
        // CollisionDeath.PlayerProjectileDefault: tambien muere en el suelo (Steam 180243 f3736, y -261).
        let r = if h.small { HOMING_BASIC_RADIUS * 0.8 } else { HOMING_BASIC_RADIUS };
        let on_ground =
            if is_plat { crate::levels::platforming_hits_solid(state, h.x, h.y, r) } else { h.y - r <= floor_y };
        if !on_screen(state, h.x, h.y, HOMING_DESTROY_PAD) {
            h.active = false;
        } else if on_ground || hit_boss(state, h.x, h.y, r, homing::DAMAGE, false) {
            h.active = false;
            record_death(state, 3, h.x, h.y);
            // OnCollisionDie (golpe o choque sin DamageReceiver) + Die() que siempre suena el fallo
            super::super::sfx::emit(
                state,
                super::super::sfx::WSFX_MISS
                    | if on_ground { super::super::sfx::WSFX_HOMING_IMPACT } else { super::super::sfx::WSFX_SHOOT_HIT },
            );
            super::super::fx::push(state, super::super::fx::FX_HOMING_DIE, h.x, h.y, h.rotation);
        }
        ws(state).homings[i] = h;
    }
}
