//! Camara, limites y coral de la cueva, y el lanzamiento del pez, contra las trazas de Steam (Regular).
use super::calib::{idle_queen, near};
use super::*;

/// La camara sube y baja con el avion: alturas a las que Steam la deja con el avion quieto (cuadros 963 y 3882 de
/// `223940`, 392 de `224505` y, ya en la cueva, 4962 de `224337` y 5603 de `224505`).
#[test]
fn camera_follows_the_plane() {
    let rest = [(false, 17.633, 21.95), (false, -176.876, -20.68), (false, 91.633, 38.17), (true, 63.833, 37.71)];
    for (cave, plane, camera) in rest {
        let mut s = idle_queen(6);
        if cave {
            let mut g = *game(&mut s);
            g.start_merdusa(375.0, 120.0);
            g.start_head(&mut s);
            *game(&mut s) = g;
        }
        for _ in 0..120 {
            let m = &mut game(&mut s).rig.plane.motor;
            (m.x, m.y, m.target_x, m.target_y) = (-450.0, plane, -450.0, plane);
            heal(&mut s);
            frame(&mut s, &idle_input());
        }
        near(game_ref(&s).cam_y, camera, 0.1, "camara");
    }
}

/// Lo mas arriba y lo mas abajo que llega el avion: techo 480 - 65 y suelo -250 + 35, que en la cueva baja a -300. Con el
/// boton apretado se pasa 8.67 px (un cuadro de velocidad), como en Steam.
#[test]
fn the_cave_lowers_the_floor_and_keeps_the_ceiling() {
    for (cave, floor) in [(false, -215.0), (true, -265.0)] {
        let mut s = idle_queen(7);
        if cave {
            let mut g = *game(&mut s);
            g.start_merdusa(375.0, 120.0);
            g.start_head(&mut s);
            *game(&mut s) = g;
        }
        for (dir, end) in [(1, 415.0 + 8.67), (-1, floor - 8.67)] {
            for _ in 0..180 {
                heal(&mut s);
                game(&mut s).stone.left = 0.0;
                frame(&mut s, &InputState { move_y: dir, ..idle_input() });
            }
            near(game_ref(&s).rig.plane.motor.y, end, 0.5, "limite");
        }
    }
}

/// `224337` f1288..1535: del ultimo disparo del abanico al reposo, 142 cuadros con el pez en la mano y 105 al lanzarlo.
#[test]
fn the_fish_is_thrown_on_time() {
    let mut s = idle_queen(8);
    let g = game(&mut s);
    (g.queen.want, g.queen.fish_order) = (queen::FISH, 1);
    run_until(&mut s, 20.0, "ultimo disparo", |s| game_ref(s).queen.phase == 7);
    let held = run_until(&mut s, 5.0, "lanzamiento", |s| game_ref(s).queen.phase == 8);
    let thrown = run_until(&mut s, 5.0, "reposo", |s| game_ref(s).queen.act == queen::IDLE);
    near(held as f32, 142.0, 1.5, "pez en la mano");
    near(thrown as f32, 105.0, 1.5, "lanzamiento");
}

/// El coral de la cueva lastima. Los pasos mas justos de Steam sin recibir golpe (`224505` f4678 y f5212, `223940`
/// f5562: el coral queda a unos 30 px) no lo tocan; un poco mas abajo, si.
#[test]
fn the_coral_hurts_but_leaves_the_gap_steam_flew_through() {
    let mut s = idle_queen(9);
    let mut g = *game(&mut s);
    g.start_merdusa(375.0, 120.0);
    g.start_head(&mut s);
    assert!(!g.coral_touches(-400.0, -260.0, 37.5, 25.0), "aun no ha entrado");
    g.head.act = head::IDLE;
    for (scroll, x, y) in [(1970.9, 183.4, -143.3), (4952.4, 306.5, -172.2), (7152.2, -580.0, -76.9)] {
        g.head.scroll = scroll;
        assert!(!g.coral_touches(x, y, 37.5, 25.0), "libre en {scroll}");
        assert!(g.coral_touches(x, y - 60.0, 37.5, 25.0), "suelo en {scroll}");
        assert!((0..60).any(|k| g.coral_touches(x, y + 10.0 * k as f32, 37.5, 25.0)), "techo en {scroll}");
    }
    // y le quita vida al avion
    *game(&mut s) = g;
    heal(&mut s);
    let floor = InputState { move_y: -1, ..idle_input() };
    for _ in 0..240 {
        frame(&mut s, &floor);
    }
    assert!(game_ref(&s).rig.plane.status.health < 3);
}
