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
