//! Balas del jugador, parry y contacto con los enemigos (ganchos de levels::hooks).
use super::*;

#[cfg(test)]
std::thread_local! {
    /// Repeticion de trazas: el parry sale de la traza y try_parry no toca nada.
    pub static PARRY_FROM_TRACE: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

const T_NONE: u8 = 0;
const T_RUNNER: u8 = 1;
const T_BALLOON: u8 = 2;
const T_MAGICIAN: u8 = 3;
const T_CANNON: u8 = 4;
/// `last_idx` = mastil * 16 + muneco.
const T_POLE: u8 = 5;
const T_PRETZEL: u8 = 6;
const T_ARCADE: u8 = 7;
const T_HOTDOG: u8 = 8;

type Rect = (f32, f32, f32, f32);

/// Primer collider con DamageReceiver que cumple `circle` o `rect`.
fn find(g: &ForestGame, circle: impl Fn((f32, f32, f32)) -> bool, rect: impl Fn(Rect) -> bool) -> (u8, usize) {
    let en = &g.en;
    if let Some(i) = en.balloons.iter().position(|b| b.active && circle(b.circle())) {
        return (T_BALLOON, i);
    }
    if let Some(i) = en.runners.iter().position(|r| r.body().is_some_and(&rect)) {
        return (T_RUNNER, i);
    }
    if let Some(i) = en.magicians.iter().position(|m| m.circle().is_some_and(&circle)) {
        return (T_MAGICIAN, i);
    }
    for (h, bots) in en.bots.iter().enumerate() {
        if let Some(i) = bots.iter().position(|b| b.body().is_some_and(&rect)) {
            return (T_POLE, h * 16 + i);
        }
    }
    if en.cannon.boxes().into_iter().any(&rect) {
        return (T_CANNON, 0);
    }
    if let Some(i) = (0..PRETZELS.len())
        .position(|i| en.pretzels[i].hp > 0.0 && rect(pretzel_box(i, &g.terrain.movers, en.pretzel_t)))
    {
        return (T_PRETZEL, i);
    }
    if en.arcade.body().is_some_and(&rect) {
        return (T_ARCADE, 0);
    }
    if en.hotdog.body().is_some_and(&rect) {
        return (T_HOTDOG, 0);
    }
    (T_NONE, 0)
}

/// Bala del jugador (circulo) contra los enemigos; guarda el blanco. Las campanas tienen su DamageReceiver apagado.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let (kind, idx) = find(
        g,
        |c| {
            let (dx, dy, rr) = (c.0 - cx, c.1 - cy, c.2 + r);
            dx * dx + dy * dy <= rr * rr
        },
        |b| util::circle_box(cx, cy, r, b.0, b.1, b.2, b.3),
    );
    g.en.last_kind = kind;
    g.en.last_idx = idx as u8;
    kind != T_NONE
}

pub fn target_damageable(state: &GameState) -> bool {
    game_ref(state).en.last_kind != T_NONE
}

/// OnDamageTaken: Health -= damage y Die() al llegar a 0. Toda baja quita el rango pacifista menos la del canon.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let g = game(state);
    let en = &mut g.en;
    let i = en.last_idx as usize;
    let take = |hp: &mut f32| {
        *hp -= dmg;
        *hp <= 0.0
    };
    let killed = match en.last_kind {
        T_RUNNER => {
            let k = take(&mut en.runners[i].hp);
            if k {
                runner::die(&mut en.runners[i]);
                en.sfx |= SFX_RUNNER_DEATH;
            }
            k
        }
        T_BALLOON => {
            let k = en.balloons[i].hit();
            en.sfx |= SFX_BALLOON_HIT;
            k
        }
        T_MAGICIAN => {
            let k = take(&mut en.magicians[i].hp);
            if k {
                en.magicians[i].kill();
                en.sfx |= SFX_GENERIC_DEATH;
            }
            k
        }
        T_POLE => {
            let k = take(&mut en.bots[i / 16][i % 16].hp);
            if k {
                pole::die(&mut en.handlers[i / 16], &mut en.bots[i / 16], i % 16, &mut en.sfx);
            }
            k
        }
        T_CANNON => {
            if cannon::damage(&mut en.cannon, dmg, &mut en.sfx) {
                en.blasts[blast::B_CANNON].start();
            }
            false
        }
        T_PRETZEL => {
            let k = take(&mut en.pretzels[i].hp);
            if k {
                en.sfx |= SFX_GENERIC_DEATH;
            }
            k
        }
        T_ARCADE => {
            let k = take(&mut en.arcade.hp);
            if k {
                arcade::die(&mut en.arcade, &mut en.sfx);
                en.blasts[blast::B_ARCADE].start();
            }
            k
        }
        T_HOTDOG => {
            let k = take(&mut en.hotdog.hp);
            if k {
                hotdog::die(&mut en.hotdog, &mut en.sfx);
                en.blasts[blast::B_HOTDOG].start();
            }
            k
        }
        _ => false,
    };
    if killed {
        g.terrain.pacifist_run = false;
    }
}

/// Parry: proyectiles rosas del canon y globos rosas (con carta) o una campana (rebote sin carta ni conteo).
pub fn try_parry(state: &mut GameState, cy: f32) -> bool {
    #[cfg(test)]
    if PARRY_FROM_TRACE.with(|c| c.get()) {
        return false;
    }
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    let px = state.x;
    let near = |c: (f32, f32, f32)| {
        let (dx, dy, r) = (c.0 - px, c.1 - cy, c.2 + PARRY_RADIUS);
        dx * dx + dy * dy <= r * r
    };
    let en = &mut game(state).en;
    if let Some(s) = en.shots.iter_mut().find(|s| s.alive() && s.pink() && near((s.x, s.y, shots::CANNON_R))) {
        let p = (s.x, s.y);
        s.free();
        crate::levels::common::do_parry(state, p.0, p.1);
        return true;
    }
    if let Some(b) = en.balloons.iter_mut().find(|b| b.can_parry() && near(b.circle())) {
        let p = b.circle();
        b.parried();
        crate::levels::common::do_parry(state, p.0, p.1);
        return true;
    }
    let Some(k) = (0..BELLS.len()).find(|&k| {
        let b = &en.bells[k];
        b.col_on() && near((b.m.x, b.m.y, BELLS[k].r))
    }) else {
        return false;
    };
    let p = (en.bells[k].m.x, en.bells[k].m.y);
    en.bells[k].off_t = 0.0;
    en.sfx |= SFX_BELL;
    // Bell.OnParry no llama a stats.OnParry(): sin carta, sin conteo y sin gastar la piedra de afilar
    let (meter, parries) = (state.super_meter, state.parries_count);
    let whetstone = crate::weapons::loadout::ws(state).whetstone_used;
    crate::levels::common::do_parry(state, p.0, p.1);
    state.super_meter = meter;
    state.parries_count = parries;
    crate::weapons::loadout::ws(state).whetstone_used = whetstone;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    true
}

/// Contacto de los enemigos, las bolas y los proyectiles con la caja del jugador.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    let me = (px, py, hw, hh);
    let (kind, _) = find(
        g,
        |c| util::circle_box(c.0, c.1, c.2, px, py, hw, hh),
        |b| util::box_box(b.0, b.1, b.2, b.3, px, py, hw, hh),
    );
    kind != T_NONE
        || g.en.runners.iter().any(|r| r.ball().is_some_and(|c| util::circle_box(c.0, c.1, c.2, px, py, hw, hh)))
        || g.en.shots.iter().any(|s| s.alive() && s.touches(me))
}
