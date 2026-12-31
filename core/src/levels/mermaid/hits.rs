//! Balas del jugador contra la jefa y sus invocaciones, y peligros contra la caja del avion.
use super::critters::{ACT, COAST, OFF, PINK, PUFF_R};
use super::merdusa::EEL_BOX;
use super::shots::{Kind, POPPED, fish_hits_box, shape};
use super::*;
use crate::levels::hitbox::{BoxList, HitRole, PlacedBox, Shape};
use crate::plane::PARRY_RADIUS;

/// Ids de blanco: 0 la jefa, 1 caballito, 2 tortuga, luego peces globo y anguilas.
pub const ID_SEA: u8 = 1;
pub const ID_TURTLE: u8 = 2;
pub const ID_PUFF: u8 = 3;
pub const ID_EEL: u8 = ID_PUFF + N_PUFFS as u8;
pub const ID_END: u8 = ID_EEL + 8;
/// Cuerpo, 4 colliders de bloqueo, caballito, 2 de la tortuga, 8 anguilas y el cuerpo que cae.
const N_CONTACT: usize = 17;

/// Circulo del cuerpo (collider con `DamageReceiver`): sirena, Medusacabeza y cabeza.
const BODY_Y: f32 = 60.0;
const BODY_R: f32 = 120.85;
const HEAD_BODY: (f32, f32, f32) = (0.0, -70.0, 130.0);
/// `BlockingColliders` (solo lastiman).
const QUEEN_BLOCK: [(f32, f32, f32); 3] = [(100.0, -350.0, 136.68), (-65.0, 170.0, 50.0), (100.0, 200.0, 60.0)];
const QUEEN_BLOCK_BOX: (f32, f32, f32, f32) = (47.06, -184.46, 72.06, 123.0);
const MERDUSA_BLOCK: [(f32, f32, f32); 3] = [(80.0, -350.0, 136.68), (-60.0, 200.0, 80.0), (110.0, 210.0, 80.0)];
const MERDUSA_BLOCK_BOX: (f32, f32, f32, f32) = (55.0, -184.46, 72.06, 123.0);
/// Caballito: desplazamiento y semiejes de la caja (la traza da 30.86 x 97.29).
pub const SEA_BOX: (f32, f32, f32, f32) = (9.96, -19.93, 30.86, 97.29);
/// Tortuga: dos circulos.
pub const TURTLE_BALLS: [(f32, f32, f32); 2] = [(35.0, -30.0, 65.0), (-60.0, 30.0, 50.21)];

impl MermaidState {
    /// Circulo del cuerpo que recibe balas, si hay alguno.
    pub(super) fn boss_ball(&self) -> Option<(f32, f32, f32)> {
        let at = |x: f32, y: f32, (ox, oy, r): (f32, f32, f32)| Some((x + ox, y + oy, r));
        if self.life.dead {
            None
        } else if self.head.act != head::OFF {
            at(self.head.x, self.head.y, HEAD_BODY)
        } else if self.med.act != merdusa::OFF {
            at(self.med.x, self.med.y, (self.merdusa_offset(), BODY_Y, BODY_R))
        } else if self.queen_solid() {
            at(self.queen.x, self.queen.y, (self.queen_offset(), BODY_Y, BODY_R))
        } else {
            None
        }
    }

    #[cfg(test)]
    pub(super) fn seahorse_ready(&self) -> bool {
        self.sea_box().is_some()
    }

    fn sea_box(&self) -> Option<(f32, f32, f32, f32)> {
        let s = &self.sea;
        matches!(s.st, ACT | COAST).then_some((s.x + SEA_BOX.0, s.y + SEA_BOX.1, SEA_BOX.2, SEA_BOX.3))
    }

    fn turtle_balls(&self) -> Option<[(f32, f32, f32); 2]> {
        let t = &self.turtle;
        (t.st == ACT).then(|| TURTLE_BALLS.map(|(ox, oy, r)| (t.x + ox, t.y + oy, r)))
    }

    fn eel_box(&self, i: usize) -> Option<(f32, f32, f32, f32)> {
        if !self.eels[i].up() || self.med.act == merdusa::OFF {
            return None;
        }
        let (x, y) = self.eel_at(i);
        Some((x + EEL_BOX.0, y + EEL_BOX.1, EEL_BOX.2, EEL_BOX.3))
    }

    pub(super) fn target_touches(&self, id: u8, p: Probe) -> bool {
        match id {
            0 => self.boss_ball().is_some_and(|(x, y, r)| p.hits_circle(x, y, r)),
            ID_SEA => self.sea_box().is_some_and(|(x, y, w, h)| p.hits_box(x, y, w, h)),
            ID_TURTLE => self.turtle_balls().is_some_and(|b| b.iter().any(|&(x, y, r)| p.hits_circle(x, y, r))),
            ID_PUFF..ID_EEL => {
                let m = &self.puffs.all()[(id - ID_PUFF) as usize];
                m.alive && m.t > 0.0 && m.hp >= 0.0 && p.hits_circle(m.x + 2.0, m.y - 5.0, PUFF_R)
            }
            _ => self.eel_box((id - ID_EEL) as usize).is_some_and(|(x, y, w, h)| p.hits_box(x, y, w, h)),
        }
    }

    pub(super) fn target_center(&self, id: u8) -> Option<(f32, f32)> {
        match id {
            0 => self.boss_ball().map(|(x, y, _)| (x, y)),
            ID_SEA => self.sea_box().map(|b| (b.0, b.1)),
            ID_TURTLE => self.turtle_balls().map(|b| (b[0].0, b[0].1)),
            ID_PUFF..ID_EEL => {
                let m = &self.puffs.all()[(id - ID_PUFF) as usize];
                (m.alive && m.t > 0.0 && m.hp >= 0.0).then_some((m.x + 2.0, m.y - 5.0))
            }
            _ => self.eel_box((id - ID_EEL) as usize).map(|b| (b.0, b.1)),
        }
    }

    pub(super) fn first_hit(&self, p: Probe) -> Option<u8> {
        // las invocaciones van por delante del cuerpo
        (1..ID_END).chain(core::iter::once(0)).find(|&id| self.target_touches(id, p))
    }

    pub(super) fn damage_target(&mut self, state: &mut GameState, id: u8, dmg: f32) {
        match id {
            0 => {
                if self.boss_ball().is_some() {
                    let flash = flash_again(state.enemy.hit_flash);
                    self.life.hit(state, dmg);
                    state.enemy.hit_flash = flash;
                }
            }
            ID_SEA => self.hurt_seahorse(dmg),
            ID_TURTLE => self.hurt_turtle(dmg),
            ID_PUFF..ID_EEL => {
                let m = &mut self.puffs[(id - ID_PUFF) as usize];
                if m.alive && m.hp >= 0.0 {
                    m.hp -= dmg;
                    m.flash = flash_again(m.flash);
                    if m.hp < 0.0 {
                        (m.x0, m.y0) = (0.0, 0.0);
                    }
                }
            }
            _ => self.hurt_eel(state, (id - ID_EEL) as usize, dmg),
        }
    }

    /// Algo lastima al avion. Los rayos (piedra) no hacen daño: se atienden aqui mismo.
    pub(super) fn touch_player(&mut self) -> bool {
        if self.life.dead {
            return false; // lo que sigue volando tras el K.O. ya no lastima
        }
        let (x, y, hw, hh) = self.rig.plane.hurtbox();
        self.stone.was_vuln = !self.rig.plane.invulnerable() && !self.rig.plane.weapons.in_super;
        let avion = Probe::Box(x, y, hw, hh);
        let box_shape = |p: Probe| match p {
            Probe::Circle(a, b, r) => avion.hits_circle(a, b, r),
            Probe::Box(a, b, w, h) => avion.hits_box(a, b, w, h),
            Probe::Obb(a, b, w, h, ang) => crate::levels::common::obb_box(a, b, w, h, ang, x, y, hw, hh),
        };
        let mut hit = false;
        let mut stoned = false;
        for s in self.shots.active_mut().iter_mut().filter(|s| s.kind != 0) {
            let kind = Kind::from_tag(s.tag);
            let touches = if kind == Kind::Fish { fish_hits_box(s.x, s.y, x, y, hw, hh) } else { box_shape(shape(s)) };
            if !touches {
                continue;
            }
            match kind {
                Kind::Blast => stoned = true,
                // revienta aunque el avion este invulnerable, y ya no lastima
                Kind::Skull if s.bounces == POPPED => {}
                Kind::Skull => (hit, s.bounces, s.ttl) = (true, POPPED, 0.0),
                // ninguna muere al tocar: `CollisionDeath.Player` es 0 en todos los prefabs, y en `223940` la bala del
                // pez (f1599), la de la tortuga (f2842) y el grito (f4320) siguen su vuelo
                _ => hit = true,
            }
        }
        self.shots.trim();
        if stoned || self.beam_hits(x, y, hw, hh) {
            let time = self.stone_time();
            self.stone.petrify(time);
        }
        let puffs = self.puffs.active();
        hit |= puffs
            .iter()
            .any(|m| m.alive && m.t > 0.0 && m.hp >= 0.0 && avion.hits_circle(m.x + 2.0, m.y - 5.0, PUFF_R));
        hit |= self.coral_touches(x, y, hw, hh);
        hit | self.contact_boxes().as_slice().iter().any(|c| c.touches_box(x, y, hw, hh))
    }

    /// Colliders de la jefa y sus criaturas que lastiman al tocarlos.
    fn contact_boxes(&self) -> BoxList<N_CONTACT> {
        let mut list = BoxList::new();
        let mut boxed = |(x, y, hw, hh): (f32, f32, f32, f32)| {
            list.push(PlacedBox { x, y, shape: Shape::Box { hw, hh }, role: HitRole::Hazard });
        };
        let blocking = if self.head.act != head::OFF {
            None
        } else if self.med.act != merdusa::OFF {
            Some((self.med.x, self.med.y, &MERDUSA_BLOCK, MERDUSA_BLOCK_BOX))
        } else if self.queen_solid() {
            Some((self.queen.x, self.queen.y, &QUEEN_BLOCK, QUEEN_BLOCK_BOX))
        } else {
            None
        };
        if let Some((x, y, _, b)) = blocking {
            boxed((x + b.0, y + b.1, b.2, b.3));
        }
        self.sea_box().into_iter().chain(self.body_box()).for_each(&mut boxed);
        (0..self.eels.len()).filter_map(|i| self.eel_box(i)).for_each(&mut boxed);
        let balls = blocking.map(|(x, y, balls, _)| balls.map(|(ox, oy, r)| (x + ox, y + oy, r)));
        let round = balls.into_iter().flatten().chain(self.turtle_balls().into_iter().flatten());
        for (x, y, r) in round.chain(self.boss_ball()) {
            list.push(PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Hazard });
        }
        list
    }

    pub(super) fn take_parry(&mut self) -> Option<(f32, f32)> {
        let (x, y, ..) = self.rig.plane.hurtbox();
        let near = |cx: f32, cy: f32, r: f32| {
            (cx - x) * (cx - x) + (cy - y) * (cy - y) <= (r + PARRY_RADIUS) * (r + PARRY_RADIUS)
        };
        for s in self.shots.active_mut().iter_mut().filter(|s| s.kind == 2) {
            if let Probe::Circle(a, b, r) = shape(s)
                && near(a, b, r)
            {
                s.kind = 0;
                return Some((a, b));
            }
        }
        for m in self.puffs.active_mut().iter_mut().filter(|m| m.alive && m.tag == PINK && m.hp >= 0.0 && m.t > 0.0) {
            if near(m.x + 2.0, m.y - 5.0, PUFF_R) {
                m.alive = false;
                return Some((m.x, m.y));
            }
        }
        None
    }

    /// K.O.: todo lo que lastima se apaga.
    /// Un cuadro del K.O.: se van las criaturas, pero lo que ya volaba termina su camino (`223940`: K.O. en f5514 y la
    /// ultima columna de burbujas en f5646).
    pub(super) fn linger(&mut self, player: (f32, f32), dt: f32) {
        self.step_shots(player, dt);
        self.puffs.clear();
        self.school.on = false;
        (self.sea.st, self.turtle.st) = (OFF, OFF);
        for e in &mut self.eels {
            e.st = merdusa::E_WAIT;
        }
        self.stone.left = 0.0;
    }
}
