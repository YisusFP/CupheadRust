//! Validaciones de los arreglos contra las cuatro trazas reales de Steam (`trace_train_20261221_*_av.jsonl`).
use super::*;
use std::collections::HashMap;
use std::fs;
use std::path::PathBuf;

const TRACES: [&str; 4] = ["234937", "235144", "235353", "235541"];

fn trace_sfx(id: &str) -> HashMap<String, Vec<i32>> {
    let mut path = PathBuf::from(env!("CARGO_MANIFEST_DIR"));
    path.push(format!("src/tests/traces/trace_train_20261221_{id}_av.jsonl"));
    let text = fs::read_to_string(&path).expect("traza de Steam legible");
    let mut map: HashMap<String, Vec<i32>> = HashMap::new();
    for line in text.lines() {
        let Some(f_pos) = line.find("\"f\":") else { continue };
        let f_rest = &line[f_pos + 4..];
        let f_end = f_rest.find(|c: char| !c.is_ascii_digit()).unwrap_or(f_rest.len());
        let Ok(frame) = f_rest[..f_end].parse::<i32>() else { continue };
        let Some(s_pos) = line.find("\"sfx\":[") else { continue };
        let s_rest = &line[s_pos + 7..];
        let Some(s_end) = s_rest.find(']') else { continue };
        for token in s_rest[..s_end].split(',') {
            let key = token.trim().trim_matches('"');
            if !key.is_empty() {
                map.entry(key.to_string()).or_default().push(frame);
            }
        }
    }
    map
}

#[test]
fn skeleton_hands_lift_before_head_exits_idle_like_steam() {
    // Steam: slap->out = 120..132 f; out->next_up = 168..231 f (las manos salen ya, la cabeza espera su vuelta)
    let mut s = arena(1, DIFF_NORMAL);
    let p = &PROPS[1].skeleton;
    let mut k = skeleton::Skeleton::new(p.hp);
    k.start();
    let (mut slap_f, mut hand_out_f, mut head_out_f, mut next_up_f) = (0i32, 0i32, 0i32, 0i32);
    let mut prev_head = k.clip;
    let mut prev_hand = k.hand_view().0;
    for f in 1..=600 {
        k.step(p, &mut s, DT);
        let hand_clip = k.hand_view().0;
        if slap_f == 0 && k.slap_time() >= 0.0 {
            slap_f = f;
        }
        if hand_out_f == 0 && hand_clip == skeleton::LEAVING && prev_hand != skeleton::LEAVING {
            hand_out_f = f;
            assert!(!k.slapping(), "las manos dejan de lastimar al recibir Out()");
        }
        if head_out_f == 0 && k.clip == skeleton::LEAVING && prev_head != skeleton::LEAVING {
            head_out_f = f;
        }
        if hand_out_f != 0 && next_up_f == 0 && k.clip == skeleton::COMING && prev_head == skeleton::HIDDEN {
            next_up_f = f;
        }
        prev_head = k.clip;
        prev_hand = hand_clip;
    }
    assert!((119..=121).contains(&(hand_out_f - slap_f)), "slap->out={} (slapHoldTime = 120 f)", hand_out_f - slap_f);
    assert!(head_out_f >= hand_out_f, "la cabeza nunca sale antes que las manos");
    let gap = next_up_f - hand_out_f;
    assert!((155..=232).contains(&gap), "out->next_up={gap} fuera de rango");
    for id in TRACES {
        let sfx = trace_sfx(id);
        let ups = &sfx["+level_train_skeleton_up"];
        let slaps = &sfx["+train_skeleton_hand_slap"];
        let outs = &sfx["+train_skeleton_hand_out"];
        for i in 0..outs.len() {
            let hold = outs[i] - slaps[i];
            assert!((118..=135).contains(&hold), "{id} slap->out={hold}");
            let back = ups[i + 1] - outs[i];
            assert!((155..=235).contains(&back), "{id} out->next_up={back}");
        }
    }
}

#[test]
fn engine_door_matches_anim_events_and_steam() {
    let p = &PROPS[1].engine;
    let mut rng = 7;
    let mut fx = fx::Effects::new();
    let mut e = engine::Engine::new(p.hp);
    e.start();
    // Esperar a que la cola se encienda y parrearla en distintos cuadros de `door.anim`
    for _ in 0..80 {
        e.step(p, &mut rng, &mut fx, DT);
    }
    assert!(e.tail_on);
    e.parry_tail(p);
    let (mut open_f, mut first_fire_f, mut shut_f) = (0i32, 0i32, 0i32);
    let mut prev = e.door;
    for f in 1..=500 {
        e.step(p, &mut rng, &mut fx, DT);
        if e.door == engine::OPEN && prev != engine::OPEN && open_f == 0 {
            open_f = f;
        }
        if first_fire_f == 0 && e.fires.active().iter().any(|x| x.kind != 0) {
            first_fire_f = f;
        }
        if open_f != 0 && shut_f == 0 && e.door == engine::CLOSED && prev == engine::CLOSING {
            shut_f = f;
        }
        prev = e.door;
    }
    // `door.anim`: abrir espera 0..10 f + 7.5 f de `fire_opening`
    assert!((7..=19).contains(&open_f), "parry->open={open_f} (antes era 45 f)");
    // `fire_spawn.anim`: SpawnProjectile a 5 f de abrir la puerta
    assert!((4..=7).contains(&(first_fire_f - open_f)), "open->first_fire={}", first_fire_f - open_f);
    // Con vida llena: 360 f + 0..40 f hasta DoorAnimCloseStarted + 5 f de cierre
    let open_span = shut_f - open_f;
    assert!((360..=410).contains(&open_span), "open->shut={open_span}");
    for id in TRACES {
        let sfx = trace_sfx(id);
        let parries = sfx.get("+player_parry").cloned().unwrap_or_default();
        let opens = &sfx["+train_engine_boss_door"];
        for &op in opens {
            if let Some(&pr) = parries.iter().rev().find(|&&x| x < op) {
                if op - pr < 60 {
                    assert!((16..=30).contains(&(op - pr)), "{id} parry->open={}", op - pr);
                }
            }
        }
        if let Some(shuts) = sfx.get("+train_engine_boss_door_shut") {
            for i in 0..shuts.len() {
                let span = shuts[i] - opens[i];
                assert!((300..=410).contains(&span), "{id} open->shut={span}");
            }
        }
    }
}

#[test]
fn engine_attack_sfx_matches_steam_delay() {
    for id in TRACES {
        let sfx = trace_sfx(id);
        let start = sfx["+train_engine_boss_run_start"][0];
        let first_atk = sfx["+train_engine_boss_attack"][0];
        assert!((250..=255).contains(&(first_atk - start)), "{id} start->attack={}", first_atk - start);
    }
}

#[test]
fn eye_squash_dying_pumpkin_fire_fx_ghost_sat_and_since_hit() {
    // 1. Ojo: aplasta a 0.5 y luego a 0.3 antes de volver a 1.0
    let mut cart = cart::Cart::new();
    cart.x = -5000.0;
    let mut eye = specter::Eye::new(specter::EYE_B, 4.0, 0.5, 50.0, 3.5);
    let (mut saw_half, mut saw_third) = (false, false);
    for _ in 0..100 {
        eye.step(&cart, DT);
        saw_half |= (eye.squash() - 0.5).abs() < 0.01;
        saw_third |= (eye.squash() - 0.3).abs() < 0.01;
    }
    assert!(saw_half && saw_third, "saw_half={saw_half} saw_third={saw_third}");

    // 2. Calabaza muerta: deja de avanzar en X pero sigue subiendo
    let mut rng = 5;
    let mut fx = fx::Effects::new();
    let mut pk = pumpkins::Pumpkins::new(&mut rng);
    pk.step(&PROPS[1].pumpkins, true, true, &mut cart, &mut fx, 6.0);
    pk.kill(0);
    let (x0, y0) = (pk.list[0].x, pk.list[0].y);
    pk.step(&PROPS[1].pumpkins, false, true, &mut cart, &mut fx, DT);
    assert_eq!(pk.list[0].x, x0, "calabaza muerta no debe moverse en X");
    assert!(pk.list[0].y > y0, "calabaza muerta debe seguir subiendo");

    // 3. Fuego al tocar al jugador emite FireDie
    let mut s = arena(1, DIFF_NORMAL);
    {
        let g = game(&mut s);
        g.stage = ENGINE;
        g.engine.start();
        g.engine.fires.add(Proj { kind: 1, x: 0.0, y: 0.0, r: engine::FIRE_R, ttl: 5.0, ..Proj::default() });
    }
    assert!(hits_player(&mut s, 0.0, 0.0, 20.0, 40.0));
    assert!(game_ref(&s).fx.list.iter().any(|f| f.kind == FxKind::FireDie));

    // 4. Fantasma girado 90 grados (horizontal): la esquina vertical vieja no lo toca
    let mut s = arena(1, DIFF_NORMAL);
    {
        let g = game(&mut s);
        g.stage = GHOULS;
        let mut gh = cannons::Ghost::default();
        (gh.alive, gh.clip, gh.hp, gh.x, gh.y, gh.heading) = (true, cannons::HUNTING, 5.0, 0.0, 0.0, 0.0);
        g.cannons.ghosts.add(gh);
    }
    assert!(!hits_player(&mut s, 0.0, 58.0, 10.0, 10.0), "fantasma horizontal no cubre y=58");

    // 5. `since_hit` no se reinicia cuando la cabeza del esqueleto esta oculta
    let mut s = arena(1, DIFF_NORMAL);
    {
        let g = game(&mut s);
        g.stage = SKELETON;
        g.since_hit = 5.0;
    }
    apply_damage(&mut s, 1.0);
    assert!(game_ref(&s).since_hit >= 5.0);

    // 6. BombDust guarda FX_FLIP_X cuando la bomba gira a la izquierda
    let mut s = arena(1, DIFF_NORMAL);
    {
        let g = game(&mut s);
        g.stage = ENGINE;
        g.engine.start();
        let mut dr = engine::Drop::default();
        (dr.alive, dr.dir, dr.x, dr.y, dr.t) = (true, 0, 100.0, -250.0, 0.5);
        g.engine.drops.add(dr);
    }
    update(&mut s, DT);
    let dust = game_ref(&s).fx.list.iter().find(|f| f.kind == FxKind::BombDust).expect("BombDust");
    assert_eq!(dust.flags & fx::FX_FLIP_X, fx::FX_FLIP_X);
}
