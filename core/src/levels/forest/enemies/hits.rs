//! Ganchos de combate de los enemigos: balas del jugador (circle_hits + apply_damage), contacto con el jugador
//! (DamageDealer.NewEnemy en OnCollisionPlayer) y parry (Spiker, nubes rosas de la seta, mariposa rosa).
use super::super::game::{game, game_ref};
use super::acorn::*;
use super::data::*;
use super::ground::*;
use super::props::*;
use super::shooter::*;
use super::util::*;
use super::*;
use crate::types::*;

const T_NONE: u8 = 0;
const T_MAKER: u8 = 1;
const T_ACORN: u8 = 2;
const T_GROUND: u8 = 3;
const T_CHOMPER: u8 = 4;
const T_LOBBER: u8 = 5;
const T_MUSH: u8 = 6;
const T_SPIKER: u8 = 7;

fn circle_circle(ax: f32, ay: f32, ar: f32, bx: f32, by: f32, br: f32) -> bool {
    let (dx, dy) = (ax - bx, ay - by);
    dx * dx + dy * dy <= (ar + br) * (ar + br)
}

fn maker_box() -> (f32, f32, f32, f32) {
    (ACORN_MAKER.x, ACORN_MAKER.y + MAKER_OFF_Y, MAKER_HW, MAKER_HH)
}

// Filtro horizontal conservador antes de interpolar los colliders animados.
// Incluye giro del grunt (120 + 25), seta (60 + 40) y el margen de redondeo.
const GROUND_X: f32 = 160.0;
const MUSH_X: f32 = 101.0;

/// Bala del jugador (circulo) contra los colliders de los enemigos.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let cam = game_ref(state).cam;
    let en = &mut game(state).en;
    let mut found = (T_NONE, 0usize);
    let b = maker_box();
    if !en.maker.dying && circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
        found = (T_MAKER, 0);
    }
    for (i, a) in en.acorns.iter().enumerate() {
        if found.0 != T_NONE { break; }
        if !a.active || (cx - a.x).abs() > r + ACORN_R + 6.0 {
            continue;
        }
        let c = a.center();
        if circle_circle(cx, cy, r, c.0, c.1, ACORN_R) {
            found = (T_ACORN, i);
        }
    }
    for (i, e) in en.ground.iter().enumerate() {
        if found.0 != T_NONE { break; }
        if e.active && e.col_on && (cx - e.x).abs() <= r + GROUND_X && touches_circle(e, cx, cy, r) {
            found = (T_GROUND, i);
        }
    }
    for (i, c) in en.chompers.iter().enumerate() {
        if found.0 != T_NONE { break; }
        if !c.alive || (cx - c.x).abs() > r + CHOMPER_R + 1.0 {
            continue;
        }
        let (ccx, ccy) = super::chomper::center(c);
        if circle_circle(cx, cy, r, ccx, ccy, CHOMPER_R) {
            found = (T_CHOMPER, i);
        }
    }
    for (i, l) in en.lobbers.iter().enumerate() {
        if found.0 != T_NONE { break; }
        if !l.alive || (cx - LOBBERS[i].x).abs() > r + LOBBER_R + 6.0 {
            continue;
        }
        let c = collider(l, SH_LOBBER, &LOBBERS[i]);
        if circle_circle(cx, cy, r, c.0, c.1, c.2) {
            found = (T_LOBBER, i);
        }
    }
    for (i, m) in en.mushrooms.iter().enumerate() {
        if found.0 != T_NONE { break; }
        if !m.alive || (cx - MUSHROOMS[i].x).abs() > r + MUSH_X {
            continue;
        }
        let c = collider(m, SH_MUSHROOM, &MUSHROOMS[i]);
        if circle_circle(cx, cy, r, c.0, c.1, c.2) {
            found = (T_MUSH, i);
        }
    }
    for (i, s) in en.spikers.iter().enumerate() {
        if found.0 != T_NONE { break; }
        if (cx - s.x).abs() <= r + SPIKER_R + 1.0 && super::spiker::collider_on(s, &cam)
            && circle_circle(cx, cy, r, s.x, s.y, SPIKER_R) {
            found = (T_SPIKER, i);
        }
    }
    en.last_kind = found.0;
    en.last_idx = found.1 as u8;
    found.0 != T_NONE
}

/// DamageReceiver.enabled del ultimo objetivo (la seta solo mientras asoma).
pub fn target_damageable(state: &GameState) -> bool {
    let en = &game_ref(state).en;
    match en.last_kind {
        T_MUSH => damageable(&en.mushrooms[en.last_idx as usize], SH_MUSHROOM),
        // DamageReceiver con m_Enabled 0 en la escena: frenan las balas (tag Enemy) pero no reciben dano
        T_CHOMPER | T_SPIKER | T_NONE => false,
        _ => true,
    }
}

/// OnDamageTaken: Health -= damage y Die() al llegar a 0.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let g = game(state);
    let cam = g.cam;
    let i = g.en.last_idx as usize;
    let en = &mut g.en;
    let mut maker_died = false;
    let mut enemy_killed = false;
    match en.last_kind {
        T_MAKER => {
            en.maker.hp -= dmg;
            en.maker.flash = 0.125;
            if en.maker.hp <= 0.0 {
                maker_died = maker_die(&mut en.maker, &mut en.acorns);
                if maker_died {
                    en.sfx |= view::SFX_MAKER_DEATH; // evento PlayDeathSFX (t = 0 del clip Death)
                    enemy_killed = true;
                }
            }
        }
        T_ACORN => {
            let a = &mut en.acorns[i];
            a.hp -= dmg;
            a.flash = 0.125;
            if a.hp <= 0.0 && a.active {
                // Die(): Stop del sonido de vuelo o de caida y "level_flowergrunt_death"
                let stop = if a.phase <= AC_FLY { view::SFX_ACORN_FLY_STOP } else { view::SFX_ACORN_DROP_STOP };
                en.sfx |= stop | view::SFX_DIE_ACORN;
                acorn_die(a, &mut en.propellers);
                enemy_killed = true;
            }
        }
        T_GROUND => {
            let e = &mut en.ground[i];
            e.hp -= dmg;
            if e.hp <= 0.0 {
                if e.kind == super::types::GK_BLOB && !e.melted {
                    // melt_cr: Stop("level_blobrunner") y "level_frogs_tall_firefly_death" si esta en camara
                    en.sfx |= view::SFX_BLOB_MELT;
                    if cam_contains(&cam, (e.x, e.y), (100.0, 100.0)) {
                        en.sfx |= view::SFX_BLOB_DEATH;
                    }
                } else if e.kind != super::types::GK_BLOB && e.kill_in == 0 {
                    en.sfx |= view::SFX_DIE_GRUNT;
                }
                super::ground_co::die(e);
                enemy_killed = true;
            }
        }
        T_CHOMPER => {
            let c = &mut en.chompers[i];
            c.hp -= dmg;
            if c.hp <= 0.0 {
                c.alive = false;
                enemy_killed = true;
            }
        }
        T_LOBBER => {
            let l = &mut en.lobbers[i];
            l.hp -= dmg;
            if l.hp <= 0.0 && l.kill_in == 0 {
                en.sfx |= view::SFX_DIE_LOBBER;
                l.kill_in = 1; // FrameDelayedCallback(Kill, 1)
                enemy_killed = true;
            }
        }
        T_MUSH => {
            let m = &mut en.mushrooms[i];
            m.hp -= dmg;
            if m.hp <= 0.0 {
                if m.alive {
                    en.sfx |= view::SFX_DIE_MUSH;
                    enemy_killed = true;
                }
                m.alive = false;
            }
        }
        T_SPIKER => {
            let s = &mut en.spikers[i];
            s.hp -= dmg;
            if s.hp <= 0.0 {
                s.alive = false;
                enemy_killed = true;
            }
        }
        _ => {}
    }
    if enemy_killed {
        g.pacifist_run = false;
    }
    if maker_died {
        // GetComponentsInChildren<Collider2D>().enabled = false: suelo, pared y techo de la maquina
        for &k in super::super::scene_gen::ACORN_MAKER_COLS.iter() {
            g.set_col_enabled(k, false);
        }
    }
}

/// El jugador (centro x/y, medio ancho/alto) toca algo que lo dana.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let cam = game_ref(state).cam;
    let en = &game_ref(state).en;
    let b = maker_box();
    let mut hit = !en.maker.dying && box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    for a in en.acorns.iter().filter(|a| a.active) {
        if (px - a.x).abs() > hw + ACORN_R + 6.0 {
            continue;
        }
        let c = a.center();
        hit |= circle_box(c.0, c.1, ACORN_R, px, py, hw, hh);
    }
    for e in en.ground.iter().filter(|e| e.active && e.col_on) {
        if (px - e.x).abs() <= hw + GROUND_X {
            hit |= touches_box(e, px, py, hw, hh);
        }
    }
    for c in en.chompers.iter().filter(|c| c.alive) {
        if (px - c.x).abs() > hw + CHOMPER_R + 1.0 {
            continue;
        }
        let (ccx, ccy) = super::chomper::center(c);
        hit |= circle_box(ccx, ccy, CHOMPER_R, px, py, hw, hh);
    }
    for (i, l) in en.lobbers.iter().enumerate().filter(|(_, l)| l.alive) {
        if (px - LOBBERS[i].x).abs() > hw + LOBBER_R + 6.0 {
            continue;
        }
        let c = collider(l, SH_LOBBER, &LOBBERS[i]);
        hit |= circle_box(c.0, c.1, c.2, px, py, hw, hh);
    }
    for (i, m) in en.mushrooms.iter().enumerate().filter(|(_, m)| m.alive) {
        if (px - MUSHROOMS[i].x).abs() > hw + MUSH_X {
            continue;
        }
        let c = collider(m, SH_MUSHROOM, &MUSHROOMS[i]);
        hit |= circle_box(c.0, c.1, c.2, px, py, hw, hh);
    }
    for s in en.spikers.iter().filter(|s| super::spiker::collider_on(s, &cam)) {
        hit |= circle_box(s.x, s.y, SPIKER_R, px, py, hw, hh);
    }
    for p in en.shots.iter().filter(|p| p.active) {
        let r = if p.kind == SH_LOBBER { LOBBER_SHOT_R } else { MUSH_SHOT_R };
        hit |= circle_box(p.x, p.y, r, px, py, hw, hh);
    }
    for e in en.explosions.iter().filter(|e| e.active && e.t < LOBBER_EXP_HURT) {
        hit |= box_box(e.x, e.y + LOBBER_EXP_OFF_Y, LOBBER_EXP_HW, LOBBER_EXP_HH, px, py, hw, hh);
    }
    hit
}

#[cfg(test)]
std::thread_local! {
    /// Golden Master: el parry lo pone la traza (parry_hit); las nubes rosas y las mariposas salen de UnityEngine.Random
    /// y su posicion no se puede reproducir al cuadro (134914 f2903: Rust pararia un cuadro antes que Steam).
    pub static PARRY_FROM_TRACE: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

/// Parry (LevelPlayerParryEffect): Spiker (canParry), nube rosa de la seta y mariposa rosa (ParrySwitch).
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    #[cfg(test)]
    if PARRY_FROM_TRACE.with(|c| c.get()) {
        return false;
    }
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let cam = game_ref(state).cam;
    let reach = |x: f32, y: f32, r: f32| circle_circle(px, py, PARRY_RADIUS, x, y, r);
    let mut hit: Option<(u8, usize, f32, f32)> = None;
    {
        let en = &game_ref(state).en;
        for (i, s) in en.spikers.iter().enumerate() {
            if hit.is_none() && super::spiker::collider_on(s, &cam) && reach(s.x, s.y, SPIKER_R) {
                hit = Some((0, i, s.x, s.y));
            }
        }
        for (i, p) in en.shots.iter().enumerate() {
            if hit.is_none() && p.active && p.pink && reach(p.x, p.y, MUSH_SHOT_R) {
                hit = Some((1, i, p.x, p.y));
            }
        }
        for (i, b) in en.butterflies.iter().enumerate() {
            if let Some(bx) = super::butterfly::pink_box(b)
                && hit.is_none()
                && circle_box(px, py, PARRY_RADIUS, bx.0, bx.1, bx.2, bx.3)
            {
                hit = Some((2, i, bx.0, bx.1));
            }
        }
    }
    let Some((kind, i, x, y)) = hit else { return false };
    let meter = state.super_meter;
    let parries = state.parries_count;
    let whetstone = crate::weapons::loadout::ws(state).whetstone_used;
    crate::levels::common::do_parry(state, x, y);
    {
        let en = &mut game(state).en;
        match kind {
            0 => en.spikers[i].alive = false,      // OnParry -> stats.OnParry + Die()
            1 => en.shots[i].active = false,       // OnParryDie
            _ => en.butterflies[i].active = false, // ParrySwitch: OnActivate -> Deactivate
        }
    }
    if kind == 2 {
        // sin carta de super ni stats.OnParry: solo los proyectiles y las entidades llaman a stats.OnParry
        state.super_meter = meter;
        state.parries_count = parries;
        crate::weapons::loadout::ws(state).whetstone_used = whetstone;
        state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    }
    true
}

/// Colliders activos de los enemigos como `[12, x, y, hw, hh, 0]` (F1 de plataform_pc, ver view::forest_debug_shapes).
pub fn debug_shapes(state: &GameState, out: &mut [[f32; 6]; 64]) -> usize {
    let cam = game_ref(state).cam;
    let en = &game_ref(state).en;
    let mut n = 0usize;
    let mut push = |x: f32, y: f32, hw: f32, hh: f32| {
        if n < out.len() {
            out[n] = [12.0, x, y, hw, hh, 0.0];
            n += 1;
        }
    };
    if !en.maker.dying {
        let b = maker_box();
        push(b.0, b.1, b.2, b.3);
    }
    for a in en.acorns.iter().filter(|a| a.active) {
        let c = a.center();
        push(c.0, c.1, ACORN_R, ACORN_R);
    }
    for e in en.ground.iter().filter(|e| e.active && e.col_on) {
        let b = e.bounds();
        push(b.0, b.1, b.2, b.3);
    }
    for c in en.chompers.iter().filter(|c| c.alive) {
        let (x, y) = super::chomper::center(c);
        push(x, y, CHOMPER_R, CHOMPER_R);
    }
    for (i, l) in en.lobbers.iter().enumerate().filter(|(_, l)| l.alive) {
        let c = collider(l, SH_LOBBER, &LOBBERS[i]);
        push(c.0, c.1, c.2, c.2);
    }
    for (i, m) in en.mushrooms.iter().enumerate().filter(|(_, m)| m.alive) {
        let c = collider(m, SH_MUSHROOM, &MUSHROOMS[i]);
        push(c.0, c.1, c.2, c.2);
    }
    for s in en.spikers.iter().filter(|s| super::spiker::collider_on(s, &cam)) {
        push(s.x, s.y, SPIKER_R, SPIKER_R);
    }
    for p in en.shots.iter().filter(|p| p.active) {
        let r = if p.kind == SH_LOBBER { LOBBER_SHOT_R } else { MUSH_SHOT_R };
        push(p.x, p.y, r, r);
    }
    for e in en.explosions.iter().filter(|e| e.active && e.t < LOBBER_EXP_HURT) {
        push(e.x, e.y + LOBBER_EXP_OFF_Y, LOBBER_EXP_HW, LOBBER_EXP_HH);
    }
    for b in en.butterflies.iter() {
        if let Some(bx) = super::butterfly::pink_box(b) {
            push(bx.0, bx.1, bx.2, bx.3);
        }
    }
    n
}
