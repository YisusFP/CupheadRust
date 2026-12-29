//! Repite las pulsaciones de las cuatro partidas de Steam y compara avion, chorro y camara cuadro a cuadro.
//! Las trazas no van en git: sin ellas no comprueba nada.
use super::*;
use std::collections::HashMap;
use std::string::String;
use std::vec::Vec;

fn read(name: &str) -> Option<String> {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    std::fs::read_to_string(dir.join(name)).ok()
}

/// (cuadros, cuadros con el avion a menos de 0.1 px, error medio de la camara).
///
/// Solo vuela: golpes, parrys y piedra de la partida real no pasan aqui, asi que tras cada diferencia el avion vuelve a
/// donde estaba en Steam. El caballito si se pone en su sitio, para que empuje.
fn replay(id: &str) -> Option<(usize, usize, f32)> {
    let base = std::format!("trace_flyingmermaid_20261221_{id}");
    let (csv, boss) = (read(&std::format!("{base}.csv"))?, read(&std::format!("{base}_boss.csv"))?);
    let num = |t: &str| t.parse::<f32>().unwrap_or(0.0);
    let (mut camera, mut sea, mut cave) = (HashMap::new(), HashMap::new(), usize::MAX);
    for line in boss.lines() {
        let c: Vec<&str> = line.split(',').collect();
        let Some(n) = c.first().and_then(|n| n.parse::<usize>().ok()) else { continue };
        match (c[1], c[2]) {
            ("K", _) => _ = camera.insert(n, num(c[4])),
            ("A", name) if name.contains("Seahorse") && line.contains("seahorse_spit") => {
                sea.insert(n, (num(c[3]), num(c[4])));
            }
            // antes de la cueva espera fuera de la pantalla
            ("A", "Merdusa_Head") if num(c[4]) > 0.0 => cave = cave.min(n),
            _ => {}
        }
    }
    let mut s = new_fight(DIFF_NORMAL, 1);
    s.intro_state = INTRO_STATE_FIGHT;
    let mut prev = (-550.0, 74.3);
    crate::plane::spawn(&mut game(&mut s).rig.plane.motor, prev.0, prev.1);
    let (mut same, mut error) = (0, 0.0);
    let rows: Vec<Vec<&str>> =
        csv.lines().filter(|l| !l.starts_with('#')).skip(1).map(|l| l.split(',').collect()).collect();
    for (n, r) in rows.iter().enumerate() {
        if n == cave {
            let mut g = *game(&mut s);
            g.start_merdusa(375.0, 120.0);
            g.start_head(&mut s);
            g.head.body_t = 100.0;
            *game(&mut s) = g;
        }
        let on = |k: usize| r[k] == "1";
        let input = InputState {
            move_x: r[2].parse().unwrap(),
            move_y: r[3].parse().unwrap(),
            jump_pressed: on(4),
            jump_held: on(5),
            dash_pressed: on(6),
            dash_held: on(7),
            lock_held: on(8),
            shoot_held: on(9),
            ex_pressed: on(10),
        };
        let dt = num(r[1]);
        heal(&mut s);
        s.super_meter = num(r[22]);
        let horse = &mut game(&mut s).sea;
        (horse.st, horse.spray) = (critters::OFF, 0);
        if let Some(&(x, y)) = sea.get(&n) {
            (horse.x, horse.y, horse.st, horse.spray) = (x, y, critters::RISE, 1);
        }
        begin_frame(&mut s);
        if super_paused(&s) {
            step_super_paused(&mut s, dt);
        } else {
            step_plane(&mut s, &input, dt);
            combat(&mut s, dt);
        }
        end_frame(&mut s, dt);
        s.bullets.iter_mut().for_each(|b| b.active = false);
        error += (game_ref(&s).cam_y - camera.get(&n).copied().unwrap_or(0.0)).abs();
        let (x, y) = (num(r[11]), num(r[12]));
        let m = &mut game(&mut s).rig.plane.motor;
        if (m.x - x).abs().max((m.y - y).abs()) < 0.1 {
            same += 1;
        } else {
            let k = crate::plane::EASING * dt;
            crate::plane::spawn(m, x, y);
            (m.target_x, m.target_y) = (prev.0 + (x - prev.0) / k, prev.1 + (y - prev.1) / k);
        }
        prev = (x, y);
    }
    Some((rows.len(), same, error / rows.len() as f32))
}

/// Con la camara fija el error medio era de 30 a 41 px.
#[test]
fn plane_and_camera_follow_the_steam_runs() {
    for id in ["223940", "224144", "224337", "224505"] {
        let Some((frames, same, camera)) = replay(id) else { continue };
        std::println!("{id}: avion {same}/{frames}, camara {camera:.2} px");
        assert!(same * 100 >= frames * 92, "{id}: avion {same}/{frames}");
        assert!(camera < 1.0, "{id}: camara a {camera} px");
    }
}
