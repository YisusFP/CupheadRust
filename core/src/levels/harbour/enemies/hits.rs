//! Balas del jugador, parry y contacto con los objetos del puerto (ganchos de levels::hooks).
use super::types::Shape;
use super::*;

pub(super) const T_NONE: u8 = 0;
const T_BARNACLE: u8 = 1;
const T_URCHIN: u8 = 2;
const T_FISH: u8 = 3;
const T_KRILL: u8 = 4;
const T_STAR: u8 = 5;
const T_LOBSTER: u8 = 6;
const T_CLAM: u8 = 7;
/// Detienen la bala sin recibir dano: cangrejos (DamageReceiver apagado), icebergs, boyas y gema (CollisionDeath.Other).
const T_SOLID: u8 = 8;
/// BottomLayer del pulpo: ademas acelera el paseo.
const T_OCTOPUS: u8 = 9;

fn shape_of(b: (f32, f32, f32, f32)) -> Shape {
    Shape::Box(b.0, b.1, b.2, b.3)
}

/// Recorre los colliders que pueden tocar una bala: (tipo, indice, forma).
fn targets(en: &Enemies, mut f: impl FnMut(u8, usize, Shape)) {
    for (i, _) in en.barnacles.iter().enumerate().filter(|(_, b)| b.alive) {
        f(T_BARNACLE, i, barnacle::shape(BARNACLES[i]));
    }
    for (i, w) in en.urchins.iter().enumerate().filter(|(_, w)| w.alive) {
        f(T_URCHIN, i, walker::shape(w));
    }
    for (i, w) in en.crabs.iter().enumerate().filter(|(_, w)| w.alive) {
        f(T_SOLID, i, walker::shape(w));
    }
    for (i, s) in en.fish.iter().enumerate().filter(|(_, s)| s.active) {
        f(T_FISH, i, s.shape());
    }
    for (i, s) in en.krill.iter().enumerate().filter(|(_, s)| s.active) {
        f(T_KRILL, i, s.shape());
    }
    for (i, s) in en.stars.iter().enumerate().filter(|(_, s)| s.active) {
        f(T_STAR, i, s.shape());
    }
    if !en.lobster.gone() {
        f(T_LOBSTER, 0, en.lobster.shape());
    }
    if en.clam.on && !en.clam.gone() {
        f(T_CLAM, 0, en.clam.shape());
    }
}

/// Bala del jugador (circulo): guarda el primer blanco.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let en = &mut game(state).en;
    let clock = en.clock;
    let c = (cx, cy, r);
    let mut found = (T_NONE, 0u8);
    targets(en, |k, i, s| {
        if found.0 == T_NONE && s.hits_circle(c) {
            found = (k, i as u8);
        }
    });
    if found.0 == T_NONE {
        let ice = |(i, ice): (usize, &types::Iceberg)| en.icebergs & (1 << i) == 0 && ice.hits_circle(c);
        let buoy = |(i, b): (usize, &rides::Buoy)| !b.off && shape_of(rides::buoy_box(i, clock)).hits_circle(c);
        if ICEBERGS.iter().enumerate().any(ice)
            || en.buoys.iter().enumerate().any(buoy)
            || en.octopus.gem_box().is_some_and(|b| shape_of(b).hits_circle(c))
        {
            found.0 = T_SOLID;
        } else if en.octopus.body().is_some_and(|b| shape_of(b).hits_circle(c)) {
            found.0 = T_OCTOPUS;
            en.octopus.on_player_shot();
        }
    }
    en.last = found;
    found.0 != T_NONE
}

/// DamageReceiver encendido en el ultimo blanco.
pub fn target_damageable(state: &GameState) -> bool {
    (T_BARNACLE..=T_CLAM).contains(&game_ref(state).en.last.0)
}

/// AbstractPlatformingLevelEnemy.OnDamageTaken: al llegar a 0 pierde el rango pacifista y muere.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let g = game(state);
    let en = &mut g.en;
    let i = en.last.1 as usize;
    let (killed, sfx) = match en.last.0 {
        T_BARNACLE => {
            let b = &mut en.barnacles[i];
            b.hp -= dmg;
            b.alive = b.hp > 0.0;
            (!b.alive, SFX_BARNACLE_DEATH)
        }
        T_URCHIN => {
            let w = &mut en.urchins[i];
            w.hp -= dmg;
            w.alive = w.hp > 0.0;
            (!w.alive, SFX_URCHIN_DEATH)
        }
        T_FISH => {
            let f = &mut en.fish[i];
            f.hp -= dmg;
            f.active = f.hp > 0.0;
            (!f.active, SFX_FISH_DEATH)
        }
        T_KRILL => {
            let k = &mut en.krill[i];
            k.hp -= dmg;
            k.active = k.hp > 0.0;
            (!k.active, SFX_KRILL_DEATH)
        }
        T_STAR => {
            let s = &mut en.stars[i];
            s.active = dmg < s.hp();
            (!s.active, SFX_STAR_DEATH)
        }
        T_LOBSTER => {
            let (killed, ev) = en.lobster.damage(dmg);
            (killed, lobster_sfx(ev))
        }
        T_CLAM => (en.clam.damage(dmg), 0),
        _ => (false, 0),
    };
    if killed {
        en.sfx |= sfx;
        g.pacifist_run = false;
    }
}

/// Parry: pez D, krill A y estrella A mueren; las boyas y la gema del pulpo son ParrySwitch.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !crate::levels::common::can_parry(state) {
        return false;
    }
    let c = (state.x, player_cy, PARRY_RADIUS);
    let g = game(state);
    let (t, en) = (&mut g.terrain, &mut g.en);
    let clock = en.clock;
    let mut at = None;
    let mut switch = false;
    if let Some(f) = en.fish.iter_mut().find(|f| f.active && f.pink() && f.shape().hits_circle(c)) {
        f.active = false;
        en.sfx |= SFX_FISH_DEATH;
        at = Some((f.x, f.y));
    } else if let Some(k) = en.krill.iter_mut().find(|k| k.active && k.pink() && k.shape().hits_circle(c)) {
        k.active = false;
        en.sfx |= SFX_KRILL_DEATH;
        at = Some((k.x, k.y));
    } else if let Some(s) = en.stars.iter_mut().find(|s| s.active && s.pink() && s.shape().hits_circle(c)) {
        s.active = false;
        en.sfx |= SFX_STAR_DEATH;
        at = Some((s.x, s.y));
    } else if let Some(b) = en.octopus.gem_box().filter(|&b| shape_of(b).hits_circle(c)) {
        if en.octopus.press(&mut t.cam, util::DT) {
            en.clam.popup(&t.cam, &mut en.rng, util::DT);
            en.clam.settle();
        } else {
            en.sfx |= SFX_OCTOPUS_SHOOT;
        }
        at = Some((b.0, b.1));
        switch = true;
    } else {
        for (i, b) in en.buoys.iter_mut().enumerate() {
            let shape = rides::buoy_box(i, clock);
            if at.is_none() && !b.off && shape_of(shape).hits_circle(c) {
                b.press();
                en.sfx |= SFX_BUOY_PARRY;
                at = Some((shape.0, shape.1));
                switch = true;
            }
        }
    }
    let Some((x, y)) = at else { return false };
    let before = (state.super_meter, state.parries_count, crate::weapons::loadout::ws(state).whetstone_used);
    crate::levels::common::do_parry(state, x, y);
    if switch {
        // ParrySwitch no llama a stats.OnParry(): ni cartas, ni cuenta de parrys, ni sus sonidos
        state.super_meter = before.0;
        state.parries_count = before.1;
        crate::weapons::loadout::ws(state).whetstone_used = before.2;
        state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    }
    true
}

/// Contacto con la caja del jugador: enemigos, sus proyectiles e icebergs.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let en = &game_ref(state).en;
    let b = (px, py, hw, hh);
    let mut hit = false;
    targets(en, |_, _, s| hit |= s.hits_box(b));
    hit || en.shots.iter().any(|s| s.active && shots::shape(s).hits_box(b))
        || ICEBERGS.iter().enumerate().any(|(i, ice)| en.icebergs & (1 << i) == 0 && ice.hits_box(b))
}

/// Formas de dano para F1: `[12, x, y, medio ancho, medio alto, giro]` (los circulos, como su caja).
pub fn debug_shapes(state: &GameState, out: &mut [[f32; 6]; 96]) -> usize {
    let en = &game_ref(state).en;
    let mut n = 0;
    let mut push = |s: Shape| {
        if n < out.len() {
            let b = s.bounds();
            out[n] = [12.0, b.0, b.1, b.2, b.3, b.4];
            n += 1;
        }
    };
    targets(en, |_, _, s| push(s));
    en.shots.iter().filter(|s| s.active).for_each(|s| push(shots::shape(s)));
    for (i, ice) in ICEBERGS.iter().enumerate().filter(|(i, _)| en.icebergs & (1 << i) == 0) {
        // Cada arista del poligono como una caja fina
        for k in 0..ice.poly.len() {
            let (a, b) = (ice.poly[k], ice.poly[(k + 1) % ice.poly.len()]);
            let (dx, dy) = (b.0 - a.0, b.1 - a.1);
            let half = crate::math::sqrtf(dx * dx + dy * dy) * 0.5;
            let mid = (ICEBERGS[i].x + (a.0 + b.0) * 0.5, ICEBERGS[i].y + (a.1 + b.1) * 0.5);
            push(Shape::Obb(mid.0, mid.1, half, 2.0, crate::math::atan2f(dy, dx)));
        }
    }
    n
}

/// HarbourPlatformingLevelIceberg.OnCollision (bala del pulpo) y HarbourPlatformingLevelOctopus.OnCollision.
pub fn smash_icebergs(en: &mut Enemies) -> u8 {
    let mut ev = 0;
    for (i, ice) in ICEBERGS.iter().enumerate() {
        if en.icebergs & (1 << i) != 0 {
            continue;
        }
        if en.octo_shot.active && ice.hits_circle((en.octo_shot.x, en.octo_shot.y, shots::OCTO_R)) {
            en.octo_shot.active = false;
            en.icebergs |= 1 << i;
            en.sfx |= SFX_ICEBERG_SMASH;
        } else if en.octopus.body().is_some_and(|b| ice.hits_box(b)) {
            en.icebergs |= 1 << i;
            ev |= en.octopus.hit_iceberg();
        }
    }
    ev
}
