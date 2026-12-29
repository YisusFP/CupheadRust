//! Lo que recibe balas, lo que se parrea y lo que lastima.
use super::*;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub(super) enum Target {
    Drink(u8),
    Olive(u8),
    /// El cuerpo de una bebida que ya cayo: sigue frenando balas y lastimando, sin `DamageReceiver`.
    Husk,
}

type Boxed = (f32, f32, f32, f32);

impl BoozeState {
    /// Collider de una bebida.
    pub(super) fn body(&self, who: usize) -> Boxed {
        let d = &self.drinks[who];
        let tick = (d.t * 60.0 + 0.5) as u32;
        match (who, d.clip) {
            (DECANTER, _) => (532.6, -37.78, 86.59, 161.08),
            (MARTINI, _) => (248.0, -19.58, 63.9, 85.95),
            (_, drinks::START) if d.t * 24.0 >= 13.0 => (346.4, -197.4, 94.395, 76.23),
            (_, drinks::HOLD) => (376.86, -142.2, 94.395, 76.23),
            (_, drinks::ATTACK) => areas::area(&areas::TUMBLER_ATTACK, tick.min(47), TUMBLER_AT).unwrap(),
            _ => (338.75, -197.4, 94.395, 76.23),
        }
    }

    /// `Spray_Out`: el liquido que barre la mesa hacia la izquierda.
    pub(super) fn wave(&self) -> Option<Boxed> {
        let d = &self.drinks[TUMBLER];
        let tick = (d.t * 60.0 + 0.5) as u32;
        (d.clip == drinks::ATTACK && tick >= areas::SPRAY_OUT_AT && !self.life.dead)
            .then(|| areas::area(&areas::SPRAY_OUT, tick - areas::SPRAY_OUT_AT, TUMBLER_AT))?
    }

    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let olive = self.olives.iter().position(|o| {
            let (ox, oy) = o.center();
            o.alive() && circle_box(x, y, r + olives::RADIUS, ox, oy, 0.0, 0.0)
        });
        if let Some(i) = olive {
            return Some(Target::Olive(i as u8));
        }
        let who = (0..3).find(|&who| {
            let (bx, by, hw, hh) = self.body(who);
            circle_box(x, y, r, bx, by, hw, hh)
        })?;
        Some(if self.drinks[who].dead { Target::Husk } else { Target::Drink(who as u8) })
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |(x, y, w, h): Boxed| box_box(x, y, w, h, px, py, hw, hh);
        (0..3).any(|who| hit(self.body(who)))
            || self.wave().is_some_and(hit)
            || self.sprays.active().iter().filter_map(Spray::area).any(hit)
            || self.olives.iter().filter(|o| o.alive()).any(|o| {
                let (x, y) = o.center();
                circle_box(x, y, olives::RADIUS, px, py, hw, hh)
            })
            || self.shots.active().iter().any(|p| p.kind != 0 && circle_box(p.x, p.y, p.r, px, py, hw, hh))
    }

    /// Bebida a la que apuntan las armas que persiguen: la primera viva.
    pub(super) fn main_target(&self) -> usize {
        (0..3).find(|&who| !self.drinks[who].dead).unwrap_or(DECANTER)
    }

    fn hurt_drink(&mut self, state: &mut GameState, who: usize, dmg: f32) {
        let d = &mut self.drinks[who];
        if d.dead {
            return;
        }
        // la barra solo cuenta lo que quedaba; la bebida cae con menos de cero, no en cero
        let bar = dmg.min(d.hp.max(0.0));
        d.hp -= dmg;
        let fell = d.hp < 0.0;
        if fell {
            d.die();
            self.cue([Cue::DecanterDeath, Cue::MartiniDeath, Cue::TumblerDeath][who]);
        }
        let last = self.drinks.iter().all(|d| d.dead);
        let total = if last { self.life.hp } else { bar.min(self.life.hp - 0.5).max(0.0) };
        self.life.hit(state, total);
        state.enemy.hit_flash = super::super::super::boss::HIT_FLASH_TIME;
        self.struck = who as u8;
        if fell {
            state.sfx_flags |= SFX_BOSS_EXPLO;
        }
        if last {
            // `OnWinEvent`: caen las aceitunas y se apagan los colliders
            self.olives.iter_mut().filter(|o| o.alive()).for_each(olives::Olive::die);
        }
    }
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    let hit = if g.life.dead { None } else { g.aim(x, y, r) };
    let main = g.main_target() as u8;
    game(state).target = hit.unwrap_or(Target::Drink(main));
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    game_ref(state).target != Target::Husk
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    match g.target {
        Target::Drink(who) => g.hurt_drink(state, who as usize, dmg),
        Target::Olive(i) => {
            let o = &mut g.olives[i as usize];
            o.hp -= dmg;
            if o.hp < 0.0 && o.alive() {
                o.die();
                g.cue(Cue::OliveDeath);
            }
        }
        Target::Husk => {}
    }
    g.target = Target::Drink(g.main_target() as u8);
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let px = state.x;
    let near =
        |p: &&mut Proj| p.kind == PIMENTO_PINK && circle_box(px, player_cy, PARRY_RADIUS + p.r, p.x, p.y, 0.0, 0.0);
    let Some(p) = game(state).shots.active_mut().iter_mut().find(near) else { return false };
    p.kind = 0;
    let (x, y) = (p.x, p.y);
    do_parry(state, x, y);
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    !g.life.dead && g.touches_player(px, py, hw, hh)
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    out.ground(FLOOR);
    if g.life.dead {
        return;
    }
    for (who, d) in g.drinks.iter().enumerate() {
        let area = g.body(who);
        if d.dead { out.wall(area) } else { out.target(area) }
        out.hurt(area);
    }
    g.wave().into_iter().chain(g.sprays.active().iter().filter_map(Spray::area)).for_each(|area| out.hurt(area));
    for o in g.olives.iter().filter(|o| o.alive()) {
        let (x, y) = o.center();
        out.target_circle(x, y, olives::RADIUS);
        out.hurt_circle(x, y, olives::RADIUS);
    }
    for p in g.shots.active().iter().filter(|p| p.kind != 0) {
        out.hurt_circle(p.x, p.y, p.r);
        if p.kind == PIMENTO_PINK {
            out.parry_circle(p.x, p.y, p.r);
        }
    }
}
