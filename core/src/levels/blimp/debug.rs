//! Formas de colision reales de Hilda Berg y del avion para el visor de debug (tecla H).
use super::consts::*;
use super::game::game_ref;
use super::hits;
use crate::plane::peashot::{BASIC_BOX, SHRUNK_CIRCLE};
use crate::plane::projectiles::EX_BOX;
use crate::types::*;

/// Rellena `out` con `[tipo, x, y, a, b, angulo]` de todas las hitboxes vivas en Hilda Berg:
/// 0=jefe circulo, 1=jefe caja, 2=peligro caja, 3=peligro circulo, 4=parry circulo,
/// 6=peligro caja girada, 7=avion jugador, 8=proyectil jugador caja, 9=proyectil/super jugador circulo.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn blimp_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() || cap == 0 {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_BLIMP {
        return 0;
    }
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    let mut n = 0usize;
    for_each_shape(st, &mut |_tag, shape| {
        if n < buf.len() {
            buf[n] = shape;
            n += 1;
        }
    });
    n as u32
}

/// Entidad de cada forma de `blimp_debug_shapes` (mismo orden). Solo la usa el verificador A/V
/// (`avcheck`) para saber a que objeto de Unity corresponde cada forma.
pub mod tag {
    pub const PLANE: u8 = 1;
    pub const PARRY: u8 = 2;
    pub const SUPER: u8 = 3;
    pub const PEA: u8 = 4;
    pub const PEA_SHRUNK: u8 = 5;
    pub const EX: u8 = 6;
    pub const LADY: u8 = 7;
    pub const MOON: u8 = 8;
    pub const TAURUS: u8 = 9;
    pub const MOON_BOX: u8 = 10;
    pub const ENEMY_A: u8 = 11;
    pub const ENEMY_B: u8 = 12;
    pub const BULLET: u8 = 13;
    pub const BULLET_PINK: u8 = 14;
    pub const HA: u8 = 15;
    pub const GEMINI_BULLET: u8 = 16;
    pub const MAIN_ARROW: u8 = 17;
    pub const STAR_A: u8 = 18; // + kind (A, B, C, rosa)
    pub const ARROW: u8 = 22;
    pub const TORNADO: u8 = 23;
    pub const UFO_A: u8 = 24; // + kind
    pub const BEAM_A: u8 = 26; // + kind
    pub const GEMINI_ORB: u8 = 28;
}

/// Recorre las formas vivas: `f(tag, [tipo, x, y, a, b, angulo])`.
pub fn for_each_shape(st: &GameState, f: &mut dyn FnMut(u8, [f32; 6])) {
    let g = game_ref(st);
    let mut push = |t: u8, k: f32, x: f32, y: f32, a: f32, b: f32, ang: f32| f(t, [k, x, y, a, b, ang]);

    // Jugador (avion) y circulo de parry
    let (pcx, pcy, phw, phh) = hits::plane_box(g);
    if !g.plane.dead() {
        push(tag::PLANE, 7.0, pcx, pcy, phw, phh, 0.0);
        if g.plane.parrying() {
            push(tag::PARRY, 4.0, pcx, pcy, crate::plane::PARRY_RADIUS, 0.0, 0.0);
        }
    }
    // Super Bomb (collider de explosion)
    if let Some((sx, sy, sr)) = g.plane.sup.collider() {
        push(tag::SUPER, 9.0, sx, sy, sr, 0.0, 0.0);
    }
    // Proyectiles del jugador (peashot basico, EX, bombas)
    for (i, b) in st.bullets.iter().enumerate() {
        if !b.active {
            continue;
        }
        if g.arsenal.pea[i].shrunk {
            push(tag::PEA_SHRUNK, 9.0, b.x + SHRUNK_CIRCLE.0, b.y + SHRUNK_CIRCLE.1, SHRUNK_CIRCLE.2, 0.0, 0.0);
        } else {
            push(tag::PEA, 8.0, b.x + BASIC_BOX.0, b.y + BASIC_BOX.1, BASIC_BOX.2, BASIC_BOX.3, 0.0);
        }
    }
    for ex in &g.arsenal.ex {
        if ex.active {
            push(tag::EX, 8.0, ex.x + EX_BOX.0, ex.y + EX_BOX.1, EX_BOX.2, EX_BOX.3, 0.0);
        }
    }
    // Jefa / Luna / Taurus
    if let Some((bx, by, br)) = hits::boss_circle(g) {
        push(if g.moon_started { tag::MOON } else { tag::LADY }, 0.0, bx, by, br, 0.0, 0.0);
    }
    if let Some((bx, by, hw, hh)) = hits::taurus_box(g) {
        push(tag::TAURUS, 1.0, bx, by, hw, hh, 0.0);
    }
    if g.moon_started && g.moon.state >= 2 {
        for (ox, oy, hw, hh, ang) in MOON_BOXES {
            push(tag::MOON_BOX, 6.0, g.moon.x + ox, g.moon.y + oy, hw, hh, ang);
        }
    }
    // Canoneros
    for e in &g.enemies {
        if e.active && e.state != 4 {
            let (bx, by, hw, hh) = super::enemies::contact_box(e);
            push(if e.variant == 1 { tag::ENEMY_B } else { tag::ENEMY_A }, 2.0, bx, by, hw, hh, 0.0);
        }
    }
    // Balas / HA / Geminis / Flecha grande
    for s in &g.shots {
        if !s.active {
            continue;
        }
        match s.kind {
            0 => {
                let (bx, by) = hits::enemy_bullet_center(s);
                if s.parry {
                    push(tag::BULLET_PINK, 4.0, bx, by, PINK_BULLET_R, 0.0, 0.0);
                } else {
                    push(tag::BULLET, 3.0, bx, by, ENEMY_BULLET_R, 0.0, 0.0);
                }
            }
            1 => push(tag::HA, 2.0, s.x, s.y + SHOOT_OFF.1, SHOOT_HALF.0, SHOOT_HALF.1, 0.0),
            2 => {
                if let Some((cx, cy, hw, hh, a)) = hits::gemini_bullet_box(s) {
                    push(tag::GEMINI_BULLET, 6.0, cx, cy, hw, hh, a);
                }
            }
            _ => push(
                tag::MAIN_ARROW,
                2.0,
                s.x + MAIN_ARROW_OFF.0,
                s.y + MAIN_ARROW_OFF.1,
                MAIN_ARROW_HALF.0,
                MAIN_ARROW_HALF.1,
                0.0,
            ),
        }
    }
    // Estrellas, flechas teledirigidas, tornado, OVNIs y rayos
    for s in &g.stars {
        if s.active {
            let ox = hits::star_off(s.kind, s.flip);
            push(tag::STAR_A + s.kind.min(3), if s.kind == 3 { 4.0 } else { 3.0 }, s.x + ox, s.y, s.r, 0.0, 0.0);
        }
    }
    for a in &g.arrows {
        if a.active && a.hp > 0.0 {
            push(tag::ARROW, 3.0, a.x, a.y, ARROW_R, 0.0, 0.0);
        }
    }
    if g.tornado.active {
        let (x, y) = (g.tornado.x + TORNADO_OFF.0, g.tornado.y + TORNADO_OFF.1);
        push(tag::TORNADO, 2.0, x, y, TORNADO_HALF.0, TORNADO_HALF.1, 0.0);
    }
    // El orbe de Geminis (FlyingBlimp_GeminiShoot) tiene CircleCollider2D r 50 pero no DamageDealer ni
    // receptor: no daña ni detiene balas. Se lista con tipo 5 (solo informativo) para el verificador.
    if let Some(gm) = &g.gemini {
        push(tag::GEMINI_ORB, 5.0, gm.x, gm.y, GEMINI_ORB_R, 0.0, 0.0);
    }
    for u in &g.ufos {
        if !u.active {
            continue;
        }
        let k = u.kind.min(1);
        let (ox, oy, hw, hh) = UFO_BOX[u.kind as usize];
        push(tag::UFO_A + k, 2.0, u.x + ox, u.y + oy, hw, hh, 0.0);
        if let Some((bx, by, bhw, bhh)) = hits::ufo_beam_box(u) {
            push(tag::BEAM_A + k, 2.0, bx, by, bhw, bhh, 0.0);
        }
    }
}
