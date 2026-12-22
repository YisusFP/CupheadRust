//! Quien recibe las balas, que se parrea y que lastima.
use super::dragon::DRAGON;
use super::marchers::{BREATH_BOX, BREATH_FIRE};
use super::*;

/// Cola: collider 50x800 desplazado (-60, 380).
pub fn tail_box(t: &dragon::TailState) -> (f32, f32, f32, f32) {
    (t.x + t.dx(), t.y + 380.0, 25.0, 400.0)
}

fn round(x: f32, y: f32, r: f32) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Both }
}

/// Collider de una bola: se mece y crece con su animacion.
pub fn ball_circle(b: &heads::Ball) -> (f32, f32, f32) {
    let (dx, dy, r) = pose::orb(b.body.t, b.body.vx, b.body.vy);
    (b.body.x + dx, b.body.y + dy, r)
}

fn ball_shape(b: &heads::Ball) -> PlacedBox {
    let (x, y, r) = ball_circle(b);
    round(x, y, r)
}

impl GrimState {
    /// El dragon esta en pantalla y con sus colliders puestos.
    pub(super) fn boss_present(&self) -> bool {
        !self.life.dead && !self.entering && self.away_t < exit::OFFSTAGE
    }

    /// Los colliders del jefe en este cuadro.
    pub(super) fn boss_parts(&self) -> impl Iterator<Item = pose::Part> + use<> {
        let parts = if self.stage == DRAGON_STAGE {
            pose::dragon_parts(self.clip, self.clip_t, (self.x, DRAGON.1)).map(Some)
        } else {
            let [body, head] = if self.entering {
                let landing = self.exit_t - exit::LAND_AT;
                pose::side_entering(self.x, landing < 0.0, landing)
            } else if self.stage == HEADS_STAGE {
                pose::side_heads()
            } else if self.leaving {
                pose::side_folding(self.exit_t >= exit::FOLD)
            } else {
                pose::side_marching()
            };
            [body, head, None]
        };
        let on = self.boss_present();
        parts.into_iter().flatten().filter(move |_| on)
    }

    fn aim_at(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let ball = self.balls.active().iter().position(|b| b.foe.alive && ball_shape(b).touches_circle(x, y, r));
        let boss = || self.boss_parts().any(|b| b.role.is_hurt() && b.touches_circle(x, y, r));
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
                self.start_exit();
            }
            DamageOutcome::Knockout => {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                self.stop_attacks();
                self.play(if self.stage == HEADS_STAGE { anim::Clip::HeadsBurn } else { anim::Clip::SideBurn });
            }
            _ => {}
        }
        self.update_sub();
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        if self.life.dead {
            return false;
        }
        let hit = |b: PlacedBox| b.touches_box(px, py, hw, hh);
        let rect = |(x, y, w, h): (f32, f32, f32, f32)| box_box(x, y, w, h, px, py, hw, hh);
        let shot = |p: &Proj| p.kind != 0 && hit(round(p.x, p.y, p.r));
        self.boss_parts().any(|b| b.role.is_hazard() && b.touches_box(px, py, hw, hh))
            || (self.tail.on && rect(tail_box(&self.tail)))
            || (self.breath.stage == BREATH_FIRE && self.stage == MARCH_STAGE && rect(BREATH_BOX))
            || self.flame().is_some_and(rect)
            || self.meteors.active().iter().any(|m| shot(&m.body))
            || self.rings.active().iter().any(shot)
            || self.spits.active().iter().any(shot)
            || self.balls.active().iter().any(|b| b.foe.alive && hit(ball_shape(b)))
            || self.marchers.active().iter().any(|m| {
                if m.kind == marchers::LEADER {
                    return rect(m.leader_box());
                }
                let (x, y, r) = m.circle();
                m.kind != 0 && hit(round(x, y, r))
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
                g.split_ball(i);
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
