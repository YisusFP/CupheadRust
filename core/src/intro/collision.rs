// Extraido de intro/mod.rs (sin cambios de logica).
use super::*;

pub(super) fn resolve_horizontal(
    p: &mut IntroPlayer,
    prev_x: f32,
    half_w: f32,
    min_x: f32,
    max_x: f32,
    solids: &[SolidBox],
) {
    let ph = player_height(p);
    let py0 = p.y + 4.0;
    let py1 = p.y + ph;
    for sb in solids {
        if py1 > sb.y0 && py0 < sb.y1 && p.x + half_w > sb.x0 && p.x - half_w < sb.x1 {
            if prev_x <= sb.x0 {
                p.x = sb.x0 - half_w;
            } else if prev_x >= sb.x1 {
                p.x = sb.x1 + half_w;
            } else if (p.x - sb.x0).abs() < (p.x - sb.x1).abs() {
                p.x = sb.x0 - half_w;
            } else {
                p.x = sb.x1 + half_w;
            }
        }
    }
    p.x = p.x.clamp(min_x, max_x);
}

/// LevelPlayerMotor.HandleRaycasts acepta el suelo desde 20 px por encima de el.
pub(super) const LAND_TOLERANCE: f32 = 20.0;

/// Tras aterrizar, Move() pone los pies sobre la superficie al empezar el cuadro siguiente (Steam house 205615 f716-717).
pub(super) fn settle_on_surface(p: &mut IntroPlayer, half_w: f32, ground_y: f32, solids: &[SolidBox], plats: &[OneWayPlat]) {
    let over = |x0: f32, x1: f32| p.x + half_w > x0 && p.x - half_w < x1;
    let tops = solids.iter().filter(|s| over(s.x0, s.x1)).map(|s| s.y1);
    let tops = tops.chain(plats.iter().filter(|s| over(s.x0, s.x1)).map(|s| s.y));
    let near = tops.chain([ground_y]).filter(|top| (p.y - top).abs() <= LAND_TOLERANCE);
    if let Some(top) = near.reduce(f32::max) {
        p.y = top;
    }
}

pub(super) fn has_support_below(
    x: f32,
    y: f32,
    half_w: f32,
    ground_y: f32,
    solids: &[SolidBox],
    plats: &[OneWayPlat],
    dropping: bool,
) -> bool {
    if (y - ground_y).abs() <= 2.5 {
        return true;
    }
    for sb in solids {
        if x + half_w > sb.x0 && x - half_w < sb.x1 && (y - sb.y1).abs() <= 2.5 {
            return true;
        }
    }
    if !dropping {
        for pl in plats {
            if x + half_w > pl.x0 && x - half_w < pl.x1 && (y - pl.y).abs() <= 2.5 {
                return true;
            }
        }
    }
    false
}

pub(super) fn is_on_one_way(x: f32, y: f32, half_w: f32, plats: &[OneWayPlat]) -> bool {
    for pl in plats {
        if x + half_w > pl.x0 && x - half_w < pl.x1 && (y - pl.y).abs() <= 2.5 {
            return true;
        }
    }
    false
}

pub(super) fn step_projectiles(
    bullets: &mut [IntroBullet; MAX_INTRO_BULLETS],
    ex_bullets: &mut [IntroExBullet; MAX_INTRO_EX],
    dt: f32,
    min_x: f32,
    max_x: f32,
) {
    for b in bullets.iter_mut() {
        if !b.active {
            continue;
        }
        b.x += b.vx * dt;
        b.y += b.vy * dt;
        if b.x < min_x - 80.0 || b.x > max_x + 80.0 || b.y < -420.0 || b.y > 540.0 {
            b.active = false;
        }
    }

    for ex in ex_bullets.iter_mut() {
        if !ex.active {
            continue;
        }
        ex.anim_time += dt;
        if ex.dead {
            if ex.anim_time >= 0.375 {
                ex.active = false;
            }
            continue;
        }
        if ex.hit_cd > 0.0 {
            ex.hit_cd = (ex.hit_cd - dt).max(0.0);
        }
        if ex.freeze_timer > 0.0 {
            ex.freeze_timer = (ex.freeze_timer - dt).max(0.0);
            continue;
        }
        ex.x += ex.vx * dt;
        ex.y += ex.vy * dt;
        if ex.x < min_x - 120.0 || ex.x > max_x + 120.0 || ex.y < -460.0 || ex.y > 580.0 {
            ex.active = false;
        }
    }
}

/// AbstractLevelInteractiveEntity.PlayerWithinDistance: distancia 2D al punto de interaccion.
pub(super) fn within(x: f32, y: f32, cx: f32, cy: f32, r: f32) -> bool {
    let (dx, dy) = (x - cx, y - cy);
    dx * dx + dy * dy <= r * r
}

pub(super) fn hits_solid(x: f32, y: f32, solids: &[SolidBox]) -> bool {
    solids.iter().any(|sb| x >= sb.x0 && x <= sb.x1 && y >= sb.y0 && y <= sb.y1)
}
