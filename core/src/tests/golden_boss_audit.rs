//! Con CUPHEAD_AUDIT=1: estado de animacion de Rust por cuadro para comparar contra Steam (sprites del `_av.jsonl`
//! o clips de las filas A de `_boss.csv`). Lo leen los scripts de medicion de fidelidad (ranas, flor, Hilda, diablo).
use super::*;

pub(super) fn print(level: &str, name: &str, f: u32, state: &GameState) {
    unsafe extern "C" {
        fn frogs_view(s: *const GameState, o: *mut crate::levels::frogs::FrogsView) -> i32;
        fn flower_view(s: *const GameState, o: *mut crate::levels::flower::view::FlowerView) -> i32;
        fn blimp_view(s: *const GameState, o: *mut crate::levels::blimp::view::BlimpView) -> i32;
    }
    match level {
        // filas A de _boss.csv: cada cuadro
        "devil" => {
            println!(
                "GM_DEVIL {name} {f} {} {} {} {}",
                state.devil.body_anim, state.devil.p3_head_anim, state.enemy.phase, state.super_meter
            )
        }
        // _av.jsonl: una muestra cada 6 cuadros
        "frogs" if f.is_multiple_of(6) => {
            let mut v: crate::levels::frogs::FrogsView = unsafe { core::mem::zeroed() };
            if unsafe { frogs_view(state, &mut v) } != 0 {
                println!(
                    "GM_FROGS {name} {f} {} {} {} {} {} {} {} {} {} {}",
                    v.short_anim,
                    v.short_t,
                    v.short_hidden,
                    v.tall_anim,
                    v.tall_t,
                    v.tall_hidden,
                    v.frogs_dead,
                    v.morph_active,
                    v.morph_anim,
                    v.morph_t
                );
            }
        }
        "flower" if f.is_multiple_of(6) => {
            let mut v: crate::levels::flower::view::FlowerView = unsafe { core::mem::zeroed() };
            if unsafe { flower_view(state, &mut v) } != 0 {
                println!("GM_FLOWER {name} {f} {} {} {}", v.man_state, v.man_t, v.dead);
            }
        }
        "blimp" if f.is_multiple_of(6) => {
            let mut v: crate::levels::blimp::view::BlimpView = unsafe { core::mem::zeroed() };
            if unsafe { blimp_view(state, &mut v) } != 0 {
                println!("GM_BLIMP {name} {f} {} {} {}", v.lady_anim, v.lady_anim_t, v.lady_state);
            }
        }
        _ => {}
    }
}
