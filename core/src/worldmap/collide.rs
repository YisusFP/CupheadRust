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

/// Barreras de progresion de Inkwell Isle 1 (EdgeCollider2D de ToDisable en scene_map_world_1.unity).
/// Bit i de `unlocked_gates`: 0=Veggies(Stairs 3), 1=Slime(Stairs 1), 2=Forest(Bridge 2),
/// 3=Tree(Stairs 2), 4=Frogs(Bridge 3), 5=Blimp(Stairs 5), 6=Flower(Stairs 4), 7=ShmupTut(Bridge 4).
const GATE_POLYLINES: [(u16, &[[f32; 2]]); 8] = [
    (super::MAP_GATE_VEGGIES, &[[0.594, -4.759], [-0.856, -6.124], [-1.086, -5.925], [0.362, -4.488]]),
    (super::MAP_GATE_SLIME, &[[-2.093, 5.468], [-0.37, 5.351], [-0.375, 4.749], [-2.1, 4.733]]),
    (super::MAP_GATE_FOREST, &[[2.605, 2.237], [2.807, 0.449], [1.399, 0.301], [1.501, 1.985]]),
    (super::MAP_GATE_TREE, &[[4.978, 3.597], [6.534, 2.007], [6.303, 1.735], [4.787, 3.132]]),
    (super::MAP_GATE_FROGS, &[[5.181, -2.878], [7.784, -4.359], [6.427, -5.427], [3.643, -2.951]]),
    (super::MAP_GATE_BLIMP, &[[10.739, 5.664], [12.01, 5.662], [12.04, 4.892], [10.738, 4.986]]),
    (super::MAP_GATE_FLOWER, &[[13.674, 0.071], [12.224, -1.294], [11.994, -1.095], [13.442, 0.342]]),
    (super::MAP_GATE_SHMUP_TUT, &[[8.488, 7.85], [8.729, 6.406], [8.385, 6.388], [7.457, 7.231], [8.3, 8.339]]),
];

/// Islas 2 y 3: los EdgeCollider2D y CircleCollider2D de la escena, con lo que cada compuerta pone o quita.
fn resolve_isle(isle: &Isle, px: &mut f32, py: &mut f32, unlocked_gates: u16) {
    let r = MAP_PLAYER_RADIUS;
    let (left, right, bottom, top) = isle.bounds;
    for _ in 0..3 {
        for wall in isle.walls.iter().filter(|w| w.when.holds(w.gate, unlocked_gates)) {
            for w in wall.points.windows(2) {
                push_circle_from_segment(px, py, r, w[0][0], w[0][1], w[1][0], w[1][1]);
            }
        }
        for c in isle.circles.iter().filter(|c| c.when.holds(c.gate, unlocked_gates)) {
            push_circle_from_circle(px, py, r, c.x, c.y, c.r);
        }
        *px = (*px).clamp(left + r, right - r);
        *py = (*py).clamp(bottom + r, top - r);
    }
}

/// MapLayerChanger.OnTriggerStay2D: el orden de dibujo que le pone al jugador la linea que toca. Si toca dos (van en
/// parejas, a menos de su radio), manda la mas cercana: al soltarlas queda la ultima, como en Unity.
pub(super) fn passage_order(world: u8, x: f32, y: f32, unlocked_gates: u16) -> Option<i16> {
    let mut best = (None, MAP_PLAYER_RADIUS * MAP_PLAYER_RADIUS);
    let passages = isle(world).map_or(MAP_PASSAGES, |i| i.passages);
    for p in passages.iter().filter(|p| p.when.holds(p.gate, unlocked_gates)) {
        for w in p.points.windows(2) {
            let ([ax, ay], [bx, by]) = (w[0], w[1]);
            let (dx, dy) = (bx - ax, by - ay);
            let t = (((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy)).clamp(0.0, 1.0);
            let (vx, vy) = (x - ax - t * dx, y - ay - t * dy);
            let d2 = vx * vx + vy * vy;
            if d2 <= best.1 {
                best = (Some(p.order), d2);
            }
        }
    }
    best.0
}

/// Orden con el que aparece el jugador, sin haber cruzado ningun MapLayerChanger: en la isla 1 se puede volver a la meseta
/// norte (tutorial de avion) y ahi va por encima de ella.
pub(super) fn start_order(world: u8, x: f32, y: f32) -> u8 {
    let above = |w: &[[f32; 2]]| {
        let ([ax, ay], [bx, by]) = (w[0], w[1]);
        x >= ax && x < bx && y > ay + (by - ay) * (x - ax) / (bx - ax)
    };
    if world == 1 && y < 8.0 && MAP_DECK_EDGE.windows(2).any(above) { MAP_RAISED as u8 } else { 0 }
}

pub(super) fn resolve_map_collisions(world: u8, px: &mut f32, py: &mut f32, unlocked_gates: u16) {
    if let Some(isle) = isle(world) {
        return resolve_isle(isle, px, py, unlocked_gates);
    }
    let r = MAP_PLAYER_RADIUS;
    for _ in 0..3 {
        for seg in MAP_SEGMENTS {
            push_circle_from_segment(px, py, r, seg[0], seg[1], seg[2], seg[3]);
        }
        for &(bit, pts) in &GATE_POLYLINES {
            if unlocked_gates & bit == 0 {
                for w in pts.windows(2) {
                    push_circle_from_segment(px, py, r, w[0][0], w[0][1], w[1][0], w[1][1]);
                }
            }
        }
        for cir in MAP_CIRCLES {
            let chip = (cir[0], cir[1]) == MAP_CHIP && unlocked_gates & MAP_STORY_CHIP != 0;
            let (x, y) = if chip { MAP_CHIP_AFTER } else { (cir[0], cir[1]) };
            push_circle_from_circle(px, py, r, x, y, cir[2]);
        }
        for bx in MAP_BOXES {
            push_circle_from_box(px, py, r, bx[0], bx[1], bx[2], bx[3]);
        }
        *px = (*px).clamp(MAP_LEFT + r, MAP_RIGHT - r);
        *py = (*py).clamp(MAP_BOTTOM + r, MAP_TOP - r);
    }
}
