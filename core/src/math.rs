#[cfg(not(target_os = "psp"))]
pub fn sqrtf(x: f32) -> f32 {
    x.sqrt()
}

#[cfg(not(target_os = "psp"))]
pub fn atan2f(y: f32, x: f32) -> f32 {
    y.atan2(x)
}

#[cfg(not(target_os = "psp"))]
pub fn cosf(x: f32) -> f32 {
    x.cos()
}

#[cfg(not(target_os = "psp"))]
pub fn sinf(x: f32) -> f32 {
    x.sin()
}

#[cfg(not(target_os = "psp"))]
pub fn floorf(x: f32) -> f32 {
    x.floor()
}

#[cfg(not(target_os = "psp"))]
pub fn ceilf(x: f32) -> f32 {
    x.ceil()
}

#[cfg(target_os = "psp")]
unsafe extern "C" {
    #[link_name = "sqrtf"]
    fn c_sqrtf(x: f32) -> f32;
    #[link_name = "atan2f"]
    fn c_atan2f(y: f32, x: f32) -> f32;
    #[link_name = "cosf"]
    fn c_cosf(x: f32) -> f32;
    #[link_name = "sinf"]
    fn c_sinf(x: f32) -> f32;
    #[link_name = "floorf"]
    fn c_floorf(x: f32) -> f32;
    #[link_name = "ceilf"]
    fn c_ceilf(x: f32) -> f32;
}

#[cfg(target_os = "psp")]
pub fn sqrtf(x: f32) -> f32 {
    unsafe { c_sqrtf(x) }
}

#[cfg(target_os = "psp")]
pub fn atan2f(y: f32, x: f32) -> f32 {
    unsafe { c_atan2f(y, x) }
}

#[cfg(target_os = "psp")]
pub fn cosf(x: f32) -> f32 {
    unsafe { c_cosf(x) }
}

#[cfg(target_os = "psp")]
pub fn sinf(x: f32) -> f32 {
    unsafe { c_sinf(x) }
}

#[cfg(target_os = "psp")]
pub fn floorf(x: f32) -> f32 {
    unsafe { c_floorf(x) }
}

#[cfg(target_os = "psp")]
pub fn ceilf(x: f32) -> f32 {
    unsafe { c_ceilf(x) }
}

/// Equivalente a f32::round() (mitad lejos de cero), disponible tambien sin std.
#[inline]
pub fn roundf(x: f32) -> f32 {
    if x >= 0.0 { floorf(x + 0.5) } else { ceilf(x - 0.5) }
}

/// Equivalente a f32::rem_euclid(360.0), disponible tambien sin std.
#[inline]
pub fn wrap_degrees(angle: f32) -> f32 {
    let r = angle % 360.0;
    if r < 0.0 { r + 360.0 } else { r }
}
