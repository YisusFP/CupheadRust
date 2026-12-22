//! Ejes de los colliders girados para `geom` (forest/geom.rs pide `super::projectiles::axes`).

pub fn prepare() {}

#[inline]
pub fn axes(_id: usize, rad: f32) -> (f32, f32) {
    (crate::math::sinf(rad), crate::math::cosf(rad))
}
