//! Cajas de golpe y donde esta el blanco del jefe en cada momento.
use super::house::*;
use super::poses::{self, Key, sample};
use super::stretcher::{DUMPING, SPITTING_HEART};
use super::*;

/// El circulo de `Bird` en la casa cuando su clip no lo mueve.
const BIRD_CIRCLE: [f32; 3] = [-160.0, -100.0, 75.0];
/// "House Collider": lastima pero deja pasar las balas.
pub static HOUSE_WALL: HitTable<1, 0> =
    HitTable::new().with(Hitbox::fixed(HitRole::Hazard, 60.0, -50.0, Shape::Box { hw: 200.0, hh: 150.0 }));

/// Camilla: x y tamano de `Bird`, `Head`, `Top` y `Feet`.
const BED_BIRD: (f32, f32) = (-117.0, 147.0);
const HEAD_R: f32 = 83.1;
const TOP: (f32, f32, f32) = (83.4, 75.0, 37.5);
const FEET: (f32, f32, f32) = (-312.3, 44.3, 30.2);

/// Sprite del hijo, mirando a la izquierda (`flipped` al girar).
pub static SON: HitTable<1, 0> =
    HitTable::new().with(Hitbox::fixed(HitRole::Both, -20.0, -22.0, Shape::Box { hw: 55.0, hh: 75.0 }));

/// Enfermeras de la camilla: solo lastiman.
pub static NURSES: HitTable<2, 0> = HitTable::new()
    .with(Hitbox::fixed(HitRole::Hazard, -409.8, 0.0, Shape::Box { hw: 34.25, hh: 71.6 }))
    .with(Hitbox::fixed(HitRole::Hazard, 357.5, 0.0, Shape::Box { hw: 34.25, hh: 71.6 }));

fn touches(b: &PlacedBox, x: f32, y: f32, hw: f32, hh: f32) -> bool {
    match b.shape {
        Shape::Circle { r } => circle_box(b.x, b.y, r, x, y, hw, hh),
        Shape::Box { hw: w, hh: h } => box_box(b.x, b.y, w, h, x, y, hw, hh),
    }
}

impl WallyState {
    /// El circulo de `Bird` en la casa: `[x, y, radio]` respecto al pajaro.
    pub(super) fn house_circle(&self) -> [f32; 3] {
        let h = &self.house;
        let f = h.clip_t * 60.0;
        let (keys, at): (&[Key<4>], f32) = match h.clip {
            C_SPIT if f <= 43.0 => (poses::SPIT, f),
            C_LASERS if f <= 127.0 => (poses::LASERS_IN, f),
            C_WHISTLE => (poses::WHISTLE, f),
            C_F_IN => (poses::FEATHERS_IN, f),
            C_F_LOOP => (poses::FEATHERS_LOOP, f % 45.0),
            C_F_END => (poses::FEATHERS_END, f),
            C_F_WAIT => (poses::FEATHERS_WAIT, f % 85.0),
            _ => return BIRD_CIRCLE,
        };
        let k = sample(keys, at);
        [k[1], k[2], k[3]]
    }

    /// Clip de la camilla en curso: `[_, Head.x, Head.y, Top.y, Bird.y, Feet.y]`.
    pub(super) fn bed_pose(&self) -> [f32; 6] {
        let b = &self.bed;
        let f = b.clip_t * 60.0;
        let (keys, at): (&[Key<6>], f32) = match (self.form, b.act) {
            (STRETCHER, DUMPING) if f < 20.0 => (poses::DUMP_IN, f),
            (STRETCHER, DUMPING) if b.step == 2 => (poses::DUMP_POST, (b.clip_t - b.shot_at) * 60.0),
            (STRETCHER, DUMPING) if (f - 20.0) % 40.0 < 20.0 => (poses::DUMP, (f - 20.0) % 40.0),
            (STRETCHER, DUMPING) => (poses::DUMP_POST, (f - 20.0) % 40.0 - 20.0),
            (STRETCHER, SPITTING_HEART) if b.step == 0 => (poses::SPIT_IN, f),
            (STRETCHER, SPITTING_HEART) if b.step == 1 => (poses::SPIT_LOOP, f % 20.0),
            (STRETCHER, SPITTING_HEART) if b.step == 2 => (poses::SPIT_OUT, f),
            _ if b.after_dump && f < 17.0 => (poses::DUMP_END, f),
            // reposo: cuatro clips en 40 cuadros; tras la basura entra por `idle_nine`
            _ => match (if b.after_dump { f + 3.0 } else { f }) % 40.0 {
                c if c < 20.0 => (poses::IDLE, c),
                c if c < 23.0 => (poses::IDLE_NINE, c - 20.0),
                c if c < 28.0 => (poses::IDLE_MIDDLE, c - 23.0),
                c => (poses::IDLE_END, c - 28.0),
            },
        };
        sample(keys, at)
    }

    pub(super) fn son_pose(&self) -> HitPose<'static> {
        SON.at(self.son.x, self.son.y + self.son.bob(), 0, 0.0).flipped(self.son.dir < 0.0)
    }

    /// Centro y radio del corazon.
    pub(super) fn heart_circle(&self) -> (f32, f32, f32) {
        let h = &self.heart;
        (h.x + heart::OFF.0 * h.scale, h.y + heart::OFF.1 * h.scale, heart::R * h.scale)
    }

    /// Los colliders del cuco segun donde este (`Bird` en la casa; `Bird`, `Head`, `Top`, `Feet` en camilla).
    fn body(&self) -> [Option<PlacedBox>; 4] {
        let mut out = [None; 4];
        let at =
            |dx: f32, dy: f32, shape| Some(PlacedBox { x: self.x + dx, y: self.y + dy, shape, role: HitRole::Both });
        match self.form {
            HOUSE => {
                let [dx, dy, r] = self.house_circle();
                out[0] = at(dx, dy, Shape::Circle { r });
            }
            REVIVING | STRETCHER => {
                let [_, hx, hy, top, bird, feet] = self.bed_pose();
                out = [
                    at(BED_BIRD.0, bird, Shape::Circle { r: BED_BIRD.1 }),
                    at(hx, hy, Shape::Circle { r: HEAD_R }),
                    at(TOP.0, top, Shape::Box { hw: TOP.1, hh: TOP.2 }),
                    at(FEET.0, feet, Shape::Box { hw: FEET.1, hh: FEET.2 }),
                ];
            }
            _ => {}
        }
        out
    }

    /// El cuerpo, la pared de la casa o las enfermeras contra la caja del avion.
    pub(super) fn body_touches(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        let extra = match self.form {
            HOUSE => HOUSE_WALL.at(self.x, self.y, 0, 0.0).box_hits_hazard(x, y, hw, hh),
            STRETCHER => NURSES.at(self.x, self.y, 0, 0.0).box_hits_hazard(x, y, hw, hh),
            _ => false,
        };
        extra || self.body().iter().flatten().any(|b| touches(b, x, y, hw, hh))
    }

    /// Las cajas que reciben balas ahora mismo (ninguna mientras muere la casa o sin cuco).
    pub(super) fn boss_boxes(&self) -> [Option<PlacedBox>; 4] {
        let mut out = [None; 4];
        if self.life.dead {
            return out;
        }
        if self.heart.on {
            let (x, y, r) = self.heart_circle();
            out[0] = Some(PlacedBox { x, y, shape: Shape::Circle { r }, role: HitRole::Hurt });
        } else if self.son.fighting() {
            for (slot, (_, b)) in out.iter_mut().zip(self.son_pose().iter().filter(|(_, b)| b.role.is_hurt())) {
                *slot = Some(b);
            }
        } else {
            out = self.body();
        }
        out
    }

    /// Centro y semiejes para `state.enemy` (el cuerpo, o donde quede el jefe si no hay blanco).
    pub(super) fn target_box(&self) -> (f32, f32, f32, f32) {
        match self.boss_boxes()[0] {
            Some(PlacedBox { x, y, shape: Shape::Box { hw, hh }, .. }) => (x, y, hw, hh),
            Some(PlacedBox { x, y, shape: Shape::Circle { r }, .. }) => (x, y, r, r),
            None if self.son.st != son::OFF => (self.son.x, self.son.y, 0.0, 0.0),
            None => (self.x, self.y, 0.0, 0.0),
        }
    }
}
