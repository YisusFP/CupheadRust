// Esqueleto del diablo al morir en Fase 1 (DEVIL_P1_DEATH_JUMP): desde que cae al piso hasta que se
// lanza al foso. Hace dano por contacto (caja roja en el original) pero no recibe dano: los disparos lo
// atraviesan y devil_boss_hit_circle ya ignora DEVIL_STATE_END_P1.
// Cajas medidas sobre los huesos de cada fotograma del sprite (x, y, mitad_ancho, mitad_alto) en mundo;
// el ancho es el del torso, sin los brazos abiertos, como la caja del original.
use super::*;

const FIRST_FRAME: usize = 64; // 2.667 s: el esqueleto baja al piso
const BOXES: [(f32, f32, f32, f32); 28] = [
    (61.0, 251.5, 86.0, 161.5), // 64
    (0.0, 113.0, 86.0, 299.0),
    (6.0, 15.5, 86.0, 315.5),
    (3.0, -26.0, 86.0, 276.0),
    (5.0, -25.0, 86.0, 277.0),
    (3.0, -23.5, 86.0, 279.5),
    (7.0, -23.5, 86.0, 276.5), // 70
    (3.0, -24.0, 86.0, 277.0),
    (3.0, -24.0, 86.0, 277.0),
    (3.0, -24.0, 86.0, 277.0),
    (3.0, -24.0, 86.0, 277.0),
    (3.0, -24.0, 86.0, 277.0),
    (3.0, -24.0, 86.0, 277.0),
    (3.0, -24.0, 86.0, 277.0),
    (5.0, -12.5, 86.0, 286.5),
    (0.0, 51.5, 86.0, 351.5),  // 79: salto
    (-6.0, 87.5, 86.0, 320.5), // 80
    (-9.0, 129.0, 86.0, 271.0),
    (-8.0, 160.5, 86.0, 251.5),
    (-7.0, 102.5, 86.0, 305.5),
    (-9.0, 64.0, 86.0, 337.0),
    (-7.0, 43.0, 86.0, 362.0),
    (-3.0, -1.5, 86.0, 321.5),
    (-7.0, -41.5, 86.0, 280.5),
    (2.0, -80.5, 86.0, 237.5),
    (6.0, -125.0, 86.0, 204.0),
    (1.0, -175.0, 86.0, 155.0),  // 90
    (-45.0, -244.5, 86.0, 84.5), // 91: ultimo cuadro con huesos a la vista
];

/// Caja de dano del esqueleto, o None si no esta en pantalla.
/// render_devil.cpp lo dibuja con DEVIL_P1_DEATH_JUMP al tiempo `death_timer` mientras no se abra el foso.
pub(super) fn skeleton_box(d: &DevilState) -> Option<(f32, f32, f32, f32)> {
    if d.boss_state != DEVIL_STATE_END_P1 || d.hole_open {
        return None;
    }
    let frame = (d.death_timer.max(0.0) * 24.0) as usize;
    frame.checked_sub(FIRST_FRAME).and_then(|i| BOXES.get(i)).copied()
}
