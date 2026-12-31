//! DamageReceivers de la pelea (ids < 64) y como se les resta vida.
use super::consts::*;
use super::fx::FxKind;
use super::hits::{self, Rect};
use super::state::*;
use super::{director, pillars};
use crate::levels::boss::HIT_FLASH_TIME;
use crate::levels::common::DamageOutcome;
use crate::types::GameState;

pub const ID_BOSS: u8 = 0;
/// 5 bloques por columna.
pub const ID_HEAD: u8 = 1;
pub const ID_MUMMY: u8 = ID_HEAD + (MAX_COLUMNS * 5) as u8;
pub const ID_TINY: u8 = ID_MUMMY + MAX_MUMMIES as u8;
pub const ID_END: u8 = ID_TINY + 1;
const _: () = assert!(ID_END <= 64);

/// Columna y bloque de un id de cabeza.
fn head_of(id: u8) -> (usize, usize) {
    let k = (id - ID_HEAD) as usize;
    (k / 5, k % 5)
}

/// Collider del receptor `id`, o `None` si ahora no existe.
pub fn target(g: &DjimmiState, id: u8) -> Option<Rect> {
    if g.stage == Stage::Dead {
        return None;
    }
    match id {
        ID_BOSS => hits::boss_box(g),
        ID_TINY => hits::tiny_box(g),
        _ if id < ID_MUMMY => {
            let (i, l) = head_of(id);
            let c = &g.columns[i];
            let head = c.on && c.heads & (1 << l) != 0 && c.hp[l] >= 0.0;
            head.then(|| {
                let (x, y) = pillars::block_at(c, l);
                (x, y, BLOCK_HALF.0, BLOCK_HALF.1)
            })
        }
        _ => {
            let m = &g.mummies[(id - ID_MUMMY) as usize];
            (m.m.alive && m.m.x < g.coffin.x + 115.0).then(|| hits::mummy_box(m))
        }
    }
}

/// Bloque macizo de columna o piramide solida: se come las balas sin recibir daño.
pub fn solid(g: &DjimmiState, b: Rect) -> bool {
    g.columns.active().iter().filter(|c| c.on).any(|c| {
        (0..5).filter(|&l| c.heads & (1 << l) == 0).any(|l| {
            let (x, y) = pillars::block_at(c, l);
            crate::levels::common::box_box(x, y, BLOCK_HALF.0, BLOCK_HALF.1, b.0, b.1, b.2, b.3)
        })
    }) || hits::pyramid_blocks(g, b)
}

/// Daño al jefe (balas propias, cabezas o enganche generico).
pub fn damage_boss(state: &mut GameState, dmg: f32) {
    let mut life = super::game_ref(state).life;
    let out = life.hit(state, dmg);
    let g = super::game(state);
    g.life = life;
    if out == DamageOutcome::Knockout {
        director::die(g);
        g.rig.psfx |= crate::plane::sfx::PSFX_BOSS_DEATH;
    }
}

/// `DamageReceiver.TakeDamage` del receptor `id`.
pub fn damage(state: &mut GameState, id: u8, dmg: f32) {
    let g = super::game(state);
    match id {
        ID_BOSS => damage_boss(state, dmg),
        ID_TINY => {
            g.tiny.hp -= dmg;
            g.tiny.flash = HIT_FLASH_TIME;
            if g.tiny.hp < 0.0 {
                super::giant::tiny_dies(g);
                state.sfx_flags |= crate::types::SFX_BOSS_EXPLO;
            }
        }
        _ if id < ID_MUMMY => {
            // GenieHead.OnDamageTaken: la cabeza pierde vida (`health < 0f`) y el jefe recibe el mismo daño
            let (i, l) = head_of(id);
            g.columns[i].hp[l] -= dmg;
            if g.columns[i].hp[l] < 0.0 {
                let (x, y) = pillars::block_at(&g.columns[i], l);
                g.fx.add(FxKind::HeadPop, (x, y), 0.0, 0.0);
            }
            damage_boss(state, dmg);
        }
        _ => {
            let m = &mut g.mummies[(id - ID_MUMMY) as usize].m;
            // FlyingGenieLevelMummy mata con `health < 0f`; Minion::damage recorta en 0.
            m.hp -= dmg.max(0.0);
            if dmg > 0.0 {
                m.flash = HIT_FLASH_TIME;
            }
            if m.hp < 0.0 {
                m.alive = false;
                let (at, lived) = ((m.x, m.y), m.t);
                g.fx.add(FxKind::MummyPop, at, 0.0, lived);
            }
        }
    }
}
