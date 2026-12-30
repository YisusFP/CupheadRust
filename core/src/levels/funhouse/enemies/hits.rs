//! Balas del jugador, parry y contacto (ganchos de levels::hooks).

use super::*;
use crate::levels::funhouse::game::{game, game_ref, try_switch};

/// Bala del jugador (circulo) contra los colliders con tag Enemy; guarda el blanco.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let en = &mut game(state).en;
    let c = (cx, cy, r);
    let touch = |o: (f32, f32, f32)| {
        let (dx, dy) = (cx - o.0, cy - o.1);
        dx * dx + dy * dy <= (r + o.2) * (r + o.2)
    };
    let found = en
        .ducks
        .ducks
        .iter()
        .position(|d| {
            d.on && d.dead_t < 0.0
                && (touch(ducks::circle(d)) || (d.kind == ducks::D_BIG && circle_box(c, ducks::big_body(d))))
        })
        .map(|i| (T_DUCK, i))
        .or_else(|| {
            en.rockets
                .list
                .iter()
                .position(|k| k.on && (touch(k.wheel()) || circle_box(c, k.body())))
                .map(|i| (T_ROCKET, i))
        })
        .or_else(|| en.jacks.list.iter().position(|j| j.on && touch((j.x, j.y, jack::RADIUS))).map(|i| (T_JACK, i)))
        .or_else(|| {
            let mut it = en.boxes.list.iter().enumerate();
            it.position(|(k, b)| jackbox::head(b, k).is_some_and(|h| circle_box(c, h))).map(|i| (T_JACKBOX, i))
        })
        .or_else(|| {
            let mut it = en.tubas.list.iter().enumerate();
            it.position(|(k, s)| s.st < tuba::TS_DYING && tuba::body(s, k).is_some_and(|h| circle_box(c, h)))
                .map(|i| (T_TUBA, i))
        })
        .or_else(|| {
            (0..2).find(|&k| en.walls.list[k].st == wall::W_LOCKED && touch(wall::circle(k))).map(|i| (T_WALL, i))
        })
        .or_else(|| {
            let mut it = en.cannons.list.iter().enumerate();
            it.position(|(k, s)| {
                let p = cannon::pos(s, k);
                touch((p.0, p.1, cannon::RADIUS))
            })
            .map(|i| (T_CANNON, i))
        });
    let (kind, idx) = found.unwrap_or((T_NONE, 0));
    en.last_kind = kind;
    en.last_idx = idx as u8;
    if kind == T_CANNON {
        en.flash.hit(kind, idx as u8);
    }
    kind != T_NONE
}

pub fn target_damageable(state: &GameState) -> bool {
    !matches!(game_ref(state).en.last_kind, T_NONE | T_CANNON)
}

/// OnDamageTaken: Health -= damage; Die() al llegar a 0.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let g = game(state);
    let en = &mut g.en;
    let i = en.last_idx as usize;
    let mut killed = false;
    en.flash.hit(en.last_kind, en.last_idx);
    match en.last_kind {
        T_DUCK => {
            let d = &mut en.ducks.ducks[i];
            d.hp -= dmg;
            if d.hp <= 0.0 && d.on && d.dead_t < 0.0 {
                ducks::kill(d, &mut en.sfx, &mut en.fx);
                killed = true;
            }
        }
        T_ROCKET => {
            let r = &mut en.rockets.list[i];
            r.hp -= dmg;
            if r.hp <= 0.0 && r.on {
                r.explode(&mut en.sfx, &mut en.fx);
                killed = true;
            }
        }
        T_JACK => {
            let j = &mut en.jacks.list[i];
            j.hp -= dmg;
            if j.hp <= 0.0 && j.on {
                j.die(&mut en.sfx, &mut en.fx);
                killed = true;
            }
        }
        T_JACKBOX => {
            // Die() solo marca justDied; OnDamageTaken igual rompe el rango pacifista
            let b = &mut en.boxes.list[i];
            b.hp -= dmg;
            if b.hp <= 0.0 {
                b.hit = true;
                killed = true;
            }
        }
        T_TUBA => {
            let s = &mut en.tubas.list[i];
            s.hp -= dmg;
            if s.hp <= 0.0 && s.st < tuba::TS_DYING {
                tuba::die(s);
                en.sfx |= SFX_TUBA_DEATH;
                killed = true;
            }
        }
        T_WALL => {
            let w = &mut en.walls.list[i];
            w.hp -= dmg;
            w.hurt();
            if w.hp <= 0.0 && w.st == wall::W_LOCKED {
                wall::die(state, i);
                killed = true;
            }
        }
        _ => {}
    }
    if killed {
        game(state).pacifist_run = false;
    }
}

/// Parry: interruptores de gravedad, pato rosa y Jack rosa.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    // combat.rs calcula la caja hacia arriba desde los pies
    let cy = if game_ref(state).reversed { 2.0 * state.y - player_cy } else { player_cy };
    if try_switch(state, cy) {
        return true;
    }
    let px = state.x;
    let touch = |o: (f32, f32, f32)| {
        let (dx, dy) = (px - o.0, cy - o.1);
        dx * dx + dy * dy <= (PARRY_RADIUS + o.2) * (PARRY_RADIUS + o.2)
    };
    let en = &mut game(state).en;
    let at = if let Some(d) =
        en.ducks.ducks.iter_mut().find(|d| d.on && d.kind == ducks::D_PINK && touch(ducks::circle(d)))
    {
        // AbstractPlatformingLevelEnemy.OnParry: Die()
        ducks::kill(d, &mut en.sfx, &mut en.fx);
        let c = ducks::circle(d);
        (c.0, c.1)
    } else if let Some(j) = en.jacks.list.iter_mut().find(|j| j.on && j.pink && touch((j.x, j.y, jack::RADIUS))) {
        j.die(&mut en.sfx, &mut en.fx);
        (j.x, j.y)
    } else {
        return false;
    };
    crate::levels::common::do_parry(state, at.0, at.1);
    true
}

/// DamageDealer de enemigos, proyectiles y bloqueos de boca.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    let cy = if g.reversed { 2.0 * state.y - py } else { py };
    let p = (px, cy, hw, hh);
    let en = &g.en;
    let ball = |x: f32, y: f32, r: f32| circle_box((x, y, r), p);
    let boxed = |b: (f32, f32, f32, f32)| box_box(b, p);
    let mouths = (0..super::super::motor::COL_CAM_LEFT).any(|i| {
        // BasicDamageDealingObject de los BlockageMouth (grupos arriba / abajo de cada pared)
        let grp = super::super::scene_gen::GROUPS[i];
        if grp == 0 || (grp - 1) % 4 > 1 || !super::super::motor::enabled(g, i) {
            return false;
        }
        let c = super::super::motor::world_col(g, i);
        boxed((c.cx, c.cy, c.hw + 2.0, c.hh + 2.0))
    });
    mouths
        || en.ducks.cars.iter().any(|c| c.on && boxed(c.body()))
        || en.ducks.ducks.iter().any(|d| {
            let c = ducks::circle(d);
            d.on && d.dead_t < 0.0 && (ball(c.0, c.1, c.2) || (d.kind == ducks::D_BIG && boxed(ducks::big_body(d))))
        })
        || en.rockets.list.iter().any(|r| {
            let w = r.wheel();
            r.on && (ball(w.0, w.1, w.2) || boxed(r.body()))
        })
        || en.jacks.list.iter().any(|j| j.on && ball(j.x, j.y, jack::RADIUS))
        || en.boxes.list.iter().enumerate().any(|(k, b)| jackbox::head(b, k).is_some_and(boxed))
        || en.boxes.shots.iter().any(|s| s.on && ball(s.x, s.y, jackbox::SHOT_R))
        || en.cannons.list.iter().enumerate().any(|(k, s)| {
            let c = cannon::pos(s, k);
            ball(c.0, c.1, cannon::RADIUS)
        })
        || en.cannons.stars.iter().any(|s| s.on && ball(s.x, s.y, cannon::SHOT_R))
        || en.tubas.list.iter().enumerate().any(|(k, s)| s.st < tuba::TS_DYING && tuba::body(s, k).is_some_and(boxed))
        || en.tubas.notes.iter().any(|n| n.on && boxed(tuba::note_box(n)))
        || en.walls.kisses.iter().any(|s| s.on && ball(s.x, s.y, wall::KISS_R))
        || en.walls.list.iter().enumerate().any(|(k, w)| wall::tongue(w, k).is_some_and(boxed))
}
