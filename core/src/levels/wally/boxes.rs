//! Cajas de golpe y donde esta el blanco del jefe en cada momento.
use super::anim::Clip;
use super::poses;
use super::*;
use crate::levels::hitbox::sample_keys;

/// El circulo de `Bird` en la casa cuando su clip no lo mueve.
const BIRD_CIRCLE: [f32; 3] = [-160.0, -100.0, 75.0];
/// "House Collider": lastima pero deja pasar las balas.
static HOUSE_WALL: HitTable<1, 0> =
    HitTable::new().with(Hitbox::fixed(HitRole::Hazard, 60.0, -50.0, Shape::Box { hw: 200.0, hh: 150.0 }));

/// Camilla: x y tamano de `Bird`, `Head`, `Top` y `Feet`.
const BED_BIRD: (f32, f32) = (-117.0, 147.0);
const HEAD_R: f32 = 83.1;
const TOP: (f32, f32, f32) = (83.4, 75.0, 37.5);
const FEET: (f32, f32, f32) = (-312.3, 44.3, 30.2);

/// Sprite del hijo, mirando a la izquierda (`flipped` al girar).
static SON: HitTable<1, 0> =
    HitTable::new().with(Hitbox::fixed(HitRole::Both, -20.0, -22.0, Shape::Box { hw: 55.0, hh: 75.0 }));

/// Enfermeras de la camilla: solo lastiman.
static NURSES: HitTable<2, 0> = HitTable::new()
    .with(Hitbox::fixed(HitRole::Hazard, -409.8, 0.0, Shape::Box { hw: 34.25, hh: 71.6 }))
    .with(Hitbox::fixed(HitRole::Hazard, 357.5, 0.0, Shape::Box { hw: 34.25, hh: 71.6 }));

fn touches(b: &PlacedBox, x: f32, y: f32, hw: f32, hh: f32) -> bool {
    match b.shape {
        Shape::Circle { r } => circle_box(b.x, b.y, r, x, y, hw, hh),
        Shape::Box { hw: w, hh: h } => box_box(b.x, b.y, w, h, x, y, hw, hh),
    }
}

impl BirdAnim {
    /// El circulo de `Bird` en la casa: `[x, y, radio]` respecto al pajaro.
    pub(super) fn house_circle(&self) -> [f32; 3] {
        let keys = match self.clip {
            Clip::Spit => poses::SPIT,
            Clip::Lasers => poses::LASERS,
            Clip::Whistle => poses::WHISTLE,
            Clip::FeathersIn => poses::FEATHERS_IN,
            Clip::Feathers => poses::FEATHERS,
            Clip::FeathersOut => poses::FEATHERS_OUT,
            Clip::Pant => poses::PANT,
            _ => return BIRD_CIRCLE,
        };
        let [_, x, y, r] = sample_keys(keys, self.t * 60.0);
        [x, y, r]
    }

    /// Los cuatro colliders de la camilla: `[Head.x, Head.y, Top.y, Bird.y, Feet.y]`.
    pub(super) fn bed_pose(&self) -> [f32; 5] {
        let keys = match self.clip {
            Clip::BedNine => poses::BED_NINE,
            Clip::BedMiddle => poses::BED_MIDDLE,
            Clip::BedEnd => poses::BED_END,
            Clip::DumpIn => poses::DUMP_IN,
            Clip::Dump => poses::DUMP,
            Clip::DumpPost => poses::DUMP_POST,
            Clip::DumpOut => poses::DUMP_OUT,
            Clip::HeartIn => poses::HEART_IN,
            Clip::HeartLoop => poses::HEART_LOOP,
            Clip::HeartOut => poses::HEART_OUT,
            _ => poses::BED_IDLE,
        };
        let [_, pose @ ..] = sample_keys(keys, self.t * 60.0);
        pose
    }
}

impl WallyState {
    fn son_pose(&self) -> HitPose<'static> {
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
                let [dx, dy, r] = self.anim.house_circle();
                out[0] = at(dx, dy, Shape::Circle { r });
            }
            REVIVING | STRETCHER => {
                let [hx, hy, top, bird, feet] = self.anim.bed_pose();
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

    /// El jefe de turno contra la caja del avion: cuerpo, pared de la casa, enfermeras o hijo.
    pub(super) fn body_touches(&self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        let extra = match self.form {
            HOUSE => HOUSE_WALL.at(self.x, self.y, 0, 0.0).box_hits_hazard(x, y, hw, hh),
            STRETCHER => NURSES.at(self.x, self.y + self.anim.nurse_lift(), 0, 0.0).box_hits_hazard(x, y, hw, hh),
            _ => false,
        };
        extra
            || (self.son.fighting() && self.son_pose().box_hits_hazard(x, y, hw, hh))
            || self.body().iter().flatten().any(|b| touches(b, x, y, hw, hh))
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
            out[0] = self.son_pose().iter().next().map(|(_, b)| b);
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
            None => {
                let (x, y) = self.wreck_center();
                (x, y, 0.0, 0.0)
            }
        }
    }

    /// Alrededor de donde salen las explosiones del vencido.
    pub(super) fn wreck_center(&self) -> (f32, f32) {
        if self.son.st != son::OFF { (self.son.x, self.son.y + SON_BURST.0) } else { (self.x, self.y + BIRD_BURST.0) }
    }
}
