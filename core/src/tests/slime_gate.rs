// Goopy Le Grande: casos reproducibles contra las trazas de Steam (CSV de tools/GoldenMasterMod).
// El replay Golden Master no sirve para el jefe (check_boss=0 y el RNG de Unity no se reproduce), asi
// que cada caso aisla al jefe en Rust y compara duraciones medidas en la columna b_box de las trazas.
// b_box = collider del DamageReceiver enemigo mas grande; "off" = collider o DamageReceiver apagado.
use super::*;
use crate::levels::slime::*;
use core::mem::MaybeUninit;

const DT: f32 = 0.016_666_67;
// Trazas viejas (sin _ev.csv, en traces/legacy/): el replay del jugador no las puede validar despues de un EX,
// pero su columna b_box sigue siendo evidencia de Steam para el jefe.
const TRACES: [&str; 4] = ["002618", "002757", "122534", "122645"];

/// (b_box (x, y, r) o None si "off", pausa) por fila.
pub(super) fn steam_rows(id: &str) -> Vec<(Option<(f32, f32, f32)>, bool)> {
    let path = format!("{}/src/tests/traces/legacy/trace_slime_20261130_{id}.csv", env!("CARGO_MANIFEST_DIR"));
    let csv = std::fs::read_to_string(&path).unwrap_or_else(|e| panic!("no pude leer {path}: {e}"));
    let mut out = Vec::new();
    for line in csv.lines().filter(|l| !l.starts_with('#') && !l.starts_with("frame")) {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 22 || c[21].split(';').count() < 3 && c[21] != "off" {
            continue; // fila cortada
        }
        let b = (c[21] != "off").then(|| {
            let v: Vec<f32> = c[21].split(';').map(|x| x.parse().unwrap()).collect();
            ((v[0] * 10.0).round() / 10.0, (v[1] * 10.0).round() / 10.0, (v[2] * 10.0).round() / 10.0)
        });
        out.push((b, c[18] == "1"));
    }
    out
}

/// Largo de cada racha de filas consecutivas que cumplen `f`, junto con la fila que la sigue.
pub(super) fn runs<F: Fn(&(Option<(f32, f32, f32)>, bool)) -> bool>(
    rows: &[(Option<(f32, f32, f32)>, bool)],
    f: F,
) -> Vec<(usize, Option<(f32, f32, f32)>)> {
    let mut out = Vec::new();
    let mut n = 0;
    for (i, r) in rows.iter().enumerate() {
        if f(r) {
            n += 1;
        } else if n > 0 {
            out.push((n, rows[i].0));
            n = 0;
        }
    }
    out
}

pub(super) fn steam_all<F: Fn(&[(Option<(f32, f32, f32)>, bool)]) -> Vec<usize>>(f: F) -> Vec<usize> {
    TRACES.iter().flat_map(|t| f(&steam_rows(t))).collect()
}

pub(super) fn slime() -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 7);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s
}

/// Slime a punto de aterrizar en (x, suelo) mirando a la izquierda; el jugador queda fijo en `px`.
/// Como en jump_cr, el ultimo paso del vuelo ya lo dejo bajo el suelo: el primer cuadro (indice 0) es el
/// SetPosition(onGroundY) + Land, el primero con el collider en el suelo (como cuentan las trazas).
fn landing(big: bool, x: f32, jumps_left: i32) -> GameState {
    let mut s = slime();
    if big {
        s.slime.mode = MODE_BIG;
        s.slime.first_punch = true;
    }
    s.slime.sub = SUB_AIR;
    s.slime.in_air = true;
    s.slime.vy = -600.0;
    s.slime.gravity = 6500.0;
    s.slime.anim = if big { A_BIG_AIR_DOWN } else { A_SMALL_AIR_DOWN };
    s.enemy.x = x;
    s.enemy.y = SLIME_BOSS_Y - 5.0;
    s.slime.facing = -1;
    s.slime.move_dir = -1;
    s.slime.jumps_left = jumps_left;
    s
}

pub(super) fn step(s: &mut GameState, px: f32) {
    game_update(s, &empty_input(), DT);
    s.x = px;
    s.hp = 3;
    s.invuln_timer = 99.0;
}

/// Sondeo del circulo del cuerpo: un disparo de radio 1 en su centro (None si el collider esta apagado).
fn body_on(s: &GameState) -> bool {
    let (cx, cy, _) = hurtbox_circle(s);
    circle_hits(s, cx, cy, 1.0)
}

/// Linea de tiempo de un punetazo chico con giro desde el aterrizaje: (anim, cuerpo activo) por cuadro.
fn small_turn_punch() -> Vec<(u8, bool)> {
    let mut s = landing(false, -454.0, 1);
    let mut out = Vec::new();
    for _ in 0..200 {
        step(&mut s, -246.0);
        out.push((s.slime.anim, body_on(&s)));
        if s.slime.sub == SUB_SQUISH {
            break;
        }
    }
    out
}

fn span(tl: &[(u8, bool)], id: u8) -> (usize, usize) {
    let first = tl.iter().position(|e| e.0 == id).unwrap_or(usize::MAX);
    (first, tl.iter().filter(|e| e.0 == id).count())
}

#[test]
fn slime_gate_small_turn_punch_body_collider_off() {
    // Steam: el circulo se apaga 22-23 cuadros en cada Punch_Start_Turn (122534 498-519, 1077-1099 ...).
    let steam = steam_all(|r| {
        runs(r, |e| e.0.is_none() && !e.1)
            .into_iter()
            .zip(r.windows(2).filter(|w| w[0].0.is_some() && w[1].0.is_none()).map(|w| w[0].0))
            .filter(|(_, before)| before.is_some_and(|b| b.2 == 130.0))
            .map(|((n, _), _)| n)
            .collect()
    });
    assert!(steam.len() >= 7 && steam.iter().all(|&n| (22..=23).contains(&n)), "steam {steam:?}");
    // 122534: giro desde 483, cuerpo apagado 498-519 y de vuelta en 520 con la fila de Pre_Hold
    // (-564,-227,r120), que da el golpe de 521 (hp 3 -> 2).
    let r = steam_rows("122534");
    assert!((498..=519).all(|f| r[f].0.is_none()) && r[497].0.is_some());
    assert_eq!(r[520].0, Some((-564.0, -227.0, 120.0)));
    let tl = small_turn_punch();
    let (start, _) = span(&tl, A_SMALL_PUNCH_START_TURN);
    // mismo desfase que Steam: 483 + 15 = 498 apagado, 483 + 37 = 520 de vuelta (Pre_Hold)
    let back = (start..tl.len()).find(|&i| tl[i].0 == A_SMALL_PUNCH_PRE).unwrap();
    assert!(
        tl[back].1 && (37..=38).contains(&(back - start)),
        "cuerpo de vuelta {} cuadros tras el giro",
        back - start
    );
    let off: Vec<usize> = (0..tl.len()).filter(|&i| tl[i].0 == A_SMALL_PUNCH_START_TURN && !tl[i].1).collect();
    assert!((22..=23).contains(&off.len()), "port: {} cuadros sin cuerpo", off.len());
    assert_eq!(off[0] - start, 15, "m_Enabled 0 @0.25 del clip de giro");
}

#[test]
fn slime_gate_small_punch_phases_match_steam() {
    // Steam (b_box): suelo -> giro 23, Pre_Hold (r120) 40-41, Punch_Hold (r170) 26, Punch_End visible.
    let land = steam_all(|r| {
        runs(r, |e| e.0.is_some_and(|b| b.2 == 80.0 && b.1 == -172.0))
            .iter()
            .filter(|x| x.1.is_some_and(|b| b.2 > 80.0 && b.2 < 90.0))
            .map(|x| x.0)
            .collect()
    });
    let pre =
        steam_all(|r| runs(r, |e| e.0.is_some_and(|b| b.2 == 120.0 && b.1 == -227.0)).iter().map(|x| x.0).collect());
    let hold = steam_all(|r| runs(r, |e| e.0.is_some_and(|b| b.2 == 170.0)).iter().map(|x| x.0).collect());
    assert!(
        land.iter().all(|&n| n == 23) && pre.iter().all(|&n| (40..=41).contains(&n)) && hold.iter().all(|&n| n == 26)
    );
    let tl = small_turn_punch();
    let (turn, _) = span(&tl, A_SMALL_PUNCH_START_TURN);
    let (pre_at, pre_n) = span(&tl, A_SMALL_PUNCH_PRE);
    assert_eq!(turn, 23, "aterrizaje (indice 0) -> Punch_Start_Turn");
    assert!((37..=38).contains(&(pre_at - turn)), "Punch_Start_Turn dura 0.625 s (exitTime 1)");
    assert!((40..=41).contains(&pre_n), "Pre_Hold {pre_n}");
    assert_eq!(span(&tl, A_SMALL_PUNCH_HOLD).1, 26);
    assert!((12..=13).contains(&span(&tl, A_SMALL_PUNCH_END).1), "Punch_End se reproduce completo");
}

fn ground_runs(big: bool) -> Vec<usize> {
    let mut s = landing(big, 0.0, 99);
    s.slime.pattern_len = parse_pattern("LJ", &mut s.slime.pattern, &mut s.slime.pattern_delay);
    s.slime.ground_delay = if big { 0.3 } else { 0.2 };
    let (mut out, mut n) = (Vec::new(), 0);
    for _ in 0..500 {
        step(&mut s, -600.0);
        s.slime.jumps_left = 99;
        // Steam cuenta el collider exactamente en el suelo (b_box y -172 / -117): el cuadro del ultimo paso,
        // con el cuerpo aun bajo el suelo, no es suelo.
        if (s.enemy.y - SLIME_BOSS_Y).abs() < 0.001 {
            n += 1;
        } else if n > 0 {
            out.push(n);
            n = 0;
        }
    }
    out
}

#[test]
fn slime_gate_jump_ground_time_matches_steam() {
    // Steam: 34 cuadros en el suelo por salto chico (groundDelay 0.2) y 37-38 el grande (0.3).
    let small =
        steam_all(|r| runs(r, |e| e.0.is_some_and(|b| b.2 == 80.0 && b.1 == -172.0)).iter().map(|x| x.0).collect());
    let big =
        steam_all(|r| runs(r, |e| e.0.is_some_and(|b| b.2 == 80.0 && b.1 == -117.0)).iter().map(|x| x.0).collect());
    let mode = |v: &[usize]| (0..100).max_by_key(|k| v.iter().filter(|&&x| x == *k).count()).unwrap();
    assert_eq!(mode(&small), 34);
    assert!((37..=38).contains(&mode(&big)));
    assert!(ground_runs(false).iter().all(|&n| n == 34), "chico {:?}", ground_runs(false));
    assert!(ground_runs(true).iter().all(|&n| (37..=38).contains(&n)), "grande {:?}", ground_runs(true));
}

#[test]
fn slime_gate_opening_first_jump_after_level_started() {
    // Steam (Level.Started = cuadro 0): Intro_Loop en el cuadro 0, Jump_Squish_Start a los 6-9 y despegue a
    // los 40-42 (sin el token D.5). En el port Level.Started es el paso a INTRO_STATE_SPAWN.
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 7);
    let mut s = unsafe { s.assume_init() };
    let (mut started, mut squish, mut air) = (None, None, None);
    for f in 0..600 {
        game_update(&mut s, &empty_input(), DT);
        if started.is_none() && s.intro_state != INTRO_STATE_BATTLE {
            started = Some(f);
            assert_eq!(s.slime.anim, A_SMALL_IDLE, "en Level.Started ya esta en Intro_Loop");
        }
        if squish.is_none() && s.slime.sub == SUB_SQUISH {
            squish = Some(f);
        }
        if air.is_none() && s.slime.in_air {
            air = Some(f);
            break;
        }
    }
    let (st, sq, ai) = (started.unwrap(), squish.unwrap(), air.unwrap());
    assert!((6..=10).contains(&(sq - st)), "Jump_Squish_Start {} cuadros despues", sq - st);
    assert!((40..=44).contains(&(ai - st)), "despegue {} cuadros despues", ai - st);
}

#[test]
fn slime_gate_big_dying_still_takes_damage() {
    // Steam 122534: boss_hp 371.3 -> 267.3 entre Death_Ground (2544) y la caida de la lapida (2788).
    let mut s = slime();
    s.slime.mode = MODE_BIG;
    s.enemy.hp = 371.0;
    body::begin_big_death(&mut s.slime);
    assert!(vulnerable(&s), "el DamageReceiver del BigSlime sigue activo hasta Explode()");
}

#[test]
fn slime_gate_big_blink_turn_plays_full_clip() {
    // Steam 002618: aterriza en 1622, Punch_Blink_Start_Turn desde 1635 y Pre_Hold en 1710 (clip de 1.25 s),
    // BigPunchAudio en 1700 (evento @1.0833) y ningun BlinkAudio. Sin el evento PunchTurn el golpe sale de espaldas.
    let mut s = landing(true, -348.7, 99);
    s.slime.first_punch = false;
    s.slime.jumps_before_punch = 1;
    s.slime.punch_blink = true;
    s.slime.facing = 1; // jugador a la izquierda -> giro
    let (mut f_turn, mut f_pre, mut blinks, mut f_audio) = (None, None, 0, None);
    for f in 0..200 {
        s.slime.sfx_flags = 0;
        step(&mut s, -600.0);
        if s.slime.sfx_flags & SLIME_SFX_BLINK != 0 {
            blinks += 1;
        }
        if f_audio.is_none() && s.slime.sfx_flags & SLIME_SFX_PUNCH != 0 {
            f_audio = Some(f);
        }
        if f_turn.is_none() && s.slime.anim == A_BIG_PUNCH_BLINK_TURN {
            f_turn = Some(f);
        }
        assert_ne!(s.slime.anim, A_BIG_PUNCH_BLINK, "el giro no cambia al clip sin giro");
        if s.slime.anim == A_BIG_PUNCH_PRE {
            f_pre = Some(f);
            break;
        }
    }
    assert_eq!(s.slime.facing, s.slime.punch_dir, "PunchTurn voltea al grande hacia el jugador");
    let (t, p) = (f_turn.unwrap(), f_pre.unwrap());
    assert_eq!(t, 13, "aterrizaje (indice 0) -> Punch_Blink_Start_Turn");
    assert!((74..=76).contains(&(p - t)), "Punch_Blink_Start_Turn {} cuadros", p - t);
    assert!(blinks == 0 && f_audio.is_some_and(|a| (64..=66).contains(&(a - t))));
}

#[test]
fn slime_gate_big_punch_start_turn_flips_facing_toward_player() {
    // Tras el primer golpe, BigSlime usa Punch_Start_Turn (sin parpadeo) donde PunchTurn
    // coincide con el final del clip (t1 == turn_event == 0.2917 s): debe voltear hacia el jugador.
    let mut s = landing(true, 100.0, 101);
    s.slime.first_punch = true;
    s.slime.jumps_left = 1;
    s.slime.punch_blink = false;
    s.slime.facing = 1; // mirando a la derecha, jugador a la izquierda
    let mut reached_hold = false;
    for _ in 0..120 {
        step(&mut s, -300.0);
        if s.slime.anim == A_BIG_PUNCH_HOLD {
            reached_hold = true;
            break;
        }
    }
    assert!(reached_hold);
    assert_eq!(s.slime.punch_dir, -1);
    assert_eq!(s.slime.facing, -1, "BigSlime debe voltear hacia el jugador antes de Pre_Hold/Hold");
    let (cx, _, r) = hurtbox_circle(&s);
    assert!((cx - (s.enemy.x - 550.0)).abs() < 1.0 && (r - 110.0).abs() < 0.1);
}
