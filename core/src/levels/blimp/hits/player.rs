//! Golpes contra el avion: hitbox del jugador, rayo del OVNI, balas de Geminis, muertes por contacto y parry.
use super::*;

/// Caja del avion (centro + semiejes). bomb_cr (cuenta del super) escala el transform y con el su
/// BoxCollider2D, como lo mide el grabador (offset y tamaño por lossyScale).
pub fn plane_box(game: &BlimpGame) -> (f32, f32, f32, f32) {
    let pl = &game.plane;
    let (ox, oy, hw, hh) = if pl.shrunk() { PLANE_SHRUNK_HITBOX } else { PLANE_HITBOX };
    let s = pl.sup.box_scale;
    (pl.motor.x + ox * s, pl.motor.y + oy * s, hw * s, hh * s)
}

pub(super) fn point_hits(pcx: f32, pcy: f32, phw: f32, phh: f32, x: f32, y: f32, r: f32) -> bool {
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
    if let Some(boxes) = moon_boxes(game) {
        for (cx, cy, hw, hh, ang) in boxes {
            if obb_box(cx, cy, hw, hh, ang, pcx, pcy, phw, phh) {
                return true;
            }
        }
    }
    for e in &game.enemies {
        if e.active && e.state != 4 {
            let (bx, by, hw, hh) = super::super::enemies::contact_box(e);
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
pub fn ufo_beam_box(u: &super::super::objects::Ufo) -> Option<(f32, f32, f32, f32)> {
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
pub fn gemini_bullet_box(s: &super::super::objects::Shot) -> Option<(f32, f32, f32, f32, f32)> {
    let (ox, oy) = GEMINI_BULLET_OFF;
    let def = (true, ox, oy, GEMINI_BULLET_HALF.0 * 2.0, GEMINI_BULLET_HALF.1 * 2.0);
    let (ox, oy, sx, sy) = super::super::colliders::root_box(super::super::colliders_gen::GEMINI_SHOT[0], s.t, def)?;
    let a = atan2f(s.vy, s.vx);
    let (c, sn) = (crate::math::cosf(a), crate::math::sinf(a));
    Some((s.x + ox * c - oy * sn, s.y + ox * sn + oy * c, sx * 0.5, sy * 0.5, a))
}

/// Collider de un proyectil puntual (offsets de los prefabs FlyingBlimp_*) contra la caja del avion.
pub(super) fn shot_touches(s: &super::super::objects::Shot, pcx: f32, pcy: f32, phw: f32, phh: f32) -> bool {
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
pub(super) fn arrow_touches(a: &super::super::objects::Arrow, pcx: f32, pcy: f32, phw: f32, phh: f32) -> bool {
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
