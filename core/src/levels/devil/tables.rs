// Colliders del Devil leidos de las tablas generadas desde los AnimationClip originales (colliders.rs).
// Ningun collider es fijo: el original los anima por fotograma (offset/tamano/radio/enabled).
use super::colliders::{HEAD_CLIPS, SIT_CLIPS};
use super::dragon_obb::{DRAGON_OBB, DRAGON_OBB_FPS};
use super::*;

/// Circulo del diablo sentado (fase 1) en mundo, o None si su collider esta apagado en ese fotograma.
pub(super) fn sitting_circle(body_anim: u8, t: f32) -> Option<(f32, f32, f32)> {
    let clip = match body_anim {
        ANIM_IDLE => 0,
        ANIM_RAM_START => 1,
        ANIM_RAM_LOOP => 2,
        ANIM_RAM_END => 3,
        ANIM_SPIDER_START => 4,
        ANIM_SPIDER_LOOP => 5,
        ANIM_SPIDER_END => 6,
        ANIM_DRAGON_START => 7,
        ANIM_DRAGON_END => 8,
        ANIM_TRIDENT_START => 9,
        ANIM_TRIDENT_END => 10,
        // Clips con el collider apagado (Enabled=0) mientras la araña o el dragon salen.
        ANIM_DRAGON_LEFT | ANIM_DRAGON_RIGHT | ANIM_DRAGON_MID_L | ANIM_DRAGON_MID_R | ANIM_SPIDER_FALL
        | ANIM_SPIDER_SPLAT | ANIM_SPIDER_UP => return None,
        // Sin curvas de collider: Unity conserva el valor del reposo.
        _ => return SIT_CLIPS[0].rows.first().map(|c| (c.1, c.2, c.3)),
    };
    let c = SIT_CLIPS[clip].at(t);
    c.0.then_some((c.1, c.2, c.3))
}

/// Cajas (x, y, mitad_ancho, mitad_alto) de la cabeza gigante: BoxCollider2D raiz y CollisionChild.
pub(super) fn giant_boxes(d: &DevilState, t: f32) -> [Option<(f32, f32, f32, f32)>; 2] {
    let idx = match d.p3_head_anim {
        a @ P3_HEAD_INTRO..=P3_HEAD_CRY => (a - P3_HEAD_INTRO) as usize,
        P3_HEAD_DEAD => 13,
        _ => return [None, None],
    };
    let g = HEAD_CLIPS[idx].at(t);
    let hx = d.p3_head_x;
    [g.0.then_some((hx + g.1, g.2, g.3 * 0.5, g.4 * 0.5)), g.5.then_some((hx + g.6, g.7, g.8 * 0.5, g.9 * 0.5))]
}

/// Caja orientada: centro, mitades y eje local x = (c, s).
#[derive(Clone, Copy, Debug, PartialEq)]
pub(super) struct Obb {
    pub x: f32,
    pub y: f32,
    pub hw: f32,
    pub hh: f32,
    pub c: f32,
    pub s: f32,
}

impl Obb {
    /// Esquinas en mundo (x0, y0, x1, y1, ...), en orden alrededor de la caja.
    pub fn corners(&self) -> [f32; 8] {
        let (ux, uy) = (self.c * self.hw, self.s * self.hw);
        let (vx, vy) = (-self.s * self.hh, self.c * self.hh);
        [
            self.x - ux - vx,
            self.y - uy - vy,
            self.x + ux - vx,
            self.y + uy - vy,
            self.x + ux + vx,
            self.y + uy + vy,
            self.x - ux + vx,
            self.y - uy + vy,
        ]
    }

    /// Caja alineada que la contiene (para el greybox y cualquier chequeo grueso).
    pub fn aabb(&self) -> (f32, f32, f32, f32) {
        let ex = (self.c * self.hw).abs() + (self.s * self.hh).abs();
        let ey = (self.s * self.hw).abs() + (self.c * self.hh).abs();
        (self.x, self.y, ex, ey)
    }

    /// Circulo contra la caja: el centro se pasa al espacio local de la caja.
    pub fn hits_circle(&self, cx: f32, cy: f32, r: f32) -> bool {
        let (dx, dy) = (cx - self.x, cy - self.y);
        let lx = dx * self.c + dy * self.s;
        let ly = -dx * self.s + dy * self.c;
        let qx = (lx.abs() - self.hw).max(0.0);
        let qy = (ly.abs() - self.hh).max(0.0);
        qx * qx + qy * qy <= r * r
    }

    /// Caja alineada (centro, mitades) contra la caja orientada (ejes separadores).
    pub fn hits_aabb(&self, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
        let (ex, ey) = {
            let (_, _, ex, ey) = self.aabb();
            (ex, ey)
        };
        let (dx, dy) = (bx - self.x, by - self.y);
        if dx.abs() >= ex + bhw || dy.abs() >= ey + bhh {
            return false;
        }
        // Ejes de la caja orientada: proyeccion de la caja alineada sobre cada uno.
        let pu = (dx * self.c + dy * self.s).abs();
        let ru = bhw * self.c.abs() + bhh * self.s.abs();
        let pv = (-dx * self.s + dy * self.c).abs();
        let rv = bhw * self.s.abs() + bhh * self.c.abs();
        pu < self.hw + ru && pv < self.hh + rv
    }
}

/// Collider `i` del dragon (0..11) en mundo para el fotograma de DEVIL_P1_DRAGON_ATK que se dibuja.
/// Las cajas giran y se mueven con el cuerpo (dragon_obb.rs), igual que los Collider del original.
pub(super) fn dragon_obb(d: &DevilState, i: usize) -> Option<Obb> {
    let frame = ((d.dragon_timer.max(0.0) * DRAGON_OBB_FPS) as usize).min(DRAGON_OBB.len() - 1);
    let (x, y, hw, hh, a) = *DRAGON_OBB[frame].get(i)?;
    if hw <= 0.0 {
        return None;
    }
    // El sprite se voltea cuando el dragon entra por la derecha: espejo en x (el angulo cambia de signo).
    let (fx, fa) = if d.dragon_left { (x, a) } else { (-x, -a) };
    Some(Obb { x: d.dragon_x + fx, y: d.dragon_y + y, hw, hh, c: cosf(fa), s: sinf(fa) })
}
