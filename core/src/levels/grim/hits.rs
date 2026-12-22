//! Quien recibe las balas, que se parrea y que lastima.
use super::dragon::DRAGON;
use super::marchers::{BREATH_BOX, BREATH_FIRE};
use super::*;

const P1: u8 = 1 << DRAGON_STAGE;
const LEFT: u8 = (1 << MARCH_STAGE) | (1 << HEADS_STAGE);

const fn boxed(role: HitRole, ox: f32, oy: f32, hw: f32, hh: f32, mask: u8) -> Hitbox {
    Hitbox::fixed(role, ox, oy, Shape::Box { hw, hh }).phases(mask)
}

/// Relativas a `Dragon` (fase 1) o a `LeftSideDragon` en x = -350 (fases 2 y 3).
static BOXES: HitTable<5, 0> = HitTable::new()
    // Head, Neck y Body de `Dragon/Damage`
    .with(boxed(HitRole::Both, 242.0, 292.0, 110.0, 54.0, P1))
    .with(boxed(HitRole::Both, 241.0, 75.0, 200.0, 25.0, P1))
    .with(Hitbox::fixed(HitRole::Both, 210.0, -136.0, Shape::Circle { r: 135.0 }).phases(P1))
    // DamageBox y su hijo Head
    .with(boxed(HitRole::Both, -215.0, 7.0, 147.5, 202.0, LEFT))
    .with(boxed(HitRole::Hazard, 99.0, -83.0, 20.0, 132.5, LEFT));

/// Cola: collider 50x800 desplazado (-60, 380).
pub fn tail_box(t: &dragon::TailState) -> (f32, f32, f32, f32) {
    (t.x - 60.0, t.y + 380.0, 25.0, 400.0)
}

fn round(x: f32, y: f32, r: f32) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Both }
}

impl GrimState {
    /// El dragon esta en pantalla y con sus colliders puestos.
    pub(super) fn boss_present(&self) -> bool {
        !self.life.dead && !self.entering && self.away_t < exit::OFFSTAGE
    }

    pub(super) fn boss_boxes(&self) -> impl Iterator<Item = PlacedBox> + use<> {
        let base = if self.stage == DRAGON_STAGE { (self.x, DRAGON.1) } else { (self.x, self.y) };
        let on = self.boss_present();
        BOXES.at(base.0, base.1, self.stage, self.t).iter().filter(move |_| on).map(|(_, b)| b)
    }

    fn aim_at(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let ball = self
            .balls
            .active()
            .iter()
            .position(|b| b.foe.alive && round(b.body.x, b.body.y, b.body.r).touches_circle(x, y, r));
        let boss = || self.boss_boxes().any(|b| b.role.is_hurt() && b.touches_circle(x, y, r));
        ball.map(|i| Target::Ball(i as u8)).or_else(|| boss().then_some(Target::Boss))
    }

    /// El dano no salta una fase: se detiene justo antes del umbral que sigue a la que se pelea.
    fn capped(&self, dmg: f32) -> f32 {
        let floor = match self.props().thresholds.get(self.stage as usize + 1) {
            Some(t) => self.life.max_hp * t + 0.5,
            None if (self.stage as usize) < self.props().thresholds.len() => 0.5,
            None => 0.0,
        };
        dmg.min((self.life.hp - floor).max(0.0))
    }

    fn hurt_boss(&mut self, state: &mut GameState, dmg: f32) {
        if !self.boss_present() {
            return;
        }
        match self.life.hit(state, self.capped(dmg)) {
            DamageOutcome::PhaseChanged(_) => {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                self.start_exit(state);
            }
            DamageOutcome::Knockout => {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                self.clear_shots();
            }
            _ => {}
        }
        self.update_sub();
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |b: PlacedBox| b.touches_box(px, py, hw, hh);
        let rect = |(x, y, w, h): (f32, f32, f32, f32)| box_box(x, y, w, h, px, py, hw, hh);
        let shot = |p: &Proj| p.kind != 0 && hit(round(p.x, p.y, p.r));
        self.boss_boxes().any(|b| b.role.is_hazard() && hit(b))
            || (self.tail.on && rect(tail_box(&self.tail)))
            || (self.breath.stage == BREATH_FIRE && self.stage == MARCH_STAGE && rect(BREATH_BOX))
            || self.torch_pose().is_some_and(|b| b.hits_box(px, py, hw, hh))
            || self.meteors.active().iter().any(|m| shot(&m.body))
            || self.rings.active().iter().any(shot)
            || self.spits.active().iter().any(shot)
            || self.balls.active().iter().any(|b| b.foe.alive && hit(round(b.body.x, b.body.y, b.body.r)))
            || self.marchers.active().iter().any(|m| {
                let (x, y, r) = m.circle();
                m.kind != 0 && r > 1.0 && hit(round(x, y, r))
            })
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
    !state.level_won && (g.target != Target::Boss || g.boss_present())
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    match core::mem::replace(&mut g.target, Target::Boss) {
        Target::Boss => g.hurt_boss(state, dmg),
        Target::Ball(i) => {
            let i = i as usize;
            g.balls[i].foe.damage(dmg);
            if g.balls[i].foe.alive && g.balls[i].foe.hp <= 0.0 {
                g.split_ball(state, i);
            }
        }
    }
    g.sync_enemy(state);
    *game(state) = g;
}

/// Solo los anillos rosas.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let g = game(state);
    let near = |p: &Proj| p.kind == 2 && round(p.x, p.y, p.r).touches_circle(px, py, PARRY_RADIUS);
    let Some(ring) = g.rings.active_mut().iter_mut().find(|p| near(p)) else { return false };
    ring.kind = 0;
    let (x, y) = (ring.x, ring.y);
    do_parry(state, x, y);
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    game_ref(state).touches_player(px, py, hw, hh)
}
