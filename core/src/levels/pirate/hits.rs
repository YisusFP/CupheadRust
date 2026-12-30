//! Quien recibe las balas, el cambio de estado de vida, el parry y el contacto.
use super::*;
use crate::levels::boss::flash_again;

#[cfg(test)]
std::thread_local! {
    /// Golden Master: los parrys los pone la traza, no las balas de esta pelea.
    pub static PARRY_FROM_TRACE: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

fn beam_box(half: f32) -> (f32, f32, f32, f32) {
    (boat::BEAM_X, boat::BEAM_Y, boat::BEAM_HW, half)
}

impl PirateState {
    fn aim_at(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let hit = |(bx, by, hw, hh): (f32, f32, f32, f32)| circle_box(x, y, r, bx, by, hw, hh);
        if self.squid.stage == squid::SQUID_ATTACK {
            let (hw, hh) = squid::HALF;
            if hit((self.squid.x, self.squid.y() + 200.0, hw, hh)) {
                return Some(Target::Squid);
            }
        }
        let dog = |d: &DogFish| d.hurtable() && d.body().is_some_and(hit);
        if let Some(i) = self.dogs.active().iter().position(dog) {
            return Some(Target::Dog(i as u8));
        }
        if self.shark.body_x().is_some_and(|sx| hit((sx, shark::Y, shark::HALF.0, shark::HALF.1))) {
            return Some(Target::Shark);
        }
        if self.barrel.armed && hit((self.barrel.x, self.barrel.y, barrel::HALF.0, barrel::HALF.1)) {
            return Some(Target::Barrel);
        }
        self.boss_box().is_some_and(hit).then_some(Target::Boss)
    }

    fn hurt_boss(&mut self, state: &mut GameState, dmg: f32) {
        let props = self.props();
        // el pirata ignora el dano en el estado Boat hasta que aparece la campanilla
        let waiting = props.states[self.dir.state as usize].lists.first() == Some(&&b"B"[..]);
        let open = if self.boat.raised() { self.boat.uvula().is_some() } else { !waiting };
        if !open {
            // `HitFlash` escucha al `DamageReceiver`: el capitan destella aunque ya no pierda vida
            if !self.boat.raised() {
                state.enemy.hit_flash = flash_again(state.enemy.hit_flash);
            }
            return;
        }
        let flash = flash_again(state.enemy.hit_flash);
        let outcome = self.life.hit(state, dmg);
        if outcome != DamageOutcome::Ignored {
            state.enemy.hit_flash = flash;
        }
        match outcome {
            DamageOutcome::Knockout => {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                self.die();
            }
            DamageOutcome::Ignored => {}
            _ => self.check_state(&mut state.rng),
        }
    }

    /// `LevelProperties.DealDamage`: el ultimo estado cuyo umbral ya se cruzo.
    fn check_state(&mut self, rng: &mut u32) {
        let props = self.props();
        let frac = self.life.hp / self.life.max_hp;
        let now = props.states.iter().rposition(|s| frac < s.trigger).unwrap_or(0) as u8;
        if now == self.dir.state {
            return;
        }
        self.dir.enter_state(props, now, rng);
        // `OnStateChanged` del barco y del barril
        if !self.boat.started() {
            self.gunner.restart_cannon(props.states[now as usize].cannon.as_ref(), rng);
        }
        self.barrel.restart(props.barrel.move_time);
    }

    fn die(&mut self) {
        self.dir.step = director::STOPPED;
        self.gunner.stop();
        self.boat.end_beam();
        self.squid.die();
    }

    /// `AbstractProjectile.OnLevelEnd`: lo que siga volando revienta donde este (Steam 223119: K.O. en f5242 y f5389).
    pub(super) fn end_shots(&mut self) {
        for i in 0..self.gunner.bullets.used() {
            let b = self.gunner.bullets[i];
            if b.kind != 0 {
                self.burst(&b);
            }
        }
        if let Some(props) = self.props().boat.as_ref() {
            for i in 0..self.boat.shots.used() {
                let s = self.boat.shots[i];
                if s.age != 0 {
                    let (x, y) = s.pos(props.bullet_speed, props.bullet_spin);
                    self.add_fx(FX_BUBBLE_DIE, x, y);
                }
            }
        }
        self.gunner.bullets.clear();
        self.gunner.balls.clear();
        self.boat.shots.clear();
    }

    /// Una bala de la pistola que se deshace.
    pub(super) fn burst(&mut self, b: &Proj) {
        self.add_fx_as(if b.kind == 2 { FX_PINK_DIE } else { FX_BULLET_DIE }, b.x, b.y, b.tag);
    }

    fn touches_player(&mut self, px: f32, py: f32, hw: f32, hh: f32, ducking: bool) -> bool {
        let rect = |(x, y, w, h): (f32, f32, f32, f32)| box_box(x, y, w, h, px, py, hw, hh);
        let shot = |p: &Proj| p.kind != 0 && circle_box(p.x, p.y, p.r, px, py, hw, hh);
        // el proyectil del barco y las balas de la pistola mueren al tocar al jugador (`CollisionDeath.Player`);
        // las del canon siguen de largo (`CollisionDeath.None`)
        if let Some(props) = self.props().boat.as_ref() {
            for i in 0..self.boat.shots.used() {
                let s = self.boat.shots[i];
                let (x, y) = s.pos(props.bullet_speed, props.bullet_spin);
                if s.age != 0 && circle_box(x, y, boat::SHOT_R, px, py, hw, hh) {
                    self.boat.shots[i].age = 0;
                    self.add_fx(FX_BUBBLE_DIE, x, y);
                    return true;
                }
            }
        }
        for i in 0..self.gunner.bullets.used() {
            let b = self.gunner.bullets[i];
            if shot(&b) {
                self.gunner.bullets[i].kind = 0;
                self.burst(&b);
                return true;
            }
        }
        self.gunner.balls.active().iter().any(shot)
            || (self.barrel.armed && rect((self.barrel.x, self.barrel.y, barrel::HALF.0, barrel::HALF.1)))
            || self.shark.body_x().is_some_and(|x| rect((x, shark::Y, shark::HALF.0, shark::HALF.1)))
            || self.dogs.active().iter().any(|d| d.body().is_some_and(rect))
            // `PirateLevelBoatBeam`: agachado no dana
            || (!ducking && self.boat.beam_half().is_some_and(|h| rect(beam_box(h))))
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
    !state.level_won
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    match core::mem::replace(&mut g.target, Target::Boss) {
        Target::Boss => g.hurt_boss(state, dmg),
        Target::Squid => g.squid.damage(dmg),
        Target::Dog(i) => g.dogs[i as usize].damage(dmg),
        Target::Shark => g.shark.shot(),
        Target::Barrel => {}
    }
    g.sync_enemy(state);
    *game(state) = g;
}

/// Las balas rosas del pirata y el laser (`ParrySwitch` que da un cuarto de carta, con 0.4 s de enfriamiento).
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    #[cfg(test)]
    if PARRY_FROM_TRACE.with(|c| c.get()) {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let g = game(state);
    let near = |p: &Proj| p.kind == 2 && circle_box(px, py, PARRY_RADIUS + p.r, p.x, p.y, 0.0, 0.0);
    if let Some(b) = g.gunner.bullets.active_mut().iter_mut().find(|b| near(b)) {
        b.kind = 0;
        let (x, y) = (b.x, b.y);
        do_parry(state, x, y);
        return true;
    }
    let beam = g.boat.beam_half().map(beam_box);
    if g.boat.beam_cooldown == 0 && beam.is_some_and(|(x, y, hw, hh)| circle_box(px, py, PARRY_RADIUS, x, y, hw, hh)) {
        g.boat.beam_cooldown = frames(0.4);
        do_quarter_parry(state, px, boat::BEAM_Y);
        return true;
    }
    false
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let ducking = state.ducking;
    game(state).touches_player(px, py, hw, hh, ducking)
}
