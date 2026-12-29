//! Lo que recibe balas y lo que lastima. Aqui no hay nada que parrear.
use super::*;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub(super) enum Target {
    Boss,
    /// `CollisionChild`: el golpe carga cartas, pero nadie se lo pasa al jefe y no le baja vida.
    Head,
    /// `Cigarette_Ash_Tray`: tiene el tag `Enemy` y ningun `DamageReceiver`, asi que solo frena la bala.
    Tray,
}

type Boxed = (f32, f32, f32, f32);

/// `Cigarette_Ash_Tray`, el cenicero del foso. `FlowerLevelFlowerDamageRegion` lastima al tocarlo, antes de llegar a `PIT_Y`.
pub(super) const TRAY: Boxed = (-12.05, -297.2, 277.545, 60.535);

impl Smoker {
    /// `BoxCollider2D` del jefe, si la animacion lo tiene encendido.
    pub(super) fn body(&self) -> Option<Boxed> {
        const WHOLE: (f32, f32) = (0.0, 248.0);
        // Las claves caen justo en un cuadro: en Steam se apaga en el 90 (6 de 9 veces) y se enciende en el 11 (5 de 9; si no,
        // en el 10).
        let ticks = (self.t * 60.0).max(0.0);
        let (dy, hh) = match self.clip {
            smoker::VANISH => areas::tall(&areas::VANISH, ticks + 0.01)?,
            smoker::APPEAR if ticks < areas::APPEAR_AT + 0.01 => return None,
            smoker::APPEAR => areas::tall(&areas::APPEAR, ticks - areas::APPEAR_AT).unwrap_or(WHOLE),
            smoker::HIDDEN | smoker::DEATH | smoker::DEATH_LOOP => return None,
            _ => WHOLE,
        };
        Some((self.x - self.dir() * 41.5, smoker::Y + dy, 126.215, hh))
    }

    /// `CollisionChild`: la cabeza que se asoma al escupir (cuadros 6 a 28 de `Attack`). Lastima y frena balas, pero en las tres
    /// trazas `boss_hp` no se mueve con ninguno de sus golpes, y la barra si (235837 f200: 24 golpes, 4 suyos, vida 620, barra 6).
    pub(super) fn head(&self) -> Option<Boxed> {
        let frame = self.t * 24.0;
        let on = self.clip == smoker::ATTACK && (6.0..28.0).contains(&frame);
        on.then(|| (self.x + self.dir() * 102.0, smoker::Y - 158.63, 65.155, 70.635))
    }
}

impl Smoker {
    /// Un collider recien encendido no toca nada hasta el paso siguiente: en 001351 f577 y f1155 una bala que ya estaba dentro
    /// sigue de largo.
    fn solid(&self, area: fn(&Smoker) -> Option<Boxed>) -> Option<Boxed> {
        let mut before = *self;
        before.t -= 1.0 / 60.0;
        area(&before).and(area(self))
    }
}

impl CigarState {
    fn aim(&self, x: f32, y: f32, r: f32) -> Option<Target> {
        let hit = |(bx, by, hw, hh): Boxed| circle_box(x, y, r, bx, by, hw, hh);
        if self.smoker.solid(Smoker::body).is_some_and(hit) {
            Some(Target::Boss)
        } else if self.smoker.solid(Smoker::head).is_some_and(hit) {
            Some(Target::Head)
        } else {
            hit(TRAY).then_some(Target::Tray)
        }
    }

    fn touches_player(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        let hit = |(x, y, w, h): Boxed| box_box(x, y, w, h, px, py, hw, hh);
        self.smoker.solid(Smoker::body).is_some_and(hit)
            || self.smoker.solid(Smoker::head).is_some_and(hit)
            || hit(TRAY)
            || self.ghosts.active().iter().any(|g| g.on && hit(g.area()))
            || self.spits.active().iter().filter(|s| s.on).any(|s| {
                let (x, y) = s.center();
                circle_box(x, y, smoke::SPIT_R, px, py, hw, hh)
            })
    }
}

pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let g = game_ref(state);
    let hit = if g.life.dead { None } else { g.aim(x, y, r) };
    game(state).target = hit.unwrap_or(Target::Boss);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && !game_ref(state).life.dead
}

pub fn target_damageable(state: &GameState) -> bool {
    game_ref(state).target != Target::Tray
}

/// `OnDamageTaken`: el jefe cae al llegar a cero (`<= 0`).
pub fn apply_damage(state: &mut GameState, dmg: f32) {
    let mut g = *game(state);
    if core::mem::replace(&mut g.target, Target::Boss) == Target::Boss
        && g.life.hit(state, dmg) == DamageOutcome::Knockout
    {
        g.smoker.die();
        g.cue(Cue::Death);
    }
    *game(state) = g;
}

pub fn try_parry(_: &mut GameState, _: f32) -> bool {
    false
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let g = game_ref(state);
    !g.life.dead && g.touches_player(px, py, hw, hh)
}

/// Colliders de este cuadro (`dice_debug_shapes`): lo mismo que miran `aim` y `touches_player`.
pub(in super::super) fn shapes(state: &GameState, out: &mut Shapes) {
    let g = game_ref(state);
    for (x, top, half) in TRAYS {
        out.platform(x, top, half, 0.0);
    }
    if g.life.dead {
        return;
    }
    if let Some(area) = g.smoker.solid(Smoker::body) {
        out.target(area);
        out.hurt(area);
    }
    for area in g.smoker.solid(Smoker::head).into_iter().chain([TRAY]) {
        out.wall(area);
        out.hurt(area);
    }
    g.ghosts.active().iter().filter(|o| o.on).for_each(|o| out.hurt(o.area()));
    for s in g.spits.active().iter().filter(|s| s.on) {
        let (x, y) = s.center();
        out.hurt_circle(x, y, smoke::SPIT_R);
    }
}
