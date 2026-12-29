//! Golden Master de la fase 1: se repiten las tres partidas de Steam con sus mandos y la posicion real del avion, y se
//! compara la vida del jefe y los golpes. Los sorteos no salen de la traza: solo se le dan el primer orbe y el primer
//! Shotbot. Tambien la camara de las tres enteras. Si las trazas no estan en disco (no van en git), la prueba se salta.
use super::*;

struct Take {
    name: &'static str,
    /// Cuadros de la pelea del primer orbe y del primer Shotbot.
    orb: u32,
    bot: u32,
    /// Filas en las que el jugador cambia de arma (de los sonidos de disparo).
    swaps: &'static [usize],
    rows: usize,
}

const TAKES: [Take; 3] = [
    Take { name: "233027", orb: 357, bot: 199, swaps: &[151, 214], rows: 1680 },
    Take { name: "232745", orb: 297, bot: 139, swaps: &[109, 868, 1531], rows: 1580 },
    Take { name: "232817", orb: 235, bot: 199, swaps: &[97, 476], rows: 1700 },
];

/// `trace_robot_20261221_<name>.csv`, si esta en disco.
fn trace(name: &str) -> Option<std::string::String> {
    let path = std::format!("{}/src/tests/traces/trace_robot_20261221_{name}.csv", env!("CARGO_MANIFEST_DIR"));
    let text = std::fs::read_to_string(&path).ok();
    if text.is_none() {
        std::println!("sin traza {name}: se salta");
    }
    text
}

/// Mayor diferencia de vida con Steam (mirada cada 100 filas) y filas en las que algo pego al avion.
fn play(take: &Take, seed: u32, text: &str) -> (f32, std::vec::Vec<usize>) {
    let mut s = new_fight(DIFF_NORMAL, seed);
    s.intro_state = INTRO_STATE_FIGHT;
    crate::weapons::loadout::ws(&mut s).plane_bomb_unlocked = true;
    game(&mut s).giant.sync_for_test(take.orb, take.bot);
    let (mut worst, mut hits) = (0.0f32, std::vec![]);
    let rows = text.lines().filter(|l| !l.starts_with('#')).skip(1);
    for (i, line) in rows.enumerate().take(take.rows) {
        let c: std::vec::Vec<&str> = line.split(',').collect();
        if c[18] == "1" {
            continue; // pausa de un parry
        }
        let num = |k: usize| c[k].parse::<f32>().unwrap();
        let on = |k: usize| c[k] == "1";
        let input = InputState {
            move_x: num(2) as i8,
            move_y: num(3) as i8,
            jump_pressed: on(4),
            jump_held: on(5),
            dash_pressed: on(6),
            dash_held: on(7),
            lock_held: on(8),
            shoot_held: on(9),
            ex_pressed: false,
        };
        if take.swaps.contains(&i) {
            crate::weapons::loadout::ws(&mut s).plane_switch_pending = true;
        }
        s.hitstop_timer = 0.0;
        game(&mut s).rig.plane.status.health = 3;
        frame(&mut s, &input);
        let g = game(&mut s);
        if g.rig.plane.status.health < 3 {
            hits.push(i);
        }
        let m = &mut g.rig.plane.motor;
        if (m.x - num(11)).abs() + (m.y - num(12)).abs() > 0.5 {
            (m.x, m.y, m.target_x, m.target_y) = (num(11), num(12), num(11), num(12));
        }
        if i % 100 == 99 {
            worst = worst.max((num(16) - g.life.hp).abs());
        }
    }
    (worst, hits)
}

#[test]
fn steam_takes_end_with_the_same_health() {
    for take in &TAKES {
        let Some(text) = trace(take.name) else { continue };
        for seed in 1..=6 {
            let (worst, hits) = play(take, seed, &text);
            std::println!("{} semilla {seed}: vida a {worst} de Steam, golpes en {hits:?}", take.name);
            assert!(worst <= 50.0, "{} semilla {seed}: {worst}", take.name);
            match take.name {
                // el jugador no recibe ni un golpe en este tramo
                "233027" => assert!(hits.is_empty(), "{hits:?}"),
                // el laser le da en 1174
                "232745" => assert!(hits.iter().any(|h| h.abs_diff(1174) <= 6), "{hits:?}"),
                _ => {}
            }
        }
    }
}

/// La camara de Steam (filas `K` de `_boss.csv`, con su temblor) contra la del port, con el avion donde estuvo alli.
#[test]
fn camera_follows_the_plane_like_in_steam() {
    for take in &TAKES {
        let (Some(text), Some(boss)) = (trace(take.name), trace(&std::format!("{}_boss", take.name))) else { continue };
        let num = |t: &str| t.parse::<f32>().unwrap();
        let mut camera = std::vec![];
        for line in boss.lines() {
            let c: std::vec::Vec<&str> = line.split(',').collect();
            if c.get(1) == Some(&"K") {
                camera.push((num(c[0]) as usize, num(c[4])));
            }
        }
        let rows: std::vec::Vec<std::vec::Vec<&str>> =
            text.lines().filter(|l| !l.starts_with('#')).skip(1).map(|l| l.split(',').collect()).collect();
        let mut s = new_fight(DIFF_NORMAL, 1);
        let g = game(&mut s);
        assert!((g.cam_y - camera[0].1).abs() < 0.2, "al empezar: {} y {}", g.cam_y, camera[0].1);
        let (mut error, mut low, mut high) = (0.0, g.cam_y, g.cam_y);
        for (n, y) in &camera[1..] {
            let Some(row) = rows.get(n - 1) else { break };
            (g.rig.plane.motor.x, g.rig.plane.motor.y) = (num(row[11]), num(row[12]));
            g.step_camera(DT);
            error += (g.cam_y - y).abs();
            (low, high) = (low.min(g.cam_y), high.max(g.cam_y));
        }
        error /= camera.len() as f32;
        std::println!("{}: camara a {error:.2} px de media, de {low:.1} a {high:.1}", take.name);
        assert!(error < 0.5, "{}: {error}", take.name);
        assert!(low >= -10.0 && high <= 24.0 && high - low > 15.0, "{low} {high}");
    }
}
