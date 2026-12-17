//! Formas de colision reales de Ribby & Croaks para el overlay de depuracion (F1 / H) de plataform_pc.
//! Mismo contrato que `blimp_debug_shapes` / `flower_debug_shapes` / `slime_debug_shapes`:
//! cada forma es `[tipo, x, y, a, b, angulo]`.
//! - 0 circulo / 1 caja que recibe disparos ahora mismo (amarillo; a = radio o semiejes a, b).
//! - 2 caja / 3 circulo que dana al tocar (rojo).
//! - 4 circulo de parry (magenta): bolas rosas y la palanca (Switch) mientras el brazo esta abajo.
//! - 5 tapa de plataforma (azul): x, y de la cara superior y a = semiancho que pisa el jugador.
//! - 10 caja de parry (magenta): ParryBox del oni.
//! - 11 caja que detiene balas sin recibir dano (gris): ranas en FINAL_FORM, alta en Main, maquina cerrada.
//!
//! Todo sale de las mismas funciones que usan `circle_hits`, `hits_player`, `try_parry` y las plataformas.
use super::game::*;
use super::hits::*;
use super::morph::*;
use crate::types::*;

pub const MAX_SHAPES: usize = 96;

fn push(out: &mut [[f32; 6]], n: &mut usize, s: [f32; 6]) {
    if *n < out.len() {
        out[*n] = s;
        *n += 1;
    }
}

fn boxed(out: &mut [[f32; 6]], n: &mut usize, b: (f32, f32, f32, f32), hurt: bool, dmg: bool) {
    let k = if hurt { 1.0 } else { 11.0 };
    push(out, n, [k, b.0, b.1, b.2, b.3, 0.0]);
    if dmg {
        push(out, n, [2.0, b.0, b.1, b.2, b.3, 0.0]);
    }
}

pub fn shapes(state: &GameState, out: &mut [[f32; 6]]) -> usize {
    let mut n = 0;
    if state.level_won {
        return 0;
    }
    let g = game_ref(state);
    let s = &g.sim;
    let open = vulnerable(state);
    if !s.short.hidden {
        boxed(out, &mut n, short_box(g), open && !s.final_form, true);
    }
    if !s.tall_hidden {
        let main = s.state == super::consts::State::Main;
        boxed(out, &mut n, tall_box(g), open && !s.final_form && !main, true);
    }
    if s.morphed.active && !s.morphed.dead {
        boxed(out, &mut n, morph_box(), open && s.morphed.damageable, true);
    }
    if DEMON_TRIGGER_ACTIVE && s.demon_alive {
        let (x, y, h) = DEMON_BOX;
        push(out, &mut n, [1.0, x, y, h, h, 0.0]);
    }
    for f in s.fireflies.iter().filter(|f| f.alive && f.dying <= 0.0) {
        if f.collidable() {
            push(out, &mut n, [0.0, f.x - 7.0, f.y, 50.0, 0.0, 0.0]);
            push(out, &mut n, [3.0, f.x - 7.0, f.y, 50.0, 0.0, 0.0]);
        } else {
            push(out, &mut n, [5.0, f.x - 7.0, f.y, 50.0, 0.0, 0.0]); // invencible al salir
        }
    }
    for f in s.fireballs.iter().filter(|f| f.alive) {
        let dir = if f.vx >= 0.0 { 1.0 } else { -1.0 };
        push(out, &mut n, [3.0, f.x + 35.0 * dir, f.y, 35.0, 0.0, 0.0]);
        if f.parry {
            push(out, &mut n, [4.0, f.x + 35.0 * dir, f.y, 35.0, 0.0, 0.0]);
        }
    }
    for c in s.claps.iter().filter(|c| c.alive) {
        push(out, &mut n, [3.0, c.x, c.y, 40.0, 0.0, 0.0]);
    }
    for c in s.morphed.coins.iter().filter(|c| c.alive) {
        push(out, &mut n, [3.0, c.x, c.y, 30.0, 0.0, 0.0]);
    }
    if s.morphed.handle_enabled {
        push(out, &mut n, [4.0, SWITCH_POS.0, SWITCH_POS.1, SWITCH_RADIUS, 0.0, 0.0]);
    }
    for b in s.morphed.bullets.iter().filter(|b| b.alive) {
        let d = slot_damage_box(b);
        push(out, &mut n, [2.0, d.0, d.1, d.2, d.3, 0.0]);
        let (hw, top) = platform(b);
        push(out, &mut n, [5.0, b.x, top, hw, 0.0, 0.0]);
        match b.kind {
            MODE_TIGER => {
                let (x, y, r) = tiger_ball(b);
                push(out, &mut n, [3.0, x, y, r, 0.0, 0.0]);
            }
            MODE_ONI => {
                let f = oni_flame(b);
                push(out, &mut n, [2.0, f.0, f.1, f.2, f.3, 0.0]);
                let p = oni_parry(b);
                push(out, &mut n, [10.0, p.0, p.1, p.2, p.3, 0.0]);
            }
            _ => {
                if let Some(f) = bison_flame(b) {
                    push(out, &mut n, [2.0, f.0, f.1, f.2, f.3, 0.0]);
                }
            }
        }
    }
    n
}

/// Rellena `out` con las formas de Ribby & Croaks activas este cuadro (ver la cabecera). Devuelve cuantas.
#[unsafe(no_mangle)]
#[allow(clippy::not_unsafe_ptr_arg_deref)]
pub extern "C" fn frogs_debug_shapes(state: *const GameState, out: *mut [f32; 6], cap: u32) -> u32 {
    if state.is_null() || out.is_null() || cap == 0 {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_FROGS {
        return 0;
    }
    let buf = unsafe { core::slice::from_raw_parts_mut(out, cap as usize) };
    shapes(st, buf) as u32
}

#[cfg(test)]
mod tests {
    use super::*;
    use core::mem::MaybeUninit;

    fn fresh() -> GameState {
        let mut s = MaybeUninit::<GameState>::uninit();
        crate::init::game_init_frogs(s.as_mut_ptr(), 3);
        let mut s = unsafe { s.assume_init() };
        s.intro_state = INTRO_STATE_FIGHT;
        s
    }

    fn get(st: &GameState) -> std::vec::Vec<[f32; 6]> {
        let mut buf = [[0.0f32; 6]; MAX_SHAPES];
        let n = frogs_debug_shapes(st, buf.as_mut_ptr(), MAX_SHAPES as u32) as usize;
        buf[..n].to_vec()
    }

    #[test]
    fn main_shows_short_hurtbox_and_tall_as_blocker() {
        let st = fresh();
        let sh = get(&st);
        let sb = short_box(game_ref(&st));
        assert!(sh.iter().any(|s| s[0] == 1.0 && s[1] == sb.0 && s[3] == sb.2), "rana baja recibe disparos");
        assert!(sh.iter().any(|s| s[0] == 11.0), "la alta detiene balas sin dano en Main");
        assert_eq!(sh.iter().filter(|s| s[0] == 2.0).count(), 2, "las dos ranas danan por contacto");
    }

    #[test]
    fn projectiles_platforms_and_switch_are_reported() {
        let mut st = fresh();
        let g = game(&mut st);
        g.sim.fireballs[0] = super::super::sim::Fireball { alive: true, parry: true, x: 0.0, y: 0.0, vx: -900.0 };
        g.sim.morphed.handle_enabled = true;
        let mut b = SlotBullet::default();
        b.alive = true;
        b.kind = MODE_TIGER;
        b.x = 100.0;
        b.y = -200.0;
        g.sim.morphed.bullets[0] = b;
        let sh = get(&st);
        assert!(sh.iter().any(|s| s[0] == 4.0 && s[1] == -35.0), "bola rosa: circulo de parry");
        assert!(sh.iter().any(|s| s[0] == 4.0 && s[1] == SWITCH_POS.0), "palanca");
        assert!(sh.iter().any(|s| s[0] == 5.0 && s[1] == 100.0 && s[2] == -165.0), "tapa del tigre");
        assert!(sh.iter().any(|s| s[0] == 3.0 && s[3] == 40.0), "pelota del tigre");
        let mut other = MaybeUninit::<GameState>::uninit();
        crate::init::game_init(other.as_mut_ptr(), 1);
        let other = unsafe { other.assume_init() };
        assert!(get(&other).is_empty());
    }
}
