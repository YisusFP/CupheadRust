//! Balas del jugador, parry y contacto con los enemigos de Rugged Ridge (ganchos de levels::hooks).
use super::*;
use util::{box_box, circle_box};

const T_NONE: u8 = 0;
const T_MINER: u8 = 1;
const T_SATYR: u8 = 2;
const T_MUDMAN: u8 = 3;
const T_DRAGON: u8 = 4;
const T_FLAMER: u8 = 5;
const T_FAN: u8 = 6;
const T_WALL: u8 = 7;
/// Tag "Enemy" sin DamageReceiver encendido (cuerpo del muro y ciclope): la bala muere ahi sin hacer dano.
const T_BLOCK: u8 = 8;

fn circles(a: (f32, f32, f32), b: (f32, f32, f32)) -> bool {
    let (dx, dy) = (a.0 - b.0, a.1 - b.1);
    dx * dx + dy * dy <= (a.2 + b.2) * (a.2 + b.2)
}

type Rect = (f32, f32, f32, f32);

/// Bala del jugador (circulo) contra los DamageReceiver encendidos; guarda el blanco.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let scroll = g.scroll();
    let en = &mut g.en;
    let hit = |b: Rect| circle_box(cx, cy, r, b.0, b.1, b.2, b.3);
    let found = None
        .or_else(|| en.miners.iter().position(|m| m.alive() && hit(m.bounds())).map(|i| (T_MINER, i)))
        .or_else(|| en.satyrs.iter().position(|e| e.active && e.col_on && hit(e.bounds())).map(|i| (T_SATYR, i)))
        .or_else(|| {
            en.muds.iter().position(|m| m.active && m.col_on && !m.dying && hit(m.bounds())).map(|i| (T_MUDMAN, i))
        })
        .or_else(|| en.dragons.iter().position(|d| d.active && circles((cx, cy, r), d.circle())).map(|i| (T_DRAGON, i)))
        .or_else(|| en.flamers.iter().position(|f| f.col_on && circles((cx, cy, r), f.circle())).map(|i| (T_FLAMER, i)))
        .or_else(|| (0..FANS.len()).find(|&i| !en.fans[i].dead && hit(fan::bounds(&en.fans[i], i))).map(|i| (T_FAN, i)))
        .or_else(|| {
            (0..WALLS.len()).find(|&i| wall::head(&en.walls[i], i, scroll).is_some_and(hit)).map(|i| (T_WALL, i))
        })
        .or_else(|| {
            let wall = (0..WALLS.len()).any(|i| wall::body(&en.walls[i], i, scroll).is_some_and(hit));
            (wall || cyclops::bounds(&en.cyclops).is_some_and(hit)).then_some((T_BLOCK, 0))
        });
    let (kind, idx) = found.unwrap_or((T_NONE, 0));
    en.last_kind = kind;
    en.last_idx = idx as u8;
    kind != T_NONE
}

/// DamageReceiver.enabled del ultimo blanco de `circle_hits`.
pub fn target_damageable(state: &GameState) -> bool {
    !matches!(game_ref(state).en.last_kind, T_NONE | T_BLOCK)
}

/// OnDamageTaken: Health -= damage; al llegar a 0, pacifistRun = false y Die().
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let g = game(state);
    let en = &mut g.en;
    let i = en.last_idx as usize;
    let hp = match en.last_kind {
        T_MINER => &mut en.miners[i].hp,
        T_SATYR => &mut en.satyrs[i].hp,
        T_MUDMAN => &mut en.muds[i].hp,
        T_DRAGON => &mut en.dragons[i].hp,
        T_FLAMER => &mut en.flamers[i].hp,
        T_FAN => &mut en.fans[i].hp,
        T_WALL => &mut en.walls[i].hp,
        _ => return,
    };
    if *hp <= 0.0 {
        return;
    }
    *hp -= dmg;
    if *hp > 0.0 {
        return;
    }
    match en.last_kind {
        T_MINER => {
            miner::die(&mut en.miners[i], i, &mut en.picks, &mut en.rng);
            en.sfx |= SFX_GENERIC_DEATH;
        }
        T_SATYR => {
            en.satyrs[i].active = false;
            en.sfx |= SFX_SATYR_DEATH;
        }
        T_MUDMAN => {
            en.muds[i].dying = true;
            en.sfx |= if en.muds[i].big == 1 { SFX_MUD_BIG_DEATH } else { SFX_MUD_DEATH };
        }
        T_DRAGON => dragon::die(&mut en.dragons[i], &mut en.sfx),
        T_FLAMER => flamer::deactivate(&mut en.flamers[i]),
        T_FAN => fan::die(&mut en.fans[i], &mut en.sfx),
        _ => wall::die(&mut en.walls[i], &mut en.sfx),
    }
    g.pacifist_run = false;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    let p = (state.x, player_cy, PARRY_RADIUS);
    let g = game(state);
    let scroll = g.scroll();
    let en = &mut g.en;
    if let Some(f) = en.fires.iter_mut().find(|f| f.active && f.pink && circles(p, (f.x, f.y, dragon::FIRE_R))) {
        f.active = false;
        let (x, y) = (f.x, f.y);
        crate::levels::common::do_parry(state, x, y);
        return true;
    }
    if let Some(o) = en.oils.iter_mut().find(|o| o.active && o.pink && circles(p, o.circle())) {
        o.active = false;
        let (x, y) = (o.x, o.y);
        crate::levels::common::do_parry(state, x, y);
        return true;
    }
    let face = (0..WALLS.len())
        .find(|&i| wall::head(&en.walls[i], i, scroll).is_some_and(|b| circle_box(p.0, p.1, p.2, b.0, b.1, b.2, b.3)));
    let Some(i) = face else { return false };
    let (x, y) = wall::head_pos(&en.walls[i], i, scroll);
    wall::parried(&mut en.walls[i]);
    // ParrySwitch: sin stats.OnParry() (ni cartas, ni contador, ni Whetstone gastado), como la mariposa del arbol
    let (meter, parries) = (state.super_meter, state.parries_count);
    let whetstone = crate::weapons::loadout::ws(state).whetstone_used;
    crate::levels::common::do_parry(state, x, y);
    state.super_meter = meter;
    state.parries_count = parries;
    crate::weapons::loadout::ws(state).whetstone_used = whetstone;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    true
}

/// Contacto con la caja del jugador (DamageDealer de cada enemigo y proyectil).
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    let scroll = g.scroll();
    let en = &g.en;
    let rect = |b: Rect| box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    let round = |c: (f32, f32, f32)| circle_box(c.0, c.1, c.2, px, py, hw, hh);
    en.miners.iter().any(|m| m.alive() && rect(m.bounds()))
        || en.picks.iter().any(|p| p.active && round((p.x, p.y, miner::PICK_R)))
        || en.satyrs.iter().any(|e| e.active && e.col_on && rect(e.bounds()))
        || en.muds.iter().any(|m| m.active && m.col_on && rect(m.bounds()))
        || en.dragons.iter().any(|d| d.active && round(d.circle()))
        || en.fires.iter().any(|f| f.active && round((f.x, f.y, dragon::FIRE_R)))
        || en.flamers.iter().any(|f| f.col_on && round(f.circle()))
        || en.fans.iter().enumerate().any(|(i, f)| !f.dead && rect(fan::bounds(f, i)))
        || en.walls.iter().enumerate().any(|(i, w)| wall::body(w, i, scroll).is_some_and(rect))
        || en.oils.iter().any(|o| o.active && round(o.circle()))
        || cyclops::bounds(&en.cyclops).is_some_and(rect)
}
