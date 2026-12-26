//! Quien recibe las balas, que se parrea y que lastima.
use super::house::window_part;
use super::shots;
use super::*;

impl SallyState {
    /// Colliders del jefe en este cuadro: Sally en los actos 1 y 2; el angel y el novio titere despues.
    pub(super) fn boss_boxes(&self) -> [Option<Part>; 4] {
        if self.life.dead {
            return [None; 4];
        }
        let [a, b] = self.sally.boxes();
        let [c, d, e] = self.angel.husband_boxes();
        match self.angel.body() {
            Some(body) => [Some(body), c, d, e],
            None => [a, b, None, None],
        }
    }

    fn aim_at(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let window = (0..9).find(|&i| self.house.windows[i].open() && window_part(i).touches_circle(x, y, r));
        if let Some(i) = window {
            return Some(Target::Window(i as u8));
        }
        let meteor = |o: &Proj| {
            o.kind != 0 && o.tag == shots::METEOR && shots::part(o).is_some_and(|b| b.touches_circle(x, y, r))
        };
        if let Some(i) = self.shots.active().iter().position(meteor) {
            return Some(Target::Meteor(i as u8));
        }
        let boxes = self.boss_boxes();
        let at = boxes.iter().position(|b| b.is_some_and(|b| b.touches_circle(x, y, r)))?;
        Some(match (self.angel.present(), at) {
            (false, _) => Target::Sally,
            (true, 0) => Target::Angel,
            (true, _) => Target::Husband,
        })
    }

    fn hurt_boss(&mut self, state: &mut GameState, dmg: f32, target: Target) {
        if target == Target::Sally {
            if self.sally.invincible || self.angel.present() {
                return;
            }
            if self.stage == MAIN && !self.secret {
                self.church.react(super::stage::Act::OhNo);
            }
        } else if !self.angel.present() {
            return;
        } else if self.angel.husband && self.angel.deity_hp > 0.0 {
            // la vida extra se gasta antes que la del jefe; el novio sigue en escena hasta `OnPhase4`
            self.angel.deity_hp -= dmg;
            state.enemy.hit_flash = super::super::boss::HIT_FLASH_TIME;
            return;
        }
        if self.life.hit(state, dmg) == DamageOutcome::Knockout {
            state.sfx_flags |= SFX_BOSS_EXPLO;
            self.house.close();
            self.shots.clear();
        }
    }

    fn hurt_meteor(&mut self, i: usize, dmg: f32) {
        let speed = self.props().meteor_speed;
        let Some(o) = self.shots.active_mut().get_mut(i).filter(|o| o.kind != 0 && o.tag == shots::METEOR) else {
            return;
        };
        o.ttl -= dmg;
        if o.ttl <= 0.0 {
            // queda la estrella rosa colgada del gancho; `vx` guarda de donde sale el meteoro abierto
            (o.tag, o.kind, o.bounces) = (shots::STAR, 2, 0);
            (o.vx, o.y, o.vy) = (o.y, o.y + 60.7, speed);
            (o.t, o.ttl) = (0.0, 30.0);
        }
    }
}

/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    let hit = g.aim_at(x, y, r);
    g.target = hit.unwrap_or(Target::Sally);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe en escena.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    let main = if g.angel.present() { Target::Angel } else { Target::Sally };
    match core::mem::replace(&mut g.target, Target::Sally) {
        Target::Window(i) => g.house.windows[i as usize].damage(dmg),
        Target::Meteor(i) => g.hurt_meteor(i as usize, dmg),
        Target::Sally => g.hurt_boss(state, dmg, main),
        t => g.hurt_boss(state, dmg, t),
    }
    g.sync_enemy(state);
    *game(state) = g;
}

/// Corazones, regla y rosa rosas, y la estrella del meteoro.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let g = game(state);
    let near = |o: &Proj| o.kind == 2 && shots::part(o).is_some_and(|b| b.touches_circle(px, py, PARRY_RADIUS));
    let Some(o) = g.shots.active_mut().iter_mut().find(|o| near(o)) else { return false };
    let (x, y) = (o.x, o.y);
    if o.tag == shots::STAR {
        (o.kind, o.bounces) = (1, 2);
        do_quarter_parry(state, x, y);
    } else {
        o.kind = 0;
        do_parry(state, x, y);
    }
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game(state);
    let touches = |b: Part| b.touches_box(px, py, hw, hh);
    // el raton revienta y el corazon desaparece al tocar al jugador (`OnCollisionPlayer`)
    let fragile = |o: &Proj| matches!(o.tag, shots::MOUSE | shots::HEART) && shots::part(o).is_some_and(touches);
    if let Some(o) = g.shots.active_mut().iter_mut().find(|o| fragile(o)) {
        let was = *o;
        o.kind = 0;
        if was.tag == shots::MOUSE {
            shots::mouse_burst(&mut g.shots, &was);
        }
        return true;
    }
    g.boss_boxes().into_iter().flatten().any(touches)
        || g.shots.active().iter().filter(|o| o.tag != shots::STAR).filter_map(shots::part).any(touches)
}
