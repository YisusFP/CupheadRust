// Goopy Le Grande: casos de la lapida contra las trazas de Steam (columna b_box).
// Extraido de tests/slime_gate.rs (sin cambios); las ayudas comunes viven alla.
use super::slime_gate::{runs, slime, steam_all, step};
use super::*;
use crate::levels::slime::*;

/// Lapida desde el inicio de la caida con el jugador fijo en `px`: (vulnerable, toca, x) por cuadro.
fn tomb_run(px: f32, frames: usize) -> (GameState, Vec<(bool, bool, f32, u8, f32)>) {
    let mut s = slime();
    s.slime.mode = MODE_BIG;
    s.enemy.x = 56.7;
    s.enemy.y = SLIME_BOSS_Y;
    s.enemy.hp = 300.0;
    let mut sl = s.slime;
    tombstone::start_intro(&mut s, &mut sl);
    s.slime = sl;
    let mut out = Vec::new();
    for _ in 0..frames {
        step(&mut s, px);
        let touch = contact_hits_player(&s, s.enemy.x, SLIME_BOSS_Y + 60.0, 25.0, 52.5);
        out.push((vulnerable(&s), touch, s.enemy.x, s.slime.sub, s.slime.tomb_smash_timer));
    }
    (s, out)
}

#[test]
fn slime_gate_tomb_smash_receiver_and_damage_windows() {
    // Steam: DamageReceiver apagado 22-23 cuadros por golpe (DisableDamageReceiver @0.125 .. @0.5) y el golpe
    // hiere (002618: hp 2 -> 1 en 2975, 3 cuadros despues de que se apaga en 2972).
    let steam = steam_all(|r| {
        runs(r, |e| e.0.is_none() && !e.1).iter().filter(|x| x.1.is_some_and(|b| b.2 == 100.0)).map(|x| x.0).collect()
    });
    assert!(steam.len() >= 10 && steam.iter().all(|&n| (22..=23).contains(&n)), "steam {steam:?}");
    let (_, tl) = tomb_run(-300.0, 700);
    let smash: Vec<usize> = (1..tl.len()).filter(|&i| tl[i].4 > 0.0 && tl[i - 1].4 == 0.0).collect();
    assert!(!smash.is_empty(), "la lapida no golpeo");
    for &i in &smash {
        let w = &tl[i..i + 45];
        let off = w.iter().filter(|e| !e.0).count();
        let hurt = w.iter().filter(|e| e.1).count();
        assert!((22..=23).contains(&off), "receptor apagado {off} cuadros");
        assert!((17..=18).contains(&hurt), "ventana de dano {hurt} cuadros (0.1667..0.4583)");
    }
}

#[test]
fn slime_gate_tomb_waits_for_its_animator() {
    // Steam 122534: quieta 124 cuadros tras aterrizar (Land 1.9167 s + Move_Start), 18 en cada giro, y 84 desde
    // el centrado hasta volver a moverse (32 de Smash_Start + Pre_Hold, 52 de Smash + Move_Start: 3058-3141).
    let (_, tl) = tomb_run(-300.0, 900);
    let mut still = Vec::new();
    let mut n = 0;
    for w in tl.windows(2) {
        if (w[1].2 - w[0].2).abs() < 1.0e-3 {
            n += 1;
        } else if n > 0 {
            still.push(n + 1);
            n = 0;
        }
    }
    assert!((121..=125).contains(&(still[0] - 12)), "tras aterrizar {:?}", still);
    assert!(still.iter().any(|&k| (17..=18).contains(&k)), "giro {:?}", still);
    assert!(still.iter().any(|&k| (83..=85).contains(&k)), "golpe {:?}", still);
    // La pasada final sale tras el giro y se desliza (no se teletransporta sobre el jugador).
    let max_step = tl.windows(2).filter(|w| w[1].3 == TOMB_CENTER).map(|w| (w[1].2 - w[0].2).abs()).fold(0.0, f32::max);
    assert!(max_step < 30.0, "salto de {max_step} px en la pasada de centrado");
}

#[test]
fn slime_gate_big_body_touches_until_explode() {
    // Steam 002618/002757/122534: al soltar la lapida siguen los colliders del BigSlime (r 80 y 160) hasta
    // crush_slime_cr -> Explode() (lapida en y <= 70).
    let (_, tl) = tomb_run(-300.0, 12);
    assert!(tl[0].1, "el BigSlime aplastado aun toca en el primer cuadro de la caida");
    assert!(!tl[11].1, "tras Explode() solo queda la lapida, que no dana fuera del golpe");
}

#[test]
fn slime_gate_knockout_during_smash_stops_the_clip() {
    // OnBossDeath: StopAllCoroutines + Death. Sin limpiar tomb_smash_timer el clip Smash queda congelado
    // (anim_cols y render_slime.cpp lo priorizan sobre Death) porque update() ya no avanza.
    let (_, tl) = tomb_run(-300.0, 700);
    let i = (1..tl.len()).find(|&i| tl[i].4 > 0.0 && tl[i - 1].4 == 0.0).expect("golpe");
    let (mut s2, _) = tomb_run(-300.0, i + 5);
    on_knockout(&mut s2);
    assert_eq!(s2.slime.anim, A_TOMB_DEATH);
    assert_eq!(s2.slime.tomb_smash_timer, 0.0);
}
