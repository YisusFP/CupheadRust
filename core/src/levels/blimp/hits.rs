//! Colisiones de la pelea de Hilda Berg: peashot contra jefes/esbirros y peligros contra el avion.
use super::consts::*;
use super::state::*;
use crate::levels::common::{box_box, circle_box, obb_box};
use crate::math::atan2f;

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

/// Caja del avion (centro + semiejes). bomb_cr (cuenta del super) escala el transform y con el su
/// BoxCollider2D, como lo mide el grabador (offset y tamaño por lossyScale).
pub fn plane_box(game: &BlimpGame) -> (f32, f32, f32, f32) {
    let pl = &game.plane;
    let (ox, oy, hw, hh) = if pl.shrunk() { PLANE_SHRUNK_HITBOX } else { PLANE_HITBOX };
    let s = pl.sup.box_scale;
    (pl.motor.x + ox * s, pl.motor.y + oy * s, hw * s, hh * s)
}

fn point_hits(pcx: f32, pcy: f32, phw: f32, phh: f32, x: f32, y: f32, r: f32) -> bool {
    circle_box(x, y, r, pcx, pcy, phw, phh)
}

/// Algun peligro toca al avion? (los objetos rosas se parrean en `try_parry`).
pub fn hits_player(game: &BlimpGame) -> bool {
    let (pcx, pcy, phw, phh) = plane_box(game);
    if let Some((bx, by, br)) = boss_circle(game) {
        if point_hits(pcx, pcy, phw, phh, bx, by, br) {
            return true;
        }
    }
    if let Some((bx, by, hw, hh)) = taurus_box(game) {
        if box_box(pcx, pcy, phw, phh, bx, by, hw, hh) {
            return true;
        }
    }
    if game.moon_started && game.moon.state >= 2 {
        for (ox, oy, hw, hh, ang) in MOON_BOXES {
            if obb_box(game.moon.x + ox, game.moon.y + oy, hw, hh, ang, pcx, pcy, phw, phh) {
                return true;
            }
        }
    }
    for e in &game.enemies {
        if e.active && e.state != 4 {
            let (bx, by, hw, hh) = super::enemies::contact_box(e);
            if box_box(pcx, pcy, phw, phh, bx, by, hw, hh) {
                return true;
            }
        }
    }
    // Las balas rosas tambien dañan por contacto si no se parrean (BasicProjectile.OnCollisionPlayer).
    if game.shots.iter().any(|s| s.active && shot_touches(s, pcx, pcy, phw, phh)) {
        return true;
    }
    // FlyingBlimpLevelStars.OnCollisionPlayer -> DealDamage, tambien la rosa (_canParry solo añade el parry).
    for st in &game.stars {
        if st.active {
            let ox = star_off(st.kind, st.flip);
            if point_hits(pcx, pcy, phw, phh, st.x + ox, st.y, st.r) {
                return true;
            }
        }
    }
    if game.arrows.iter().any(|a| arrow_touches(a, pcx, pcy, phw, phh)) {
        return true;
    }
    if game.tornado.active
        && box_box(
            pcx,
            pcy,
            phw,
            phh,
            game.tornado.x + TORNADO_OFF.0,
            game.tornado.y + TORNADO_OFF.1,
            TORNADO_HALF.0,
            TORNADO_HALF.1,
        )
    {
        return true;
    }
    // FlyingBlimpLevelGeminiShoot (el orbe) no tiene DamageDealer ni OnCollisionPlayer: solo sus balas dañan.
    for u in &game.ufos {
        if !u.active {
            continue;
        }
        let (ox, oy, hw, hh) = UFO_BOX[u.kind as usize];
        if box_box(pcx, pcy, phw, phh, u.x + ox, u.y + oy, hw, hh) {
            return true;
        }
        if let Some((bx, by, bhw, bhh)) = ufo_beam_box(u) {
            if box_box(pcx, pcy, phw, phh, bx, by, bhw, bhh) {
                return true;
            }
        }
    }
    false
}

/// BoxCollider2D del hijo Beam del OVNI (centro + semiejes), o None si esta apagado. Al encenderse
/// mezcla el collider del prefab con el de Beam_Start (UFO_BEAM_BLEND); en beam_end el ancho vuelve al
/// del prefab.
pub fn ufo_beam_box(u: &super::objects::Ufo) -> Option<(f32, f32, f32, f32)> {
    let k = u.kind as usize;
    let (bx, by, hw, hh) = UFO_BEAM[k];
    let (cx, cy) = (u.x + bx, u.y + by);
    if u.beam_on {
        let w = (u.beam_clock / UFO_BEAM_BLEND).min(1.0);
        if w <= 0.5 {
            return None;
        }
        let (dw, dh) = UFO_BEAM_PREFAB_HALF[k];
        return Some((cx, cy, dw + (hw - dw) * w, dh + (hh - dh) * w));
    }
    (u.beam_ended() && u.beam_clock < UFO_BEAM_END_TIME).then_some((
        cx,
        cy,
        UFO_BEAM_END_HALF_W[k],
        UFO_BEAM_END_HALF_H[k],
    ))
}

/// Collider de la bala de Geminis (FlyingBlimp_GeminiProjectile): el clip anima size.x (40 -> 234.5 -> 20.2)
/// y offset.x (15.9 -> 850 -> 286.8) a lo largo del chorro y lo apaga a 0.375 s (el sprite pasa a null en el
/// mismo cuadro). El transform gira hacia la velocidad (BasicProjectile.Create con rotation). Devuelve
/// (centro x, centro y, semiancho, semialto, angulo) o None si esta apagado.
pub fn gemini_bullet_box(s: &super::objects::Shot) -> Option<(f32, f32, f32, f32, f32)> {
    let (ox, oy) = GEMINI_BULLET_OFF;
    let def = (true, ox, oy, GEMINI_BULLET_HALF.0 * 2.0, GEMINI_BULLET_HALF.1 * 2.0);
    let (ox, oy, sx, sy) = super::colliders::root_box(super::colliders_gen::GEMINI_SHOT[0], s.t, def)?;
    let a = atan2f(s.vy, s.vx);
    let (c, sn) = (crate::math::cosf(a), crate::math::sinf(a));
    Some((s.x + ox * c - oy * sn, s.y + ox * sn + oy * c, sx * 0.5, sy * 0.5, a))
}

/// Collider de un proyectil puntual (offsets de los prefabs FlyingBlimp_*) contra la caja del avion.
fn shot_touches(s: &super::objects::Shot, pcx: f32, pcy: f32, phw: f32, phh: f32) -> bool {
    match s.kind {
        0 => {
            let (bx, by) = enemy_bullet_center(s);
            point_hits(pcx, pcy, phw, phh, bx, by, enemy_bullet_r(s))
        }
        1 => box_box(pcx, pcy, phw, phh, s.x, s.y + SHOOT_OFF.1, SHOOT_HALF.0, SHOOT_HALF.1),
        2 => gemini_bullet_box(s).is_some_and(|(cx, cy, hw, hh, a)| obb_box(cx, cy, hw, hh, a, pcx, pcy, phw, phh)),
        _ => {
            let (ox, oy) = MAIN_ARROW_OFF;
            box_box(pcx, pcy, phw, phh, s.x + ox, s.y + oy, MAIN_ARROW_HALF.0, MAIN_ARROW_HALF.1)
        }
    }
}

/// Flecha teledirigida viva (Die() apaga su collider: hp <= 0 ya no toca).
fn arrow_touches(a: &super::objects::Arrow, pcx: f32, pcy: f32, phw: f32, phh: f32) -> bool {
    a.active && a.hp > 0.0 && point_hits(pcx, pcy, phw, phh, a.x, a.y, ARROW_R)
}

/// OnCollisionPlayer que destruye al proyectil (corre aunque el avion sea invulnerable: el
/// PlayerDamageReceiver solo ignora el daño, el collider sigue). FlyingBlimpLevelEnemyProjectile hace
/// SetTrigger("dead") (normal y rosa) y la flecha de Sagitario tiene CollisionDeath.OnlyPlayer(). Las
/// estrellas, el "HA", las balas de Geminis y la flecha grande tienen CollisionDeath.Player = 0.
pub fn contact_deaths(game: &mut BlimpGame) {
    let (pcx, pcy, phw, phh) = plane_box(game);
    for s in &mut game.shots {
        if s.active && s.kind == 0 && shot_touches(s, pcx, pcy, phw, phh) {
            s.active = false;
        }
    }
    for a in &mut game.arrows {
        if arrow_touches(a, pcx, pcy, phw, phh) {
            a.hp = 0.0; // Die(): collider fuera; shots::update_arrows la retira
        }
    }
}

/// Parry del avion: el collider del Plane_Parry_Effect (circulo de radio 70) toca un objeto rosa.
pub fn try_parry(game: &mut BlimpGame) -> bool {
    let (pcx, pcy, _, _) = plane_box(game);
    const REACH: f32 = crate::plane::PARRY_RADIUS;
    for s in &mut game.shots {
        if s.active && s.parry {
            let (bx, by) = enemy_bullet_center(s);
            let (dx, dy) = (pcx - bx, pcy - by);
            if dx * dx + dy * dy <= (REACH + PINK_BULLET_R) * (REACH + PINK_BULLET_R) {
                s.active = false;
                return true;
            }
        }
    }
    for st in &mut game.stars {
        if st.active && st.kind == 3 {
            let ox = star_off(st.kind, st.flip);
            let (dx, dy) = (pcx - (st.x + ox), pcy - st.y);
            if dx * dx + dy * dy <= (REACH + st.r) * (REACH + st.r) {
                st.active = false;
                return true;
            }
        }
    }
    false
}
