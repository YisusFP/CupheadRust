//! Proyectiles del avion (peashot, EX, bomba, explosion y bomba EX) contra los DamageReceiver de
//! Hilda Berg. Reemplaza a weapons::update_player_bullets en este nivel: aqui el peashot usa su
//! BoxCollider2D, su daño encogido y DestroyDistance (en modo avion no hay paredes que lo maten).
use super::consts::*;
use super::hits::{self, T_ARROW, T_BOSS, T_ENEMY, T_NONE};
use super::state::BlimpGame;
use crate::levels::common::{box_box, circle_box, obb_box};
use crate::plane::peashot::*;
use crate::plane::projectiles::*;
use crate::types::*;

/// Ids de receptor (< 64, bits de Boom::hit): 0 jefa/luna, luego canoneros, flechas, estrellas (reservado: no tienen
/// DamageReceiver), el hijo TaurusCollider (DamageReceiverChild: el daño va a la jefa) y los OVNIs
/// (FlyingBlimpLevelUFO tiene DamageReceiver con UFOHP 9999: las balas chocan y mueren en ellos).
const ID_ENEMY: u8 = 1;
const ID_ARROW: u8 = ID_ENEMY + MAX_ENEMIES as u8;
const ID_STAR: u8 = ID_ARROW + MAX_ARROWS as u8;
const ID_TAURUS: u8 = ID_STAR + MAX_STARS as u8;
const ID_UFO: u8 = ID_TAURUS + 1;
const ID_END: u8 = ID_UFO + MAX_UFO as u8;
const _: () = assert!(ID_END as usize <= 64);

#[derive(Clone, Copy, Debug)]
enum Shape {
    Circle(f32, f32, f32),
    Box(f32, f32, f32, f32),
    /// centro, semiejes y angulo (radianes)
    Obb(f32, f32, f32, f32, f32),
}

impl Shape {
    fn center(self) -> (f32, f32) {
        match self {
            Shape::Circle(x, y, _) | Shape::Box(x, y, _, _) | Shape::Obb(x, y, _, _, _) => (x, y),
        }
    }

    fn half(self) -> (f32, f32) {
        match self {
            Shape::Circle(_, _, r) => (r, r),
            Shape::Box(_, _, w, h) | Shape::Obb(_, _, w, h, _) => (w, h),
        }
    }
}

/// Circulo contra caja girada: el circulo pasa a ejes locales de la caja.
fn obb_circle(obb: (f32, f32, f32, f32, f32), x: f32, y: f32, r: f32) -> bool {
    let (cx, cy, hw, hh, ang) = obb;
    let (s, c) = (crate::math::sinf(ang), crate::math::cosf(ang));
    let (dx, dy) = (x - cx, y - cy);
    circle_box(dx * c + dy * s, -dx * s + dy * c, r, 0.0, 0.0, hw, hh)
}

/// Proyectil contra objetivo (los objetivos solo son circulos o cajas).
fn overlap(p: Shape, t: Shape) -> bool {
    match (p, t) {
        (Shape::Circle(x, y, r), Shape::Circle(a, b, q)) => (x - a) * (x - a) + (y - b) * (y - b) <= (r + q) * (r + q),
        (Shape::Circle(x, y, r), Shape::Box(a, b, w, h)) | (Shape::Box(a, b, w, h), Shape::Circle(x, y, r)) => {
            circle_box(x, y, r, a, b, w, h)
        }
        (Shape::Box(x, y, w, h), Shape::Box(a, b, u, v)) => box_box(x, y, w, h, a, b, u, v),
        (Shape::Obb(x, y, w, h, g), Shape::Box(a, b, u, v)) => obb_box(x, y, w, h, g, a, b, u, v),
        (Shape::Obb(x, y, w, h, g), Shape::Circle(a, b, r)) => obb_circle((x, y, w, h, g), a, b, r),
        _ => false,
    }
}

/// Collider del receptor `id`, o None si no esta activo (mismas formas que hits::circle_hits).
fn target(g: &BlimpGame, id: u8) -> Option<Shape> {
    if id == 0 {
        return hits::boss_circle(g).map(|(x, y, r)| Shape::Circle(x, y, r));
    }
    if id < ID_ARROW {
        let e = &g.enemies[(id - ID_ENEMY) as usize];
        return (e.active && e.state != 4).then_some(Shape::Box(
            e.x + ENEMY_OFF.0,
            e.y + ENEMY_OFF.1,
            ENEMY_HALF.0,
            ENEMY_HALF.1,
        ));
    }
    if id < ID_STAR {
        let a = &g.arrows[(id - ID_ARROW) as usize];
        return (a.active && a.hp > 0.0).then_some(Shape::Circle(a.x, a.y, ARROW_R));
    }
    if id == ID_TAURUS {
        return hits::taurus_box(g).map(|(x, y, w, h)| Shape::Box(x, y, w, h));
    }
    if id >= ID_UFO {
        let u = &g.ufos[(id - ID_UFO) as usize];
        let (ox, oy, hw, hh) = UFO_BOX[u.kind as usize];
        return u.active.then_some(Shape::Box(u.x + ox, u.y + oy, hw, hh));
    }
    // FlyingBlimpLevelStars no tiene DamageReceiver: ningun arma del avion las toca (los ids quedan
    // reservados para no mover la mascara de Boom::hit).
    None
}

/// FlyingBlimp_UFO_*/Beam: BoxCollider2D con CollisionChild y sin DamageReceiver. Plane_Weapon_Peashot_Basic
/// tiene CollisionDeath.Other = 1, asi que la bala muere en el rayo con projectileMissImpactSFX (Steam
/// 130144/142434: player_weapon_peashot_miss solo con un rayo encendido).
fn beam_hit(g: &BlimpGame, p: Shape) -> bool {
    g.ufos
        .iter()
        .filter(|u| u.active)
        .filter_map(hits::ufo_beam_box)
        .any(|(x, y, w, h)| overlap(p, Shape::Box(x, y, w, h)))
}

fn first_hit(g: &BlimpGame, p: Shape) -> Option<u8> {
    (0..ID_END).find(|&id| target(g, id).is_some_and(|t| overlap(p, t)))
}

/// DamageReceiver.TakeDamage del receptor `id`. `meter`: el proyectil viene de fireBasic
/// (OnDealDamage -> PlayerStatsManager.OnDealDamage, +0.0625 * daño sin descuento de amuleto).
fn damage(state: &mut GameState, id: u8, dmg: f32, meter: bool, use_charm: bool) {
    let applied = if use_charm { dmg * crate::weapons::loadout::charm_damage_mult(state) } else { dmg };
    {
        let g = super::game::game(state);
        let (t, i) = match id {
            0 | ID_TAURUS => (T_BOSS, 0),
            // UFOHP 9999 (Normal): en la practica nunca muere; el impacto solo detiene la bala y da barra.
            _ if id >= ID_UFO => (T_NONE, 0),
            _ if id < ID_ARROW => (T_ENEMY, id - ID_ENEMY),
            _ if id < ID_STAR => (T_ARROW, id - ID_ARROW),
            _ => (T_NONE, 0),
        };
        g.last_target = t;
        g.last_idx = i;
    }
    if id == 0 || id == ID_TAURUS {
        if hits::boss_takes_damage(super::game::game_ref(state)) {
            state.enemy.hit_flash = 0.125;
        }
        super::game::game(state).boss_flash();
    }
    super::game::apply_damage(state, applied);
    if meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
}

/// Whetstone en avion (PlanePlayerParryController : IParryAttack): 16 de dano al primer enemigo tocado.
pub fn try_whetstone(state: &mut GameState) -> bool {
    let (pcx, pcy, _, _) = hits::plane_box(super::game::game_ref(state));
    if let Some(id) = first_hit(super::game::game_ref(state), Shape::Circle(pcx, pcy, crate::plane::PARRY_RADIUS)) {
        damage(state, id, 16.0, false, false);
        return true;
    }
    false
}

/// CupheadLevelCamera.ContainsPoint(bounds.center, bounds.size / 2).
fn on_camera(s: Shape) -> bool {
    let ((x, y), (hw, hh)) = (s.center(), s.half());
    let b = crate::plane::SCREEN_BOUNDS;
    x >= b.left - hw && x <= b.right + hw && y >= b.ground - hh && y <= b.ceiling + hh
}

/// PlaneWeaponBombExProjectile.FindTarget: el collider en pantalla mas cercano al punto de mira.
fn find_target(g: &BlimpGame, aim: (f32, f32)) -> Option<u8> {
    // Sin `Option<(f32, _)>`: ver `plane::fight::find_target` (excepcion de la FPU en PSP).
    let (mut nearest, mut best) = (f32::MAX, None);
    for id in 0..ID_END {
        if let Some(s) = target(g, id).filter(|s| on_camera(*s)) {
            let (x, y) = s.center();
            let d = (aim.0 - x) * (aim.0 - x) + (aim.1 - y) * (aim.1 - y);
            if d < nearest {
                (nearest, best) = (d, Some(id));
            }
        }
    }
    best
}

/// Un cuadro de todos los proyectiles del avion (mueve, golpea y muere).
pub fn update(state: &mut GameState, dt: f32) {
    let can = state.hp > 0 && !state.level_won;
    // Peashot basico (BasicProjectile): se mueve, choca (y muere) y luego mira DestroyDistance.
    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        state.bullets[i].y += state.bullets[i].vy * dt;
        let (bx, by) = (state.bullets[i].x, state.bullets[i].y);
        let meta = super::game::game_ref(state).arsenal.pea[i];
        if can {
            let (shape, dmg) = if meta.shrunk {
                let (ox, oy, r) = SHRUNK_CIRCLE;
                (Shape::Circle(bx + ox, by + oy, r), DAMAGE * SHRUNK_DAMAGE_MULT)
            } else {
                let (ox, oy, hw, hh) = BASIC_BOX;
                (Shape::Box(bx + ox, by + oy, hw, hh), DAMAGE)
            };
            if let Some(id) = first_hit(super::game::game_ref(state), shape) {
                state.bullets[i].active = false;
                damage(state, id, dmg, true, true);
                // BasicProjectile.OnCollisionDie contra un DamageReceiver (o DamageReceiverChild) encendido.
                super::game::game(state).psfx |= crate::plane::sfx::PSFX_SHOOT_HIT;
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                continue;
            }
            if beam_hit(super::game::game_ref(state), shape) {
                state.bullets[i].active = false;
                super::game::game(state).psfx |= crate::plane::sfx::PSFX_PEASHOT_MISS;
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                continue;
            }
        }
        if (bx - meta.start_x).abs() >= meta.destroy_distance as f32 {
            state.bullets[i].active = false;
            if meta.shrunk {
                // DestroyDistanceAnimated: muere con su animacion
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            }
            continue;
        }
        // BasicProjectile.DestroyedAfterLeavingScreen: CupheadLevelCamera.ContainsPoint(pos, (150, 150)); una
        // vez visto, se destruye al salir (Steam: ninguna bala pasa de x ~790).
        let mut seen = super::game::game(state).arsenal.pea[i].variant & crate::plane::projectiles::PEA_SEEN != 0;
        let gone = super::shots::left_screen(state.shake_x, state.shake_y, bx, by, &mut seen);
        if seen {
            super::game::game(state).arsenal.pea[i].variant |= crate::plane::projectiles::PEA_SEEN;
        }
        if gone {
            state.bullets[i].active = false;
        }
    }
    let mut ars = super::game::game_ref(state).arsenal;
    // Explosiones antes que bombas: la creada en este cuadro entra en contacto el siguiente.
    for k in 0..MAX_BOOMS {
        let b = ars.booms[k];
        if !b.active {
            continue;
        }
        if can && b.collider_on() {
            for id in 0..ID_END {
                let hit = target(super::game::game_ref(state), id)
                    .is_some_and(|t| overlap(Shape::Circle(b.x, b.y, BOOM_RADIUS * BOMB_SIZE_EXPLOSION), t));
                if hit && ars.booms[k].hit & (1u64 << id) == 0 {
                    ars.booms[k].hit |= 1u64 << id;
                    damage(state, id, BOMB_DAMAGE, false, true);
                }
            }
        }
        ars.booms[k].step(dt);
    }
    for k in 0..MAX_EX {
        if !ars.ex[k].active {
            continue;
        }
        ars.ex[k].step(dt);
        if !can {
            continue;
        }
        let e = ars.ex[k];
        let (ox, oy, hw, hh) = e.collider();
        let shape = Shape::Box(e.x + ox, e.y + oy, hw, hh);
        for id in 0..ID_END {
            let hit = target(super::game::game_ref(state), id).is_some_and(|t| overlap(shape, t));
            if hit && ars.ex[k].timers.try_hit(id, crate::plane::projectiles::EX_DAMAGE_RATE) {
                damage(state, id, crate::plane::peashot::EX_DAMAGE, false, true);
                ars.ex[k].on_deal_damage();
                super::game::game(state).psfx |= crate::plane::sfx::PSFX_EX_CHOMP;
            }
        }
    }
    for k in 0..MAX_BOMBS {
        if !ars.bombs[k].active {
            continue;
        }
        ars.bombs[k].step(dt);
        let b = ars.bombs[k];
        if can && let Some(id) = first_hit(super::game::game_ref(state), Shape::Box(b.x, b.y, BOMB_BOX.0, BOMB_BOX.1)) {
            damage(state, id, BOMB_DAMAGE, true, true);
            ars.bombs[k].active = false;
            ars.add_boom(b.x, b.y);
        }
    }
    for k in 0..MAX_BEX {
        if !ars.bex[k].active {
            continue;
        }
        let g = super::game::game_ref(state);
        if ars.bex[k].needs_target {
            ars.bex[k].needs_target = false;
            ars.bex[k].target = find_target(g, ars.bex[k].aim_point());
        }
        let tpos = ars.bex[k].target.and_then(|id| target(g, id)).map(|s| s.center());
        ars.bex[k].step(tpos, dt);
        if !can || !ars.bex[k].active {
            continue;
        }
        let (x, y, hw, hh, a) = ars.bex[k].obb();
        if let Some(id) = first_hit(super::game::game_ref(state), Shape::Obb(x, y, hw, hh, a)) {
            damage(state, id, BEX_DAMAGE, false, true);
            ars.bex[k].active = false;
        }
    }
    super::game::game(state).arsenal = ars;
}

/// PlaneSuperBomb (AbstractPlaneSuper.OnCollisionEnemy -> DamageDealer.DealDamage): el CircleCollider2D
/// de la explosion daña a cada receptor que toca, cada uno con su temporizador (38 cada 0.25 s).
/// DamageSource.Super no suma barra. Corre en la fase de fisica, con el collider del ultimo Animator.
pub fn super_hits(state: &mut GameState) {
    if state.hp <= 0 || state.level_won {
        return;
    }
    let Some((x, y, r)) = super::game::game_ref(state).plane.sup.collider() else { return };
    use crate::plane::super_bomb::{DAMAGE as SUPER_DAMAGE, DAMAGE_RATE as SUPER_RATE};
    for id in 0..ID_END {
        let touching = target(super::game::game_ref(state), id).is_some_and(|t| overlap(Shape::Circle(x, y, r), t));
        if touching && super::game::game(state).plane.sup.timers.try_hit(id, SUPER_RATE) {
            damage(state, id, SUPER_DAMAGE, false, false);
            if id == 0 || id == ID_TAURUS {
                if hits::boss_takes_damage(super::game::game_ref(state)) {
                    let mut held = 0;
                    crate::levels::hit_pause::start(state, &mut held);
                    super::game::game(state).held = held;
                }
                super::game::game(state).plane.sup.boss_hits += 1;
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn obb_circle_matches_axis_aligned_case() {
        assert!(obb_circle((0.0, 0.0, 10.0, 5.0, 0.0), 14.0, 0.0, 5.0));
        assert!(!obb_circle((0.0, 0.0, 10.0, 5.0, 0.0), 16.0, 0.0, 5.0));
        // girada 90 grados el lado largo queda vertical
        let q = core::f32::consts::FRAC_PI_2;
        assert!(obb_circle((0.0, 0.0, 10.0, 5.0, q), 0.0, 14.0, 5.0));
        assert!(!obb_circle((0.0, 0.0, 10.0, 5.0, q), 14.0, 0.0, 5.0));
    }
}
