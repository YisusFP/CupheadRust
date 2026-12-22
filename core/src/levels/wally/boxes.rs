//! Cajas de golpe (`HitTable`) y donde esta el blanco del jefe en cada momento.
use super::*;

/// `Bird`: el circulo de su raiz y la "House Collider".
pub static BIRD: HitTable<2, 0> = HitTable::new()
    .with(Hitbox::fixed(HitRole::Both, -160.0, -100.0, Shape::Circle { r: 75.0 }))
    .with(Hitbox::fixed(HitRole::Both, 60.0, -50.0, Shape::Box { hw: 200.0, hh: 150.0 }));

/// Sprite del hijo, mirando a la izquierda (`flipped` al girar).
pub static SON: HitTable<1, 0> =
    HitTable::new().with(Hitbox::fixed(HitRole::Both, -20.0, -22.0, Shape::Box { hw: 55.0, hh: 75.0 }));

/// Enfermeras de la camilla: solo lastiman.
pub static NURSES: HitTable<2, 0> = HitTable::new()
    .with(Hitbox::fixed(HitRole::Hazard, -409.8, 0.0, Shape::Box { hw: 34.25, hh: 71.6 }))
    .with(Hitbox::fixed(HitRole::Hazard, 357.5, 0.0, Shape::Box { hw: 34.25, hh: 71.6 }));

impl WallyState {
    pub(super) fn bird_pose(&self) -> HitPose<'static> {
        BIRD.at(self.x, self.y, 0, 0.0)
    }

    pub(super) fn son_pose(&self) -> HitPose<'static> {
        SON.at(self.son.x, self.son.y + self.son.bob(), 0, 0.0).flipped(self.son.dir < 0.0)
    }

    /// Centro y radio del corazon.
    pub(super) fn heart_circle(&self) -> (f32, f32, f32) {
        let h = &self.heart;
        (h.x + heart::OFF.0 * h.scale, h.y + heart::OFF.1 * h.scale, heart::R * h.scale)
    }

    /// Las cajas que reciben balas ahora mismo (ninguna mientras cae la casa o cambia el jefe).
    pub(super) fn boss_boxes(&self) -> [Option<PlacedBox>; 2] {
        let mut out = [None; 2];
        if self.life.dead {
            return out;
        }
        if self.heart.on {
            let (x, y, r) = self.heart_circle();
            out[0] = Some(PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Hurt });
            return out;
        }
        let pose = if self.son.fighting() {
            self.son_pose()
        } else if matches!(self.form, HOUSE | STRETCHER) {
            self.bird_pose()
        } else {
            return out;
        };
        for (slot, (_, b)) in out.iter_mut().zip(pose.iter().filter(|(_, b)| b.role.is_hurt())) {
            *slot = Some(b);
        }
        out
    }

    /// Centro y semiejes para `state.enemy` (el cuerpo, o donde quede el jefe si no hay blanco).
    pub(super) fn target_box(&self) -> (f32, f32, f32, f32) {
        // en la casa manda la segunda caja, que es la grande
        match self.boss_boxes().into_iter().flatten().last() {
            Some(PlacedBox { x, y, shape: Shape::Box { hw, hh }, .. }) => (x, y, hw, hh),
            Some(PlacedBox { x, y, shape: Shape::Circle { r }, .. }) => (x, y, r, r),
            None if self.son.st != son::OFF => (self.son.x, self.son.y, 0.0, 0.0),
            None => (self.x, self.y, 0.0, 0.0),
        }
    }
}
