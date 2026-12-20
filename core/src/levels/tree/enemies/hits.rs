//! Balas del jugador, parry y contacto con los enemigos del arbol (ganchos de levels::hooks).

use super::*;

fn circle_circle(a: (f32, f32, f32), b: (f32, f32, f32)) -> bool {
    let (dx, dy) = (a.0 - b.0, a.1 - b.1);
    dx * dx + dy * dy <= (a.2 + b.2) * (a.2 + b.2)
}

/// Bala del jugador (circulo) contra los colliders con tag Enemy; guarda el blanco.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let en = &mut game(state).en;
    let mut found = (T_NONE, 0usize);
    for (i, (w, d)) in en.woodpeckers.iter().zip(WOODPECKERS.iter()).enumerate() {
        if found.0 == T_NONE && !w.gone && woodpecker::touches_box(w, d, cx, cy, r, r) {
            found = (T_WOODPECKER, i);
        }
    }
    // En el arnes las muertes de los escarabajos salen de Steam (BEETLE_SYNC): las balas de Rust no los tocan.
    let synced = {
        #[cfg(test)]
        {
            BEETLE_SYNC.with(|c| c.get()).is_some()
        }
        #[cfg(not(test))]
        {
            false
        }
    };
    for (i, (b, d)) in en.beetles.iter().zip(BEETLES.iter()).enumerate() {
        if found.0 == T_NONE && !synced && b.col_on && circle_circle((cx, cy, r), beetle::circle(b, d)) {
            found = (T_BEETLE, i);
        }
    }
    if found.0 == T_NONE
        && let Some(i) = ladybugs::bullet(en, (cx, cy, r))
    {
        found = (T_LADYBUG, i);
    }
    if found.0 == T_NONE
        && let Some(b) = dragonfly::bounds(&en.dragonfly)
    {
        let (nx, ny) = (cx.clamp(b.0 - b.2, b.0 + b.2), cy.clamp(b.1 - b.3, b.1 + b.3));
        if (cx - nx) * (cx - nx) + (cy - ny) * (cy - ny) <= r * r {
            found = (T_DRAGONFLY, 0);
        }
    }
    if found.0 == T_NONE {
        match log_level::bullet(en, (cx, cy, r)) {
            (_, Some(i)) => found = (T_LOG, i),
            (true, None) => found = (T_LOG, 255),
            _ => {}
        }
    }
    en.last_kind = found.0;
    en.last_idx = found.1 as u8;
    found.0 != T_NONE
}

/// DamageReceiver del blanco: el del Woodpecker esta apagado (Start); el escarabajo recibe dano.
pub fn target_damageable(state: &GameState) -> bool {
    let en = &game_ref(state).en;
    en.last_kind == T_BEETLE
        || en.last_kind == T_LADYBUG
        || en.last_kind == T_DRAGONFLY
        || (en.last_kind == T_LOG && en.last_idx != 255)
}

/// OnDamageTaken: Health -= damage y Die() al llegar a 0. (El multiplicador del amuleto viene desde weapons/hits.)
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let en = &mut game(state).en;
    let mut enemy_killed = false;
    if en.last_kind == T_BEETLE {
        let b = &mut en.beetles[en.last_idx as usize];
        b.hp -= dmg;
        if b.hp <= 0.0 {
            beetle::die(b);
            en.sfx |= SFX_BEETLE_DEATH;
            enemy_killed = true;
        }
    }
    #[cfg(test)]
    if LOG_DAMAGE.with(|c| c.get()).is_some() {
        if enemy_killed {
            game(state).pacifist_run = false;
        }
        return; // en el arnes el dano a los troncos y a las mariquitas sale de las filas H de Steam
    }
    if en.last_kind == T_LADYBUG {
        let lb = &mut en.ladybugs[en.last_idx as usize];
        let was_active = lb.active;
        ladybugs::damage(lb, dmg);
        if was_active && !lb.active {
            enemy_killed = true;
        }
    }
    let mut unlock_cam = false;
    if en.last_kind == T_DRAGONFLY {
        unlock_cam = dragonfly::damage(&mut en.dragonfly, dmg);
        if unlock_cam {
            enemy_killed = true;
        }
    }
    if en.last_kind == T_LOG && en.last_idx != 255 {
        let i = en.last_idx as usize;
        if logs::damage(&mut en.handlers[i], &LOG_HANDLERS[i], dmg) {
            enemy_killed = true;
        }
    }
    if enemy_killed {
        game(state).pacifist_run = false;
    }
    if unlock_cam {
        game(state).cam.locked = false;
    }
}
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    #[cfg(test)]
    if PARRY_FROM_TRACE.with(|c| c.get()) {
        return false;
    }
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    let px = state.x;
    let meter = state.super_meter;
    let parries = state.parries_count;
    let whetstone = crate::weapons::loadout::ws(state).whetstone_used;
    let (kind, x, y) = {
        let en = &mut game(state).en;
        if let Some((x, y)) = log_level::parry(en, px, player_cy, PARRY_RADIUS)
            .or_else(|| ladybugs::parry(en, px, player_cy, PARRY_RADIUS))
        {
            (0u8, x, y)
        } else if let Some((x, y)) = butterfly::parry(&mut en.butterflies, px, player_cy, PARRY_RADIUS) {
            (2u8, x, y)
        } else {
            return false;
        }
    };
    crate::levels::common::do_parry(state, x, y);
    if kind == 2 {
        // ParrySwitch: sin stats.OnParry() (no meter, no SFX power/full, no parries_count, no whetstone_used).
        state.super_meter = meter;
        state.parries_count = parries;
        crate::weapons::loadout::ws(state).whetstone_used = whetstone;
        state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    }
    true
}
/// Contacto de los colliders de los enemigos con la caja del jugador (DamageDealer de AbstractPlatformingLevelEnemy).
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let en = &game_ref(state).en;
    let circle_box = |c: (f32, f32, f32)| {
        let (nx, ny) = (c.0.clamp(px - hw, px + hw), c.1.clamp(py - hh, py + hh));
        (c.0 - nx) * (c.0 - nx) + (c.1 - ny) * (c.1 - ny) <= c.2 * c.2
    };
    en.woodpeckers.iter().zip(WOODPECKERS.iter()).any(|(w, d)| !w.gone && woodpecker::touches_box(w, d, px, py, hw, hh))
        || en.beetles.iter().zip(BEETLES.iter()).any(|(b, d)| b.col_on && circle_box(beetle::circle(b, d)))
        || log_level::hits_player(en, (px, py, hw, hh))
        || ladybugs::hits_player(en, (px, py, hw, hh))
        || dragonfly::bounds(&en.dragonfly)
            .is_some_and(|b| (b.0 - px).abs() <= b.2 + hw && (b.1 - py).abs() <= b.3 + hh)
        || en.df_shots.iter().any(|s| s.active() && df_shot::touches(s, (px, py, hw, hh)))
}
