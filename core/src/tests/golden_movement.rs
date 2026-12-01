//! Captura enfocada del movimiento de tierra (Goopy, Regular, Peashooter, sin EX). Comprueba que la captura
//! cubre lo que valida: dash en suelo y en el aire, golpe, aterrizaje tras el golpe y parry. La reproduccion
//! frame a frame la hace replay_golden_master_traces como con cualquier otra traza.
use super::*;
use std::path::Path;

struct Capture {
    name: String,
    header: Vec<(String, String)>,
    /// (dash_pressed, ex_pressed, grounded, hp, parry_hit, paused)
    rows: Vec<(bool, bool, bool, i32, bool, bool)>,
}

fn load(path: &Path) -> Option<Capture> {
    let txt = std::fs::read_to_string(path).ok()?;
    let mut header = Vec::new();
    let mut rows = Vec::new();
    for line in txt.lines() {
        if let Some(h) = line.strip_prefix("# ") {
            if let Some((k, v)) = h.split_once('=') {
                header.push((k.to_string(), v.to_string()));
            }
            continue;
        }
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 19 || c[0] == "frame" {
            continue;
        }
        rows.push((c[6] == "1", c[10] == "1", c[13] == "1", c[15].parse().unwrap_or(0), c[17] == "1", c[18] == "1"));
    }
    Some(Capture { name: path.file_name()?.to_string_lossy().into_owned(), header, rows })
}

fn get<'a>(c: &'a Capture, key: &str) -> &'a str {
    c.header.iter().find(|(k, _)| k == key).map(|(_, v)| v.as_str()).unwrap_or("")
}

/// Lo que falta cubrir (vacio = captura completa).
fn missing(c: &Capture) -> Vec<&'static str> {
    let r = &c.rows;
    let mut out = Vec::new();
    if get(c, "mode") != "Normal" {
        out.push("dificultad Regular (mode=Normal)");
    }
    if get(c, "weapon") != "level_weapon_peashot" {
        out.push("Peashooter como arma principal");
    }
    let dash = |air: bool| (1..r.len()).any(|i| r[i].0 && !r[i].5 && r[i - 1].2 != air);
    if !dash(false) {
        out.push("dash en el suelo");
    }
    if !dash(true) {
        out.push("dash en el aire");
    }
    let hits: Vec<usize> = (1..r.len()).filter(|&i| r[i].3 < r[i - 1].3).collect();
    if hits.is_empty() {
        out.push("recibir un golpe");
    }
    let lands_after_hit = hits.iter().any(|&h| {
        let end = (h + 90).min(r.len());
        (h + 1..end).any(|i| r[i].2 && !r[i - 1].2)
    });
    if !lands_after_hit {
        out.push("aterrizar despues de un golpe recibido en el aire o que lance al aire");
    }
    if !r.iter().any(|x| x.4) {
        out.push("un parry");
    }
    out
}

#[test]
fn goopy_movement_capture_covers_ground_movement() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let Ok(entries) = std::fs::read_dir(&dir) else {
        return;
    };
    let mut caps: Vec<Capture> = entries
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| {
            let n = p.file_name().and_then(|s| s.to_str()).unwrap_or("");
            n.starts_with("trace_slime_") && n.ends_with(".csv") && !n.ends_with("_ev.csv")
        })
        .filter_map(|p| load(&p))
        .filter(|c| !get(c, "weapon").is_empty() && !c.rows.iter().any(|x| x.1))
        .collect();
    caps.sort_by(|a, b| a.name.cmp(&b.name));
    if caps.is_empty() {
        std::println!("  captura de movimiento: pendiente (ninguna traza de slime con # weapon= y sin EX)");
        return;
    }
    // Basta con que una captura cubra todo: las demas (cortas, con reinicios) se reproducen igual en el
    // Golden Master y aqui solo se informa lo que no cubren.
    let mut complete = 0;
    let mut report = Vec::new();
    for c in &caps {
        let m = missing(c);
        if m.is_empty() {
            complete += 1;
            std::println!("  captura de movimiento completa: {} ({} filas)", c.name, c.rows.len());
        } else {
            std::println!("  captura parcial: {} (no cubre: {})", c.name, m.join(", "));
            report.push(format!("{}: le falta {}", c.name, m.join(", ")));
        }
    }
    assert!(complete > 0, "ninguna captura de movimiento de Goopy esta completa:\n{}", report.join("\n"));
}

#[test]
fn ex_fire_assist_only_moves_the_fire_frame() {
    // El gancho del replay asistido decide el cuadro del disparo; el final del EX y el retroceso siguen siendo
    // los del port.
    let dt = 1.0 / 60.0;
    let run = |assist_at: Option<usize>| {
        let mut s = fresh_state(42);
        s.enemy_fire_timer = 10.0;
        s.super_meter = 20.0;
        let mut ex = empty_input();
        ex.ex_pressed = true;
        game_update(&mut s, &ex, dt); // pulsacion: el EX empieza en el cuadro siguiente
        let (mut fired_at, mut end_at, x0) = (None, None, s.x);
        for f in 1..60 {
            let v = assist_at.map(|a| f == a);
            crate::player::EX_FIRE_ASSIST.with(|c| c.set(v));
            game_update(&mut s, &empty_input(), dt);
            if fired_at.is_none() && s.ex_fired {
                fired_at = Some(f);
            }
            if end_at.is_none() && f > 1 && s.ex_timer <= 0.0 {
                end_at = Some(f);
            }
        }
        crate::player::EX_FIRE_ASSIST.with(|c| c.set(None));
        (fired_at, end_at, s.x - x0)
    };
    let (free_fire, free_end, free_dx) = run(None);
    let (late_fire, late_end, late_dx) = run(Some(17));
    assert_eq!(free_fire, Some(16), "sin asistencia: _WeaponFireEx a 0.25 s (E+15)");
    assert_eq!(late_fire, Some(17));
    assert_eq!(free_end, late_end, "el fin del EX no depende del evento");
    assert!((free_dx - late_dx).abs() > 3.0, "el retroceso lo sigue calculando el port");
}
