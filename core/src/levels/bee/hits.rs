//! Quien recibe las balas, que se parrea y que lastima.
use super::airplane::{BOLT_R, CORE, Flight};
use super::chain::{BODY_HH, BODY_HW, HEAD_R, SPIT_HH, SPIT_HW};
use super::guard::GRUNT_R;
use super::queen::FOLLOWER_R;
use super::*;

/// Cuadros entre dos parry al mismo seguidor (0.4 s).
const PARRY_COOLDOWN: u16 = 24;

fn round(x: f32, y: f32, r: f32) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Both }
}

fn rect((x, y, hw, hh): (f32, f32, f32, f32)) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Box { hw, hh }, role: HitRole::Both }
}

/// Triangulo contra caja (ejes separadores: los de la caja y las tres normales).
fn triangle_box(c: [(f32, f32); 3], px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let rel = c.map(|(x, y)| (x - px, y - py));
    let apart = |ax: f32, ay: f32| {
        let dots = rel.map(|(x, y)| x * ax + y * ay);
        let reach = hw * ax.abs() + hh * ay.abs();
        dots.iter().all(|&d| d > reach) || dots.iter().all(|&d| d < -reach)
    };
    let normal = |i: usize| {
        let (a, b) = (rel[i], rel[(i + 1) % 3]);
        apart(a.1 - b.1, b.0 - a.0)
    };
    !(apart(1.0, 0.0) || apart(0.0, 1.0) || normal(0) || normal(1) || normal(2))
}

impl BeeState {
    /// Los colliders del jefe (policia, reina o avion): reciben balas y lastiman.
    pub(super) fn boss_parts(&self) -> [Option<PlacedBox>; 3] {
        if self.life.dead {
            return [None; 3];
        }
        let guard = self.guard.circle().map(|(x, y, r)| round(x, y, r));
        let body = match self.queen.act {
            // El torso queda arriba en MID (300) mientras la cabeza baja en cadena: nunca poner hitbox en la cadena.
            Act::Chain => self.chain_body().map(|y| rect((self.queen.x, y.max(chain::MID) + 60.0, BODY_HW, BODY_HH))),
            // Steam 222556: desactivada en warning_2 (t < 90) y fly_down (t >= 543); entre t = 320 y 328 pasa de
            // (-50, y + 60, 80, 135) a (-50, y + 10, 80, 150).
            Act::Morph if (90..543).contains(&self.queen.t) => {
                let u = ((f32::from(self.queen.t) - 320.0) / 8.0).clamp(0.0, 1.0);
                let k = u * u * (3.0 - 2.0 * u);
                Some(rect((self.queen.x - 50.0, self.queen.y + 60.0 - 50.0 * k, 80.0, 135.0 + 15.0 * k)))
            }
            Act::Morph => None,
            _ => self.queen.spell_box().map(rect),
        };
        let p = &self.plane;
        let extra = if !matches!(p.flight, Flight::Away | Flight::Dead) {
            Some(rect((p.x + CORE.0, p.y + CORE.1, CORE.2, CORE.3)))
        } else {
            self.head().map(|(x, y)| round(x, y - 65.0, HEAD_R))
        };
        [guard, body, extra]
    }

    /// Lo que persiguen las balas teledirigidas: el primer collider del jefe que este en pantalla.
    pub(super) fn main_target(&self) -> Option<(f32, f32, f32, f32)> {
        let on = |b: &PlacedBox| b.x.abs() < 700.0 && b.y.abs() < 420.0;
        self.boss_parts().into_iter().rev().flatten().find(on).map(|b| {
            let (hw, hh) = match b.shape {
                Shape::Box { hw, hh } => (hw, hh),
                Shape::Circle { r } => (r, r),
            };
            (b.x, b.y, hw, hh)
        })
    }

    fn aim_at(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let touches = |b: PlacedBox| b.touches_circle(x, y, r);
        let grunt = self
            .grunts
            .active()
            .iter()
            .position(|g| g.alive && g.case_t == 0 && touches(round(g.x, g.y - 10.0, GRUNT_R)));
        let shield = || self.followers.active().iter().any(|f| f.alive && touches(round(f.x, f.y, FOLLOWER_R)));
        let boss = || self.boss_parts().into_iter().flatten().any(touches);
        grunt
            .map(|i| Target::Grunt(i as u8))
            .or_else(|| boss().then_some(Target::Boss))
            .or_else(|| shield().then_some(Target::Shield))
    }

    fn hurt_boss(&mut self, state: &mut GameState, dmg: f32) {
        if self.boss_parts().iter().all(Option::is_none) {
            return;
        }
        // solo el policia estalla al cambiar de fase (la reina no tiene `LevelBossDeathExploder` hasta el K.O.)
        let guarding = self.life.phase == 0;
        match self.life.hit(state, dmg) {
            DamageOutcome::PhaseChanged(_) if guarding => {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                self.bursts.start();
            }
            DamageOutcome::Knockout => {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                self.clear_shots();
                // en Simple se acaba colgando: la cadena se queda donde estaba
                if self.queen.act != Act::Chain {
                    self.queen.act = Act::Gone;
                }
                if self.plane.flight != Flight::Away {
                    self.plane.flight = Flight::Dead;
                    self.plane.t = 0;
                }
            }
            _ => {}
        }
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |b: PlacedBox| b.touches_box(px, py, hw, hh);
        let shot = |p: &Proj| p.kind != 0 && hit(round(p.x, p.y, p.r));
        let intro = self.props();
        self.boss_parts().into_iter().flatten().any(hit)
            || self.saws().iter().flatten().any(|s| s.touches_box(px, py, hw, hh))
            || self.dome_touches(px, py, hw, hh)
            || self.bombs.active().iter().any(|b| {
                let (x, y, r) = b.circle();
                b.alive && hit(round(x, y, r))
            })
            || self.bits.active().iter().any(shot)
            || self.seeds.active().iter().any(shot)
            || self.grunts.active().iter().any(|g| g.alive && g.case_t == 0 && hit(round(g.x, g.y - 10.0, GRUNT_R)))
            || self
                .triangles
                .active()
                .iter()
                .any(|t| t.alive && t.t >= intro.triangle.intro && triangle_box(t.corners(), px, py, hw, hh))
            || self
                .followers
                .active()
                .iter()
                .any(|f| f.alive && f.t >= intro.follower.intro && hit(round(f.x, f.y, FOLLOWER_R)))
            || self.spits.active().iter().any(|s| s.alive && hit(rect((s.x, s.y, SPIT_HW, SPIT_HH))))
            || self.bolts.active().iter().any(|b| b.alive && hit(round(b.x, b.y, BOLT_R)))
    }
}

/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    let hit = g.aim_at(x, y, r);
    g.target = hit.unwrap_or(Target::Boss);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    !state.level_won && (g.target != Target::Boss || g.boss_parts().iter().any(Option::is_some))
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    match core::mem::replace(&mut g.target, Target::Boss) {
        Target::Boss => g.hurt_boss(state, dmg),
        Target::Grunt(i) => {
            let grunt = &mut g.grunts[i as usize];
            grunt.hp -= dmg;
            grunt.flash = 0.125;
            if grunt.hp <= 0.0 && grunt.case_t == 0 {
                grunt.case_t = 1;
                let (x, y) = (grunt.x, grunt.y);
                g.scenery.add(FxKind::Pop, x, y);
            }
        }
        Target::Shield => {}
    }
    g.sync_enemy(state);
    *game(state) = g;
}

/// Balas rosas (bombas y puntas del triangulo) y seguidores.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let g = game(state);
    let near = |p: &Proj| p.kind == 2 && round(p.x, p.y, p.r).touches_circle(px, py, PARRY_RADIUS);
    let pink = g.bits.active_mut().iter_mut().find(|p| near(p));
    if let Some(p) = pink.or_else(|| g.seeds.active_mut().iter_mut().find(|p| near(p))) {
        p.kind = 0;
        let (x, y) = (p.x, p.y);
        do_parry(state, x, y);
        return true;
    }
    // el seguidor no se destruye: da un cuarto de carta y espera antes de dejarse otra vez
    let follower = g
        .followers
        .active_mut()
        .iter_mut()
        .find(|f| f.alive && f.cooldown == 0 && round(f.x, f.y, FOLLOWER_R).touches_circle(px, py, PARRY_RADIUS));
    let Some(f) = follower else { return false };
    f.cooldown = PARRY_COOLDOWN;
    let (x, y) = (f.x, f.y);
    do_quarter_parry(state, x, y);
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    game_ref(state).touches_player(px, py, hw, hh)
}
