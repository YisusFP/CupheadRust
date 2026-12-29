//! Lo que solo pasa en Inkwell Hell: la camara se aleja al subir al casino y la cueva de la entrada oscurece al jugador.
use super::*;

/// Si el circulo del jugador toca la caja (centro y medios lados).
fn touches(state: &MapState, area: (f32, f32, f32, f32)) -> bool {
    let dx = ((state.x - area.0).abs() - area.2).max(0.0);
    let dy = ((state.y - area.1).abs() - area.3).max(0.0);
    dx * dx + dy * dy <= MAP_PLAYER_RADIUS * MAP_PLAYER_RADIUS
}

/// MapZoomOut.EaseInOutQuad
fn ease_in_out_quad(start: f32, end: f32, time: f32) -> f32 {
    let t = time * 2.0;
    if t < 1.0 {
        return end / 2.0 * t * t + start;
    }
    let t = t - 1.0;
    -end / 2.0 * (t * (t - 2.0) - 1.0) + start
}

/// MapZoomOut.Update: la camara persigue el tamano que toca, tambien al salir de la zona.
pub(super) fn zoom(state: &mut MapState, dt: f32) {
    let Some(z) = isle(state.world).and_then(|i| i.zoom.as_ref()) else { return };
    let ratio = if touches(state, z.area) {
        // La distancia es de Vector3 y MapSprite.Update deja la z del jugador igual a su altura.
        let (dx, dy, dz) = (state.x - z.x, state.y - z.y, state.y);
        1.0 - (sqrtf(dx * dx + dy * dy + dz * dz) / z.area.3).clamp(0.0, 1.0)
    } else {
        0.0
    };
    let target = ease_in_out_quad(MAP_CAM_HALF_H, z.max - MAP_CAM_HALF_H, ratio);
    state.ortho += (target - state.ortho) * dt.min(1.0); // ZoomSharpness: 1
}

/// ChangeLightingZone.Update. Fuera de la zona se queda el ultimo color.
pub(super) fn shade(state: &mut MapState) {
    let Some(s) = isle(state.world).and_then(|i| i.shade.as_ref()) else { return };
    if touches(state, s.area) {
        let (dx, dy) = (state.x - s.x, state.y - s.y);
        let t = (sqrtf(dx * dx + dy * dy) / s.reach).clamp(0.0, 1.0);
        state.shade = ((s.min + (1.0 - s.min) * t) * 255.0 + 0.5) as u8;
    }
}
