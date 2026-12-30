//! Quien recibe las balas, que se puede parrear y que lastima al jugador.
use super::*;

/// Donde esta y que tan grande es algo redondo.
fn ball(x: f32, y: f32, r: f32) -> PlacedBox {
    PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Both }
}

impl ClownState {
    /// Cajas del jefe en el mundo. Las tablas son para `scale` = 1, y con -1 se reflejan.
    pub(super) fn boss_boxes(&self) -> impl Iterator<Item = PlacedBox> + use<> {
        let pose = match self.stage {
            CAR => boxes::CAR.at(self.x, self.y, self.car.clip, self.car.anim.t),
            stage => boxes::BOSS.at(self.x, self.y, stage, self.t),
        };
        let on = self.fighting();
        pose.flipped(self.scale < 0.0).iter().filter(move |_| on).map(|(_, b)| b)
    }

    /// Lo que toca la bala, de adelante hacia atras. Un objeto cubre al jefe.
    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let ducks = self.ducks.active().iter().position(|d| d.pose().is_some_and(|p| p.circle_hits_hurtbox(x, y, r)));
        let mobs = || self.live_mobs().find(|(_, m)| m.touches(|b| b.touches_circle(x, y, r))).map(|(i, _)| i);
        let bulb = |p: &&Proj| p.kind != 0 && p.tag == BULB && ball(p.x, p.y, p.r).touches_circle(x, y, r);
        let boss = || self.boss_boxes().any(|b| b.role.is_hurt() && b.touches_circle(x, y, r));
        ducks
            .map(|i| Target::Duck(i as u8))
            .or_else(|| mobs().map(|i| Target::Mob(i as u8)))
            .or_else(|| self.shots.active().iter().position(|p| bulb(&p)).map(|i| Target::Bulb(i as u8)))
            .or_else(|| boss().then_some(Target::Boss))
    }

    pub(super) fn live_mobs(&self) -> impl Iterator<Item = (usize, &Mob)> {
        self.mobs.active().iter().enumerate().filter(|(_, m)| !m.is_free())
    }

    pub(super) fn live_shots(&self) -> impl Iterator<Item = &Proj> {
        self.shots.active().iter().filter(|p| p.kind != 0)
    }

    /// El dano no puede saltarse una fase: se detiene justo antes del umbral que sigue.
    fn capped(&self, dmg: f32) -> f32 {
        let next = self.stage as usize + 1;
        let floor = match self.life.thresholds[..self.last_stage() as usize].get(next) {
            Some(t) => self.life.max_hp * t + 0.5,
            None if self.stage < self.last_stage() => 0.5,
            None => 0.0,
        };
        dmg.min((self.life.hp - floor).max(0.0))
    }

    fn hurt_boss(&mut self, state: &mut GameState, dmg: f32) {
        if !self.fighting() {
            return;
        }
        let flash = flash_again(state.enemy.hit_flash);
        let outcome = self.life.hit(state, self.capped(dmg));
        state.enemy.hit_flash = flash;
        super::super::hit_pause::hit(state, &mut self.car.held, dmg); // sacude la camara en todas las fases
        match outcome {
            DamageOutcome::PhaseChanged(next) => {
                self.train.call(next);
                if self.stage == CAR {
                    self.leaving = true; // termina su embestida antes de irse
                } else {
                    state.sfx_flags |= SFX_BOSS_EXPLO;
                    self.start_exit();
                }
            }
            DamageOutcome::Knockout => {
                let (x, y, ..) = self.target_box();
                state.sfx_flags |= SFX_BOSS_EXPLO;
                boom(state, x, y);
                // los pinguinos caen con el (`OnDeath`); pelotas, herraduras y perros siguen su vuelo
                self.mobs.active_mut().iter_mut().filter(|m| m.foe.tag == PENGUIN).for_each(|m| m.foe.alive = false);
                self.mobs.trim();
                self.script.clear();
                self.attack.stop();
            }
            _ => {}
        }
    }

    /// `spin_cr`: un pato tocado gira y suelta su foco, pero no se muere.
    fn spin_duck(&mut self, i: usize, secs: f32) {
        self.ducks[i].spin = secs;
        if let Some(bulb) = self.ducks[i].drop_bulb() {
            self.shots.add(bulb);
        }
    }

    /// El pato que solto el foco `i` y aun no gira: tambien oye los golpes que recibe su foco (`OnDamageTaken`).
    fn owner_of(&self, i: usize) -> Option<usize> {
        let x = self.shots[i].x - boxes::BULB.0;
        let ducks = self.ducks.active().iter().enumerate();
        let mine = ducks.filter(|(_, d)| d.kind != 0 && d.dropped && d.spin <= 0.0 && d.x <= x + 1.0);
        mine.min_by(|a, b| (x - a.1.x).total_cmp(&(x - b.1.x))).map(|(i, _)| i)
    }

    /// Lo rosa mas cercano al alcance del parry: (que es, casilla, x, y).
    fn nearest_pink(&self, x: f32, y: f32) -> Option<(Pink, usize, f32, f32)> {
        let near = |b: &PlacedBox| b.touches_circle(x, y, PARRY_RADIUS);
        let ducks = self.ducks.active().iter().enumerate().filter(|(_, d)| d.kind == 2).filter_map(|(i, d)| {
            let (_, b) = d.pose()?.iter().find(|(_, b)| near(b))?;
            Some((Pink::Duck, i, b.x, b.y))
        });
        let mobs = self.live_mobs().filter(|(_, m)| m.body.kind == 2 && m.touches(|b| near(&b)));
        let shots = self.shots.active().iter().enumerate();
        let shots = shots.filter(|(_, p)| p.kind == 2 && near(&ball(p.x, p.y, p.r)));
        let nose = self.train.nose().filter(near);
        ducks
            .chain(mobs.map(|(i, m)| (Pink::Mob, i, m.foe.x, m.foe.y)))
            .chain(shots.map(|(i, p)| (Pink::Shot, i, p.x, p.y)))
            .chain(nose.map(|b| (Pink::Nose, 0, b.x, b.y)))
            .min_by(|a, b| {
                let d = |p: &(Pink, usize, f32, f32)| (p.2 - x) * (p.2 - x) + (p.3 - y) * (p.3 - y);
                d(a).total_cmp(&d(b))
            })
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |b: PlacedBox| b.touches_box(px, py, hw, hh);
        let riders = self.train_props().map(|p| self.train.riders(p.cars));
        self.boss_boxes().any(|b| b.role.is_hazard() && hit(b))
            || self.ducks.active().iter().any(|d| d.pose().is_some_and(|p| p.box_hits_hazard(px, py, hw, hh)))
            || self.live_mobs().any(|(_, m)| m.touches(hit))
            || self.live_shots().any(|p| hit(ball(p.x, p.y, p.r)))
            || self.gold.active().iter().any(|s| !s.is_free() && hit(ball(s.x, s.y, horse::SHOE_R)))
            || self.train.engine_touches(px, py, hw, hh)
            || riders.into_iter().flatten().any(hit)
    }
}

#[derive(Clone, Copy, PartialEq)]
enum Pink {
    Duck,
    Mob,
    Shot,
    Nose,
}

impl Mob {
    /// Su caja; `None` si no se le puede tocar.
    pub(super) fn box_now(&self) -> Option<PlacedBox> {
        if self.foe.tag == PENGUIN { self.penguin.body() } else { Some(self.foe.body(&balloon::DOG_SPEC)) }
    }

    fn touches(&self, hit: impl Fn(PlacedBox) -> bool) -> bool {
        self.box_now().is_some_and(hit)
    }
}

/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game(state);
    let hit = g.aim(x, y, r);
    g.target = hit.unwrap_or(Target::Boss);
    hit.is_some()
}

/// Al jefe no se le puede danar mientras cambia de fase.
pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    !state.level_won && (g.target != Target::Boss || g.fighting())
}

/// `DamageReceiver.enabled`: un pinguino que rueda detiene la bala, pero no cuenta como golpe.
pub fn target_damageable(state: &GameState) -> bool {
    let g = game_ref(state);
    match g.target {
        Target::Mob(i) => {
            let m = &g.mobs[i as usize];
            m.foe.tag != PENGUIN || m.penguin.there
        }
        _ => true,
    }
}

/// Resta vida a quien toco la ultima bala; sin bala (un super), al jefe.
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let damageable = target_damageable(state);
    let mut g = *game(state);
    match core::mem::replace(&mut g.target, Target::Boss) {
        Target::Boss => g.hurt_boss(state, dmg),
        Target::Duck(i) => g.spin_duck(i as usize, g.props().duck.spin_secs),
        Target::Bulb(i) => {
            if let Some(duck) = g.owner_of(i as usize) {
                g.spin_duck(duck, g.props().duck.spin_secs);
            }
        }
        Target::Mob(i) if damageable => {
            let mut m = g.mobs[i as usize];
            m.foe.hp -= dmg;
            m.foe.flash = flash_again(m.foe.flash);
            // un perro muere con `health < 0`; un pinguino, con `HP <= 0`
            if m.foe.hp < 0.0 || (m.foe.hp == 0.0 && m.foe.tag == PENGUIN) {
                g.kill_mob(&mut m, state);
            }
            g.mobs[i as usize] = m;
        }
        _ => {}
    }
    sync_enemy(state, &g);
    *game(state) = g;
}

pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let mut g = *game(state);
    let Some((what, i, x, y)) = g.nearest_pink(state.x, player_cy) else { return false };
    match what {
        Pink::Duck => g.spin_duck(i, f32::INFINITY), // `OnParry` no le devuelve sus colliders
        Pink::Mob => g.mobs[i].foe.alive = false,
        Pink::Shot => g.shots[i].kind = 0,
        Pink::Nose => g.train.nose = false,
    }
    *game(state) = g;
    if what == Pink::Nose {
        do_quarter_parry(state, x, y);
    } else {
        do_parry(state, x, y);
    }
    true
}

/// El jugador (centro `px`, `py`, semiejes `hw`, `hh`) toca algo que lastima. Nada se gasta al golpearlo.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    game_ref(state).touches_player(px, py, hw, hh)
}
