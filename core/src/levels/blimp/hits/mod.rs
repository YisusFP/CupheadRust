//! Colisiones de la pelea de Hilda Berg: peashot contra jefes/esbirros y peligros contra el avion.
use super::consts::*;
use super::state::*;
use crate::levels::common::{box_box, circle_box, obb_box};
use crate::math::atan2f;
mod player;
pub use self::player::{contact_deaths, gemini_bullet_box, hits_player, plane_box, try_parry, ufo_beam_box};

pub const T_NONE: u8 = 0;
pub const T_BOSS: u8 = 1;
pub const T_ENEMY: u8 = 2;
pub const T_ARROW: u8 = 3;

/// Desplazamiento x del CircleCollider2D de la estrella (la raiz voltea en x con `flip`).
pub fn star_off(kind: u8, flip: bool) -> f32 {
    let o = STAR_OFF_X[(kind as usize).min(3)];
    if flip { -o } else { o }
}

/// Centro del collider de una bala de canonero (ENEMY_BULLET_OFF, o PINK_BULLET_OFF si es rosa).
pub fn enemy_bullet_center(s: &super::objects::Shot) -> (f32, f32) {
    let a = atan2f(s.vy, s.vx);
    let (c, sn) = (crate::math::cosf(a), crate::math::sinf(a));
    let (ox, oy) = if s.parry { PINK_BULLET_OFF } else { ENEMY_BULLET_OFF };
    (s.x + ox * c - oy * sn, s.y + ox * sn + oy * c)
}

/// Radio del collider de una bala de canonero (12, o 13 la rosa).
pub fn enemy_bullet_r(s: &super::objects::Shot) -> f32 {
    if s.parry { PINK_BULLET_R } else { ENEMY_BULLET_R }
}

/// Tiempo del clip actual de un Animator (los clips en bucle vuelven a empezar).
fn clip_t(a: &crate::animctl::Animator, table: &crate::animctl::AnimTable) -> f32 {
    let st = &table.states[a.state as usize];
    if st.looped && st.len > 0.0 { a.t % st.len } else { a.t.min(st.len) }
}

/// CircleCollider2D de la raiz del jefe (BlimpLady o MoonLady), animado por el clip actual. None si esta
/// apagado. Que el collider exista no implica daño: ver `boss_takes_damage`.
pub fn boss_circle(game: &BlimpGame) -> Option<(f32, f32, f32)> {
    if game.moon_started {
        // MoonLady.StartIntro enciende el collider (tambien en Morph: las balas chocan sin dañar y tocarla
        // lastima); die_cr lo apaga. Radio/offset de colliders_gen::MOON (84.7 en Morph_Start, 92.8 en
        // Crazy_A, 188.92 en Idle, offset.x 11-20 con la cara estirada en Attack_Loop...).
        let m = &game.moon;
        if m.state == 0 || m.state == 4 {
            return None;
        }
        let t = clip_t(&m.anim, &super::anim_moon_gen::TABLE);
        let (ox, oy, r) =
            super::colliders::root_circle(super::colliders_gen::MOON[m.anim.state as usize], t, MOON_CIRCLE)?;
        return Some((m.x + ox, m.y + oy, r));
    }
    if game.lady.state == S_DEATH || game.lady.state == S_GONE {
        return None;
    }
    // CircleCollider2D animado por el clip actual (radio 110 en Idle, 160 en Taurus, apagado a ratos en Taurus_Attack...).
    let a = &game.lady.anim;
    let t = clip_t(a, &super::anim_lady_gen::TABLE);
    let (ox, oy, r) = super::colliders::root_circle(super::colliders_gen::LADY[a.state as usize], t, LADY_CIRCLE)?;
    Some((game.lady.x + ox, game.lady.y + oy, r))
}

/// Curvas `m_PositionCurves` de los 4 colliders hijos (`ColliderTop`, `ColliderBottom`, `ColliderTopSmall`,
/// `ColliderBottomSmall`) durante `anim_level_flying_blimp_moon_attack.anim`.
const MOON_ATTACK_BOX_POS: [(&[super::colliders::Key], &[super::colliders::Key]); 4] = {
    use super::colliders::Key;
    [
        (
            &[
                Key { t: 0.0, v: 89.0, i: 0.0, o: -288.0 },
                Key { t: 0.083333336, v: 65.0, i: -69.000015, o: -68.99999 },
                Key { t: 0.25, v: 90.0, i: 150.00006, o: 0.0 },
            ],
            &[
                Key { t: 0.0, v: 289.0, i: 0.0, o: -540.0 },
                Key { t: 0.083333336, v: 244.0, i: -129.00003, o: -128.99998 },
                Key { t: 0.25, v: 291.0, i: 282.00012, o: 0.0 },
            ],
        ),
        (
            &[
                Key { t: 0.0, v: 101.0, i: 0.0, o: -240.0 },
                Key { t: 0.083333336, v: 81.0, i: -66.00002, o: -66.0 },
                Key { t: 0.25, v: 99.0, i: 108.00001, o: 0.0 },
            ],
            &[
                Key { t: 0.0, v: -330.0, i: 0.0, o: 504.0 },
                Key { t: 0.083333336, v: -288.0, i: 135.00003, o: 135.0 },
                Key { t: 0.25, v: -327.0, i: -234.00002, o: 0.0 },
            ],
        ),
        (
            &[
                Key { t: 0.0, v: -155.0, i: 0.0, o: 288.0 },
                Key { t: 0.083333336, v: -131.0, i: 42.00001, o: 41.999992 },
                Key { t: 0.25, v: -165.0, i: -204.00002, o: 0.0 },
            ],
            &[
                Key { t: 0.0, v: 240.0, i: 0.0, o: -660.0 },
                Key { t: 0.083333336, v: 185.0, i: -96.000015, o: -95.999985 },
                Key { t: 0.25, v: 263.0, i: 468.00003, o: 0.0 },
            ],
        ),
        (
            &[
                Key { t: 0.0, v: -55.0, i: 0.0, o: 276.0 },
                Key { t: 0.083333336, v: -32.0, i: 66.000015, o: 65.99999 },
                Key { t: 0.25, v: -56.0, i: -144.00006, o: 0.0 },
            ],
            &[
                Key { t: 0.0, v: -342.0, i: 0.0, o: 516.0 },
                Key { t: 0.083333336, v: -299.0, i: 126.00004, o: 125.999985 },
                Key { t: 0.25, v: -343.0, i: -264.00012, o: 0.0 },
            ],
        ),
    ]
};

/// 4 OBB hijos de MoonLady en coordenadas del mundo (`cx, cy, hw, hh, ang`), animados durante `Moon_Attack`.
pub fn moon_boxes(game: &BlimpGame) -> Option<[(f32, f32, f32, f32, f32); 4]> {
    if !game.moon_started || game.moon.state < 2 {
        return None;
    }
    let m = &game.moon;
    let mut out = MOON_BOXES;
    let in_atk = m.anim.state == super::anim_moon_gen::S_MOON_ATTACK;
    let t = if in_atk { clip_t(&m.anim, &super::anim_moon_gen::TABLE) } else { 0.0 };
    for (i, b) in out.iter_mut().enumerate() {
        if in_atk {
            let (kx, ky) = MOON_ATTACK_BOX_POS[i];
            b.0 = super::colliders::eval(kx, t);
            b.1 = super::colliders::eval(ky, t);
        }
        b.0 += m.x;
        b.1 += m.y;
    }
    Some(out)
}

/// BoxCollider2D del hijo TaurusCollider (centro + semiejes), solo encendido en Taurus_Attack. Es
/// CollisionChild (contacto con el avion) y DamageReceiverChild (las balas dañan a la jefa).
pub fn taurus_box(game: &BlimpGame) -> Option<(f32, f32, f32, f32)> {
    if game.moon_started || game.lady.state == S_DEATH || game.lady.state == S_GONE {
        return None;
    }
    let a = &game.lady.anim;
    let t = clip_t(a, &super::anim_lady_gen::TABLE);
    let tracks = super::colliders_gen::LADY[a.state as usize];
    let (ox, oy, sx, sy) = super::colliders::child_box(tracks, t, TAURUS_COLLIDER_DEFAULT)?;
    // El clip tambien anima el transform del hijo (antes se usaba siempre la posicion del prefab y la caja
    // quedaba ~166 px por encima del toro).
    let (px, py) = super::colliders::child_pos(tracks, t, TAURUS_COLLIDER_POS);
    Some((game.lady.x + px + ox, game.lady.y + py + oy, sx.abs() * 0.5, sy.abs() * 0.5))
}

/// OnDamageTaken del jefe: MoonLady ignora el daño mientras esta en Morph (uFO.invincibility es false en
/// Normal, asi que no aplica su regla extra).
pub fn boss_takes_damage(game: &BlimpGame) -> bool {
    !(game.moon_started && game.moon.state == 1)
}

/// Bala del jugador contra cualquier objetivo. Deja en `last_target`/`last_idx` a quien toco.
pub fn circle_hits(game: &mut BlimpGame, cx: f32, cy: f32, r: f32) -> bool {
    game.last_target = T_NONE;
    if let Some((bx, by, br)) = boss_circle(game) {
        let (dx, dy) = (cx - bx, cy - by);
        if dx * dx + dy * dy <= (br + r) * (br + r) {
            game.last_target = T_BOSS;
            return true;
        }
    }
    if let Some((bx, by, hw, hh)) = taurus_box(game) {
        if circle_box(cx, cy, r, bx, by, hw, hh) {
            game.last_target = T_BOSS;
            return true;
        }
    }
    for i in 0..game.enemies.len() {
        let e = game.enemies[i];
        if !e.active || e.state == 4 {
            continue;
        }
        if circle_box(cx, cy, r, e.x + ENEMY_OFF.0, e.y + ENEMY_OFF.1, ENEMY_HALF.0, ENEMY_HALF.1) {
            game.last_target = T_ENEMY;
            game.last_idx = i as u8;
            return true;
        }
    }
    for i in 0..game.arrows.len() {
        let a = game.arrows[i];
        if !a.active || a.hp <= 0.0 {
            continue;
        }
        let (dx, dy) = (cx - a.x, cy - a.y);
        if dx * dx + dy * dy <= (ARROW_R + r) * (ARROW_R + r) {
            game.last_target = T_ARROW;
            game.last_idx = i as u8;
            return true;
        }
    }
    // FlyingBlimpLevelStars no tiene DamageReceiver: el peashot las atraviesa (ni rosas ni normales).
    false
}

/// Los objetivos reciben daño ahora mismo (DamageReceiver activo).
pub fn vulnerable(game: &BlimpGame) -> bool {
    !game.moon_started || game.moon.state != 0
}

/// `damage_boss`: reparte el daño al objetivo tocado por el ultimo peashot.
pub fn apply_damage(game: &mut BlimpGame, dmg: f32) {
    match game.last_target {
        T_BOSS => {
            if boss_takes_damage(game) && !game.hp_from_trace {
                game.hp = (game.hp - dmg).max(0.0);
            }
        }
        T_ENEMY => {
            let i = game.last_idx as usize;
            if i < game.enemies.len() {
                game.enemies[i].hp -= dmg;
                game.enemies[i].flash = 0.125;
            }
        }
        T_ARROW => {
            let i = game.last_idx as usize;
            if i < game.arrows.len() {
                game.arrows[i].hp -= dmg;
            }
        }
        _ => {}
    }
}
