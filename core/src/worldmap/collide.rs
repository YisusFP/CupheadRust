// Colisiones del jugador del mapa contra segmentos, circulos y cajas (MapPlayerMotor + Physics2D)
// Extraido de mod.rs (sin cambios de logica).
use super::*;

fn push_circle_from_segment(px: &mut f32, py: &mut f32, r: f32, x0: f32, y0: f32, x1: f32, y1: f32) {
    let dx = x1 - x0;
    let dy = y1 - y0;
    let len_sq = dx * dx + dy * dy;
    if len_sq < 1e-8 {
        return;
    }
    let t = (((*px - x0) * dx + (*py - y0) * dy) / len_sq).clamp(0.0, 1.0);
    let cx = x0 + t * dx;
    let cy = y0 + t * dy;
    let vx = *px - cx;
    let vy = *py - cy;
    let d_sq = vx * vx + vy * vy;
    if d_sq < r * r && d_sq > 1e-10 {
        let d = sqrtf(d_sq);
        let push = r - d;
        *px += (vx / d) * push;
        *py += (vy / d) * push;
    }
}

fn push_circle_from_circle(px: &mut f32, py: &mut f32, pr: f32, cx: f32, cy: f32, cr: f32) {
    let vx = *px - cx;
    let vy = *py - cy;
    let min_d = pr + cr;
    let d_sq = vx * vx + vy * vy;
    if d_sq < min_d * min_d && d_sq > 1e-10 {
        let d = sqrtf(d_sq);
        let push = min_d - d;
        *px += (vx / d) * push;
        *py += (vy / d) * push;
    }
}

fn push_circle_from_box(px: &mut f32, py: &mut f32, r: f32, bx: f32, by: f32, hw: f32, hh: f32) {
    let cx = (*px).clamp(bx - hw, bx + hw);
    let cy = (*py).clamp(by - hh, by + hh);
    let vx = *px - cx;
    let vy = *py - cy;
    let d_sq = vx * vx + vy * vy;
    if d_sq < r * r && d_sq > 1e-10 {
        let d = sqrtf(d_sq);
        let push = r - d;
        *px += (vx / d) * push;
        *py += (vy / d) * push;
    }
}

pub(super) fn resolve_map_collisions(px: &mut f32, py: &mut f32) {
    let r = MAP_PLAYER_RADIUS;
    for _ in 0..3 {
        for seg in MAP_SEGMENTS {
            push_circle_from_segment(px, py, r, seg[0], seg[1], seg[2], seg[3]);
        }
        for cir in MAP_CIRCLES {
            push_circle_from_circle(px, py, r, cir[0], cir[1], cir[2]);
        }
        for bx in MAP_BOXES {
            push_circle_from_box(px, py, r, bx[0], bx[1], bx[2], bx[3]);
        }
        *px = (*px).clamp(MAP_LEFT + r, MAP_RIGHT - r);
        *py = (*py).clamp(MAP_BOTTOM + r, MAP_TOP - r);
    }
}
