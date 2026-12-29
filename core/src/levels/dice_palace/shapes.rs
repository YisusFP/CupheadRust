//! Colliders del palacio para dibujar las cajas (`shared/render_dice_*.cpp`) y para el overlay de F1. Solo lee: salen de las
//! mismas funciones que deciden golpes, parrys y plataformas, asi que lo que se ve es lo que toca.
//!
//! Mismo contrato que `frogs_debug_shapes`. Cada forma es `[tipo, x, y, a, b, angulo]`:
//! - 0 circulo / 1 caja que recibe disparos (`a` = radio o semiejes `a`, `b`; la caja puede ir girada, en radianes);
//! - 2 caja / 3 circulo / 6 caja girada que lastima;
//! - 4 circulo / 10 caja que se parrea;
//! - 5 suelo o tapa de plataforma: cara de arriba, semiancho `a` y alto `b`;
//! - 7 caja del avion; 11 caja / 12 circulo que frena balas sin recibir dano.
use super::*;
use crate::plane::fight::PlaneRig;

pub const MAX_SHAPES: usize = 160;
/// Medio ancho del suelo: sobra por los dos lados de la pantalla.
const GROUND_HALF: f32 = 1400.0;

pub(super) type Boxed = (f32, f32, f32, f32);

pub(super) struct Shapes<'a> {
    out: &'a mut [[f32; 6]],
    n: usize,
}

impl Shapes<'_> {
    fn push(&mut self, kind: u8, (x, y, a, b): Boxed, angle: f32) {
        if let Some(slot) = self.out.get_mut(self.n) {
            *slot = [kind as f32, x, y, a, b, angle];
            self.n += 1;
        }
    }

    pub fn target(&mut self, area: Boxed) {
        self.push(1, area, 0.0);
    }

    pub fn target_tilted(&mut self, area: Boxed, angle: f32) {
        self.push(1, area, angle);
    }

    pub fn target_circle(&mut self, x: f32, y: f32, r: f32) {
        self.push(0, (x, y, r, 0.0), 0.0);
    }

    pub fn wall(&mut self, area: Boxed) {
        self.push(11, area, 0.0);
    }

    pub fn wall_tilted(&mut self, area: Boxed, angle: f32) {
        self.push(11, area, angle);
    }

    pub fn wall_circle(&mut self, x: f32, y: f32, r: f32) {
        self.push(12, (x, y, r, 0.0), 0.0);
    }

    pub fn hurt(&mut self, area: Boxed) {
        self.push(2, area, 0.0);
    }

    pub fn hurt_tilted(&mut self, area: Boxed, angle: f32) {
        self.push(6, area, angle);
    }

    pub fn hurt_circle(&mut self, x: f32, y: f32, r: f32) {
        self.push(3, (x, y, r, 0.0), 0.0);
    }

    pub fn parry(&mut self, area: Boxed) {
        self.push(10, area, 0.0);
    }

    pub fn parry_circle(&mut self, x: f32, y: f32, r: f32) {
        self.push(4, (x, y, r, 0.0), 0.0);
    }

    pub fn ground(&mut self, y: f32) {
        self.push(5, (0.0, y, GROUND_HALF, 0.0), 0.0);
    }

    pub fn platform(&mut self, x: f32, top: f32, half: f32, tall: f32) {
        self.push(5, (x, top, half, tall), 0.0);
    }

    pub fn plane(&mut self, rig: &PlaneRig) {
        self.push(7, rig.plane.hurtbox(), 0.0);
    }
}

fn shapes(state: &GameState, out: &mut [[f32; 6]]) -> usize {
    let mut list = Shapes { out, n: 0 };
    match state.level_id {
        LEVEL_KING_DICE => court::shapes(state, &mut list),
        LEVEL_DICE_BOOZE => booze::shapes(state, &mut list),
        LEVEL_DICE_HORSE => horse::shapes(state, &mut list),
        LEVEL_DICE_MEMORY => memory::shapes(state, &mut list),
        LEVEL_DICE_CIGAR => cigar::shapes(state, &mut list),
        LEVEL_DICE_DOMINO => domino::shapes(state, &mut list),
        LEVEL_DICE_CHIPS => chips::shapes(state, &mut list),
        LEVEL_DICE_EIGHT_BALL => eightball::shapes(state, &mut list),
        LEVEL_DICE_ROULETTE => roulette::shapes(state, &mut list),
        LEVEL_DICE_RABBIT => rabbit::shapes(state, &mut list),
        _ => {}
    }
    list.n
}

/// Rellena `out` con los colliders activos en este cuadro de un nivel del palacio. Devuelve cuantos (0 en otro nivel).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    let Some(s) = (unsafe { state.as_ref() }) else { return 0 };
    if out.is_null() || !is_palace(s.level_id) {
        return 0;
    }
    shapes(s, unsafe { core::slice::from_raw_parts_mut(out, cap as usize) }) as u32
}

#[cfg(test)]
mod tests {
    use super::super::super::boss::test_state;
    use super::*;
    use crate::math::{cosf, sinf};

    /// El punto cae dentro de la forma, con `slack` px de margen (negativo = bien adentro).
    fn inside(s: &[f32; 6], x: f32, y: f32, slack: f32) -> bool {
        let (dx, dy) = (x - s[1], y - s[2]);
        if matches!(s[0] as u8, 0 | 3 | 4 | 12) {
            return dx * dx + dy * dy <= (s[3] + slack) * (s[3] + slack);
        }
        let (sn, cs) = (sinf(s[5]), cosf(s[5]));
        (dx * cs + dy * sn).abs() <= s[3] + slack && (dy * cs - dx * sn).abs() <= s[4] + slack
    }

    /// Barre la pantalla con un punto y compara lo que contesta la pelea con lo que se dibuja.
    fn sweep(s: &mut GameState, note: &str) -> (usize, usize) {
        let mut buf = [[0.0f32; 6]; MAX_SHAPES];
        let n = dice_debug_shapes(s, buf.as_mut_ptr(), MAX_SHAPES as u32) as usize;
        assert!(n < MAX_SHAPES, "{note}: no caben");
        let hooks = crate::levels::hooks(s.level_id).unwrap();
        let (mut hurts, mut stops) = (0, 0);
        for i in 0..64 {
            for j in 0..40 {
                let (x, y) = (-655.0 + i as f32 * 21.0, -365.0 + j as f32 * 18.7);
                let any = |kinds: &[u8], slack: f32| {
                    buf[..n].iter().any(|f| kinds.contains(&(f[0] as u8)) && inside(f, x, y, slack))
                };
                let hurt = (hooks.hits_player)(s, x, y, 0.1, 0.1);
                let stop = (hooks.circle_hits)(s, x, y, 0.1);
                assert!(!hurt || any(&[2, 3, 6], 1.5), "{note}: lastima en {x},{y} y no se dibuja");
                assert!(hurt || !any(&[2, 3, 6], -1.5), "{note}: se dibuja en {x},{y} y no lastima");
                assert!(!stop || any(&[0, 1, 11, 12], 1.5), "{note}: frena balas en {x},{y} y no se dibuja");
                assert!(stop || !any(&[0, 1, 11, 12], -1.5), "{note}: se dibuja en {x},{y} y no frena balas");
                (hurts, stops) = (hurts + hurt as usize, stops + stop as usize);
            }
        }
        (hurts, stops)
    }

    #[test]
    fn what_is_drawn_is_what_hits() {
        const IDLE: InputState = unsafe { core::mem::zeroed() };
        for level in LEVEL_KING_DICE..=LEVEL_DICE_ROULETTE {
            let mut s = test_state(level as u32);
            assert_eq!(crate::game_init_dice(&mut *s, level, level as u32 * 7 + 1), 1);
            let mut hub = Hub::new(&mut 1);
            hub.moved = 13; // el tablero, a una tirada de la pelea
            crate::dice_hub_enter(&mut *s, &hub);
            let mut seen = (0, 0);
            for frame in 0..60 * 24 {
                s.invuln_timer = 1.0;
                match level {
                    LEVEL_DICE_HORSE => horse::set_plane_health(&mut s, 3),
                    LEVEL_DICE_MEMORY => memory::set_plane_health(&mut s, 3),
                    _ => {}
                }
                if level == LEVEL_KING_DICE && !court::CourtView::of(&s).battle {
                    // se para bajo el dado y salta para el parry
                    let v = court::CourtView::of(&s);
                    let near = v.die == 1 && (s.x - v.die_x).abs() < 40.0 && (s.grounded || s.y + 130.0 > v.die_y);
                    let press = near && frame % 2 == 0;
                    let dx = v.die_x - s.x;
                    let move_x = if dx.abs() < 12.0 { 0 } else { dx.signum() as i8 };
                    crate::game_update(&mut *s, &InputState { move_x, jump_pressed: press, jump_held: press, ..IDLE }, 1.0 / 60.0);
                } else {
                    crate::game_update(&mut *s, &IDLE, 1.0 / 60.0);
                }
                if s.intro_state != INTRO_STATE_BATTLE && frame % 47 == 0 {
                    let (h, b) = sweep(&mut s, &std::format!("nivel {level} cuadro {frame}"));
                    seen = (seen.0 + h, seen.1 + b);
                }
            }
            assert!(seen.0 > 0 && seen.1 > 0, "nivel {level}: no se comparo nada {seen:?}");
        }
    }
}
