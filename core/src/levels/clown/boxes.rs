//! Cajas de golpe de Beppi y sus piezas (`HitTable`). Medidas de los colliders de Steam (`trace_clown_20261204_001142`),
//! con la figura mirando a la izquierda (`scale` = 1).
use super::super::common::{HitKey, HitRole, HitTable, Hitbox, Interp, Shape, ShapeKind};
use super::super::platform::Ease;
use HitRole::{Both, Hazard, Hurt};

/// Clips del coche: son la "fase" con la que se consulta `CAR`.
pub const FORWARD: u8 = 0;
pub const BACK: u8 = 1;
pub const WARN: u8 = 2;
pub const DASH: u8 = 3;
pub const BRAKE: u8 = 4;

const fn k(t: f32, ox: f32, oy: f32, hw_or_r: f32, hh: f32) -> HitKey {
    HitKey { t, ox, oy, hw_or_r, hh, enabled: true, interp: Interp::Ease(Ease::Linear) }
}
const fn body(clip: u8) -> Hitbox {
    Hitbox::animated(Both, ShapeKind::Box).phases(1 << clip)
}
const fn wheel(clip: u8) -> Hitbox {
    Hitbox::animated(Both, ShapeKind::Circle).phases(1 << clip)
}

/// Cuerpo y rueda del coche en cada clip de Unity (`anim_level_clown_clown_*`). Son sus poses a 60 Hz reducidas a las
/// claves que hacen falta: se apartan menos de 2.5 px del original (8 px en el frenado, que tiembla a cada cuadro).
#[rustfmt::skip]
pub static CAR: HitTable<10, 65> = HitTable::new()
    .with_clip(body(FORWARD), &[k(0.0, -20.7, 51.4, 67.0, 129.5)])
    .with_clip(wheel(FORWARD), &[k(0.0, -135.0, -23.6, 94.0, 0.0), k(0.6667, -135.0, 9.9, 94.0, 0.0)])
    .with_clip(body(BACK), &[k(0.0, -20.7, 51.4, 67.0, 129.5)])
    .with_clip(wheel(BACK), &[k(0.0, -135.0, 11.6, 94.0, 0.0), k(0.6333, -135.0, -19.0, 94.0, 0.0)])
    .with_clip(body(WARN), &[
        k(0.0, -11.3, 64.3, 44.5, 130.8), k(0.3667, 189.3, 40.5, 46.5, 115.3), k(0.4, 195.3, 40.0, 46.5, 115.0),
        k(0.4167, 195.3, 51.4, 67.0, 129.5),
    ])
    .with_clip(wheel(WARN), &[
        k(0.0, -135.0, -23.6, 94.0, 0.0), k(0.1167, -43.4, -31.5, 94.0, 0.0), k(0.15, -21.8, -32.5, 94.0, 0.0),
        k(0.1833, -5.9, -32.1, 94.0, 0.0), k(0.2667, 15.5, -26.0, 94.0, 0.0), k(0.3667, 30.3, -15.9, 94.0, 0.0),
        k(0.4, 31.1, -16.5, 94.0, 0.0),
    ])
    .with_clip(body(DASH), &[
        k(0.0, 188.7, 40.0, 60.0, 115.0), k(0.125, 134.4, 30.0, 60.0, 115.0), k(0.375, 105.3, 30.0, 44.1, 115.0),
    ])
    .with_clip(wheel(DASH), &[
        k(0.0, 23.7, -21.0, 107.1, 0.0), k(0.125, -55.9, -26.9, 107.6, 0.0), k(0.375, -104.7, -17.5, 95.1, 0.0),
    ])
    .with_clip(body(BRAKE), &[
        k(0.0, -20.7, 51.4, 67.0, 129.5), k(0.0333, -162.4, 86.9, 52.4, 141.2), k(0.05, -180.9, 97.3, 45.1, 147.9),
        k(0.0833, -117.3, 105.4, 34.1, 159.7), k(0.1333, -101.3, 106.8, 34.9, 162.5), k(0.1667, -62.0, 114.3, 48.8, 145.7),
        k(0.2, -43.0, 138.0, 48.8, 139.3), k(0.2833, -33.2, 152.0, 48.8, 131.5), k(0.3333, -32.3, 156.1, 48.8, 113.0),
        k(0.4167, -22.1, 95.1, 48.8, 159.8), k(0.5, -8.0, 56.6, 48.8, 140.1), k(0.5667, 17.0, 48.4, 48.8, 124.4),
        k(0.65, 51.8, 65.3, 48.8, 124.4), k(0.6667, 50.3, 65.7, 48.8, 124.4), k(0.7, -26.2, 57.4, 48.8, 124.4),
        k(0.7167, -45.3, 55.0, 48.8, 124.4), k(1.0833, -25.2, 55.0, 48.8, 124.4),
    ])
    .with_clip(wheel(BRAKE), &[
        k(0.0, -157.1, -6.1, 94.0, 0.0), k(0.0333, -169.3, 6.9, 74.3, 0.0), k(0.05, -158.1, 12.5, 64.4, 0.0),
        k(0.0833, -105.5, 25.5, 54.4, 0.0), k(0.1333, -92.5, 59.2, 77.8, 0.0), k(0.2, -23.1, 133.4, 84.5, 0.0),
        k(0.25, -30.0, 160.0, 81.9, 0.0), k(0.3167, 13.2, 125.0, 76.4, 0.0), k(0.3667, 27.5, 95.5, 92.6, 0.0),
        k(0.3833, 33.4, 61.0, 98.9, 0.0), k(0.4167, 50.0, -40.0, 108.2, 0.0), k(0.4333, 58.0, -46.5, 108.2, 0.0),
        k(0.5333, 104.1, -19.5, 108.2, 0.0), k(0.5833, 159.0, -17.8, 108.2, 0.0), k(0.6333, 155.5, -20.0, 108.2, 0.0),
        k(0.65, 176.6, -21.1, 108.2, 0.0), k(0.6667, 158.8, -22.2, 108.2, 0.0), k(0.6833, 47.3, -23.2, 108.2, 0.0),
        k(0.7, -94.1, -24.1, 108.2, 0.0), k(0.7167, -159.7, -24.4, 108.2, 0.0), k(0.75, -143.8, -24.4, 108.2, 0.0),
        k(1.0833, -121.3, -24.4, 108.2, 0.0),
    ]);

/// Las tres figuras fijas: globo (fase 1), caballo (2) y columpio (3).
///
/// La cabeza del globo es `Hurt` y nada mas: en Unity solo lleva `DamageReceiver`, ningun componente que danie al
/// tocarla. El columpio tampoco lastima. Del caballo, el cuerpo lastima pero no recibe balas.
pub static BOSS: HitTable<4, 0> = HitTable::new()
    .with(Hitbox::fixed(Hurt, -6.6, 122.61, Shape::Circle { r: 138.54 }).phases(1 << 1))
    .with(Hitbox::fixed(Both, 32.3, -108.4, Shape::Box { hw: 59.8, hh: 149.3 }).phases(1 << 2))
    .with(Hitbox::fixed(Hazard, 33.7, -207.9, Shape::Box { hw: 178.65, hh: 55.26 }).phases(1 << 2))
    .with(Hitbox::fixed(Hurt, 0.0, 0.0, Shape::Box { hw: 89.07, hh: 169.0 }).phases(1 << 3));

/// Pato colgado de su punto en el riel. El foco (caja 2) esta cerrado salvo mientras lo lleva puesto.
pub static DUCK: HitTable<3, 0> = HitTable::new()
    .with(Hitbox::fixed(Both, -1.9, -150.26, Shape::Box { hw: 36.33, hh: 23.05 }))
    .with(Hitbox::fixed(Both, -33.6, -112.48, Shape::Box { hw: 10.6, hh: 23.05 }))
    .with(Hitbox::fixed(Both, BULB.0, BULB.1, Shape::Circle { r: BULB_R }).gated());
/// El pato rosa solo tiene la caja grande (`Clown_Pink_Duck`): el cuerpo no lleva `Collider2D`.
pub static PINK_DUCK: HitTable<3, 0> =
    HitTable::new().with(Hitbox::fixed(Both, -5.0, -130.0, Shape::Box { hw: 50.0, hh: 40.0 }));
pub const DUCK_BULB_OPEN: u32 = 1 << 2;
pub const BULB: (f32, f32) = (5.02, -221.4);
pub const BULB_R: f32 = 25.2;
