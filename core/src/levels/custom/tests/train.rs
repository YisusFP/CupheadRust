//! El vagon de punta a punta con el motor real del jugador: valvulas, fantasmas y corazon.
use super::engine::{engine_frame, pad};
use super::minions::bullet;
use super::*;
use crate::combat::apply_player_hit;

/// Lo que paso en la pelea.
#[derive(Debug, Default, PartialEq)]
struct Log {
    valves: u32,
    ghosts_shot: u32,
    skulls: u32,
    tail: u32,
    heart: u32,
    blocked: u32,
    pit: u32,
    hits: u32,
}

fn start() -> std::boxed::Box<GameState> {
    let mut s = test_state(11);
    init(&mut s, &TRAIN_SPEC);
    (s.hp, s.invuln_timer) = (100, 0.0);
    s
}

/// Un cuadro completo: motor, golpes al jugador y parry, como `combat` con un nivel cableado. True si hubo parry.
fn play(s: &mut GameState, inp: &InputState, log: &mut Log) -> bool {
    let hp = s.hp;
    engine_frame(s, inp);
    log.pit += (s.hp < hp) as u32;
    s.invuln_timer = (s.invuln_timer - DT).max(0.0);
    let (cy, hw, hh) = player_hurtbox(s.y, s.grounded, s.ducking, s.dash_timer > 0.0);
    let x = s.x;
    if try_parry(s, cy) {
        return true;
    }
    if s.invuln_timer <= 0.0 && hits_player(s, x, cy, hw, hh) {
        apply_player_hit(s, 0);
        log.hits += 1;
    }
    false
}

/// Donde esta el interruptor `i` si se puede usar ahora.
fn ready(s: &GameState, i: usize) -> Option<(f32, f32)> {
    game_ref(s).switch_poses().find(|p| p.0 == i && p.3).map(|(_, x, y, _)| (x, y))
}

/// Jugador guionado: se pone bajo el interruptor `goal`, salta y hace parry al alcanzarlo; en el aire vuelve al vagon.
fn pilot(s: &GameState, goal: Option<(f32, f32)>) -> InputState {
    let cart = game_ref(s).plats[0].x;
    let to = goal.map_or(cart, |g| if s.grounded { g.0.clamp(cart - 120.0, cart + 120.0) } else { g.0 });
    let to = if !s.grounded && (s.y_norm > 0.0 || !s.parry_ready) { cart } else { to };
    let dir = if (to - s.x).abs() < 9.0 { 0 } else { (to - s.x).signum() as i8 };
    let Some((gx, gy)) = goal else { return pad(dir, 0, false, false) };
    let close = (gx - s.x).abs() < 60.0;
    let reach = close && (gy - (s.y + 57.0)).abs() < 60.0;
    pad(dir, 0, if s.grounded { close } else { s.parry_ready && reach }, !s.grounded)
}

#[test]
fn a_valve_drives_the_cart_with_the_player_on_it() {
    let mut s = start();
    let mut log = Log::default();
    assert_eq!((s.x, game_ref(&s).rider.ride), (-320.0, 0));
    // parry a la valvula derecha
    let mut f = 0;
    loop {
        let inp = pilot(&s, ready(&s, 1));
        if play(&mut s, &inp, &mut log) {
            break;
        }
        f += 1;
        assert!(f < 120, "no llego a la valvula: x={} y={}", s.x, s.y);
    }
    assert!(game_ref(&s).plats[0].moving() && s.parries_count == 1);
    assert!(ready(&s, 1).is_none() && ready(&s, 0).is_some());
    // cae de vuelta sobre el vagon en marcha y llega con el al otro lado
    for _ in 0..130 {
        let inp = pilot(&s, None);
        play(&mut s, &inp, &mut log);
    }
    let g = game_ref(&s);
    assert_eq!((g.plats[0].x, g.rider.ride, s.grounded, log.pit), (200.0, 0, true, 0));
    assert!((s.x - 200.0).abs() < 20.0);
}

/// Pelea entera. El jugador va y viene con las valvulas, dispara cada 8 cuadros y abre el corazon con la cola.
fn train_fight() -> (u64, Log) {
    let mut s = start();
    let (mut h, mut log) = (0xcbf2_9ce4_8422_2325u64, Log::default());
    for f in 0..12_000 {
        let phase = game_ref(&s).life.phase;
        let at_end = game_ref(&s).plats[0].x > 150.0;
        let goal = match (phase, at_end) {
            (0, _) if (f / 400) % 2 == 1 => ready(&s, 0),
            (0, _) | (_, false) => ready(&s, 1),
            (_, true) => ready(&s, 2), // la cola del jefe
        };
        let before = game_ref(&s).cooldown;
        let inp = pilot(&s, goal);
        if play(&mut s, &inp, &mut log) {
            let cd = game_ref(&s).cooldown;
            log.valves += (cd[0] > before[0] || cd[1] > before[1]) as u32;
            log.tail += (cd[2] > before[2]) as u32;
        }
        if f % 8 == 0 {
            // al esbirro mas viejo si hay (los fantasmas, solo cuando ya persiguieron 2 s) y si no, a la cabeza del jefe
            let foe = game_ref(&s).live_minions().find(|(_, m, _)| m.t > 2.0).map(|(_, m, _)| (m.x, m.y, m.tag));
            let (bx, by) = boss_pos(&s);
            let hp = game_ref(&s).life.hp;
            let alive = game_ref(&s).live_minions().count();
            let (x, y, tag) = foe.unwrap_or((bx, by + 60.0, 9));
            let hit = bullet(&mut s, x, y, 2.0);
            let died = game_ref(&s).live_minions().count() < alive;
            match tag {
                0 => {
                    assert!(hit && game_ref(&s).life.hp == hp, "un fantasma no le quita vida al jefe");
                    log.ghosts_shot += died as u32;
                }
                1 => {
                    assert_eq!(game_ref(&s).life.hp, hp - 2.0, "el craneo si");
                    log.skulls += died as u32;
                }
                _ if phase == 1 && hit => log.heart += 1,
                _ => log.blocked += (phase == 1 && !hit) as u32,
            }
        }
        for v in [s.x.to_bits(), s.y.to_bits(), s.hp as u32, game_ref(&s).cooldown[2].to_bits()] {
            h = (h ^ v as u64).wrapping_mul(0x0100_0000_01b3);
        }
        for (_, m, _) in game_ref(&s).live_minions() {
            h = (h ^ m.x.to_bits() as u64).wrapping_mul(0x0100_0000_01b3);
        }
        h ^= digest(&s);
        if game_ref(&s).life.ko_finished() {
            break;
        }
    }
    let hp = game_ref(&s).life.hp;
    assert!(s.level_won && s.hp > 0, "vida del jefe {hp}, jugador {} {log:?}", s.hp);
    assert_eq!(game_ref(&s).live_minions().count(), 0);
    (h, log)
}

#[test]
fn the_whole_ride_uses_valves_ghosts_tail_and_heart_and_is_deterministic() {
    let (h, log) = train_fight();
    assert!(log.valves >= 3 && log.ghosts_shot > 0 && log.skulls > 0, "{log:?}");
    assert!(log.tail >= 2 && log.heart > 0 && log.blocked > 0, "el corazon solo recibe tras la cola: {log:?}");
    assert_eq!((h, log), train_fight());
}
