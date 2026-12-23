//! Enemigos: vida, cajas, cadencias y rango pacifista.
use super::super::enemies::{self, data::*};
use super::*;

fn hit(s: &mut GameState, x: f32, y: f32, dmg: f32) {
    assert!(enemies::circle_hits(s, x, y, 5.0) && enemies::target_damageable(s), "nada en {x},{y}");
    enemies::apply_damage(s, dmg);
}

fn pacifist(s: &GameState) -> bool {
    super::super::is_pacifist(s)
}

/// Media vuelta de la campana: 36 o 37 filas a partes iguales, 275 px de recorrido.
#[test]
fn circus_bell_half_period() {
    let mut s = start(7);
    let (mut turns, mut up) = (Vec::new(), game_ref(&s).en.bells[0].m.going_up);
    let (mut lo, mut hi) = (f32::MAX, f32::MIN);
    for f in 0..400 {
        tick(&mut s);
        let m = game_ref(&s).en.bells[0].m;
        (lo, hi) = (lo.min(m.y), hi.max(m.y));
        if m.going_up != up {
            turns.push(f);
            up = m.going_up;
        }
    }
    assert!(turns.windows(2).all(|w| (36..=37).contains(&(w[1] - w[0]))), "{turns:?}");
    assert!(turns.windows(3).all(|w| w[2] - w[0] == 73), "{turns:?}");
    assert!(near(lo, 30.0, 0.01) && near(hi, 305.0, 0.01), "{lo} {hi}");
}

/// Bell.OnParry: rebote sin carta ni conteo, y 0.4 s apagada.
#[test]
fn circus_bell_parry_gives_no_card() {
    let mut s = start(7);
    let b = game_ref(&s).en.bells[0].m;
    (s.x, s.y, s.grounded) = (b.x, b.y - 50.0, false);
    s.parry_timer = 0.1;
    s.parry_ready = true;
    s.super_meter = 1.5;
    let n = s.parries_count;
    if !crate::levels::common::can_parry(&s) {
        s.parry_timer = 0.2;
    }
    let cy = b.y;
    assert!(enemies::try_parry(&mut s, cy));
    assert_eq!((s.super_meter, s.parries_count), (1.5, n));
    assert!(!game_ref(&s).en.bells[0].col_on());
    assert!(!enemies::try_parry(&mut s, cy));
}

/// Al morir el corredor su bola sale a 705 px/s en la direccion que llevaba y sigue haciendo dano.
#[test]
fn circus_runner_releases_ball() {
    let mut s = start(7);
    camera_to(&mut s, RUNNERS[0].x, 700.0);
    let r = game_ref(&s).en.runners[0];
    assert!(r.col_on);
    hit(&mut s, r.m.x, r.m.y + 40.0, RUNNER_HP);
    let r = game_ref(&s).en.runners[0];
    assert!(r.hp <= 0.0 && r.body().is_none() && !pacifist(&s));
    let x0 = r.ball().unwrap().0;
    tick_at(&mut s, RUNNERS[0].x, 700.0);
    let b = game_ref(&s).en.runners[0].ball().unwrap();
    assert!(near((b.0 - x0).abs(), 705.0 * DT, 0.01), "{} {x0}", b.0);
    assert!(enemies::hits_player(&mut s, b.0, b.1, 25.0, 50.0));
}

/// El globo revienta 0.9167 s despues del golpe y suelta ocho balas.
#[test]
fn circus_balloon_bursts_into_eight() {
    let mut s = start(7);
    let at = (1000.0, 700.0);
    camera_to(&mut s, at.0, at.1);
    for _ in 0..200 {
        if game_ref(&s).en.balloons.iter().any(|b| b.active) {
            break;
        }
        tick_at(&mut s, at.0, at.1);
    }
    // startTrigger esta en x = 2926: si no ha pasado, cruzarlo
    if !game_ref(&s).en.balloons.iter().any(|b| b.active) {
        camera_to(&mut s, 2926.0, 500.0);
    }
    let c = game_ref(&s).en.balloons.iter().find(|b| b.active).expect("sin globo").circle();
    let shots = |s: &GameState| {
        let q = &game_ref(s).en.shots;
        q.iter().filter(|q| q.active() && q.kind == enemies::shots::K_BALLOON).count()
    };
    hit(&mut s, c.0, c.1, 4.0);
    assert!(!pacifist(&s));
    for f in 1..=55 {
        assert_eq!(shots(&s), 0, "f={f}");
        tick_at(&mut s, 2926.0, 500.0);
    }
    assert_eq!(shots(&s), 8);
}

/// Steam: 17 balas de Peashooter (4 de dano) tumban el canon, que se va hacia arriba sin quitar el pacifista.
#[test]
fn circus_cannon_dies_without_losing_pacifist() {
    let mut s = start(7);
    camera_to(&mut s, 14600.0, 700.0);
    let p = game_ref(&s).en.cannon.pos();
    for k in 1..=17 {
        assert!(!game_ref(&s).en.cannon.dead(), "{k}");
        hit(&mut s, p.0, p.1, 4.0);
    }
    assert!(game_ref(&s).en.cannon.dead() && pacifist(&s));
    for _ in 0..200 {
        tick_at(&mut s, 14600.0, 700.0);
    }
    assert!(game_ref(&s).en.cannon.y >= 1220.0);
}

/// Al caer un muneco del mastil, los de arriba bajan un puesto (166.29 px) en 20 pasos de 500 px/s.
#[test]
fn circus_pole_bots_slide_down() {
    let mut s = start(7);
    let at = (POLES[0].0 - 600.0, 800.0);
    camera_to(&mut s, at.0, at.1);
    let b = game_ref(&s).en.bots[0];
    assert!(near(b[4].y - b[3].y, 166.285, 0.01));
    hit(&mut s, b[2].x + 5.0, b[2].y, POLE_HP);
    assert!(!pacifist(&s));
    let mut moving = 0;
    for _ in 0..40 {
        let y = game_ref(&s).en.bots[0][3].y;
        tick_at(&mut s, at.0, at.1);
        moving += (game_ref(&s).en.bots[0][3].y != y) as u32;
    }
    let n = game_ref(&s).en.bots[0];
    assert_eq!(moving, 20);
    assert!(near(n[3].y, b[3].y - 20.0 * 500.0 * DT, 0.02), "{} {}", n[3].y, b[3].y);
    assert_eq!(n[1].y, b[1].y);
}

/// Caja animada del pretzel: arriba del todo a los 14/24 s, casi en la plataforma en 23/24 s.
#[test]
fn circus_pretzel_box_follows_clip() {
    let s = start(7);
    let m = &game_ref(&s).movers;
    let (_, y) = enemies::pretzel_pos(0, m);
    let at = |t: f32| enemies::pretzel_box(0, m, t);
    let (top, low) = (at(14.0 / 24.0), at(23.5 / 24.0));
    assert!(near(top.1 - y, 225.664, 0.01) && near(top.3, 87.388, 0.01), "{top:?}");
    assert!(near(low.1 - y, -177.754, 0.01) && near(low.2, 87.01, 0.01), "{low:?}");
}

/// StartHotdog: baila al entrar en el trigger; 34 balas de 4 lo tumban (135 de vida).
#[test]
fn circus_hotdog_starts_and_dies() {
    let mut s = start(7);
    camera_to(&mut s, 19000.0, 900.0);
    assert_eq!(game_ref(&s).en.hotdog.anim, 0);
    camera_to(&mut s, 19814.0, 900.0);
    assert_eq!(game_ref(&s).en.hotdog.anim, 1);
    let b = game_ref(&s).en.hotdog.body().unwrap();
    for _ in 0..33 {
        hit(&mut s, b.0, b.1, 4.0);
    }
    assert!(pacifist(&s));
    hit(&mut s, b.0, b.1, 4.0);
    assert!(!pacifist(&s) && game_ref(&s).en.hotdog.body().is_none());
}

/// El mago solo recibe balas mientras se ve; 16 de vida.
#[test]
fn circus_magician_dies() {
    let mut s = start(7);
    let at = (916.0, 0.0);
    camera_to(&mut s, at.0, at.1);
    for _ in 0..120 {
        if game_ref(&s).en.magicians[0].on {
            break;
        }
        tick_at(&mut s, at.0, at.1);
    }
    let c = game_ref(&s).en.magicians[0].circle().expect("sin mago");
    assert!(MAGICIANS[0].points.iter().any(|p| near(p.0 + MAGICIAN_COL.0, c.0, 0.01)));
    hit(&mut s, c.0, c.1, 16.0);
    let m = &game_ref(&s).en.magicians[0];
    assert!(m.circle().is_none() && m.anim == enemies::MAGICIAN_DEAD);
    assert!(!pacifist(&s));
}

/// Explosiones (bit de `sfx`) en `frames` cuadros con el jugador quieto en `at`, y si la camara temblo.
fn blasts(s: &mut GameState, bit: u32, at: (f32, f32), frames: u32) -> (u32, bool) {
    let (mut n, mut shook) = (0, false);
    for _ in 0..frames {
        tick_at(s, at.0, at.1);
        n += (game_ref(s).en.sfx & bit != 0) as u32;
        shook |= s.shake_y != 0.0;
    }
    (n, shook)
}

/// LevelBossDeathExploder: una explosion cada 0.3 s con temblor; el canon para al salir (1.9 s) y la maquina a los 2.5 s.
#[test]
fn circus_boss_deaths_shake_camera() {
    let mut s = start(7);
    camera_to(&mut s, 14600.0, 700.0);
    let p = game_ref(&s).en.cannon.pos();
    hit(&mut s, p.0, p.1, 100.0);
    let (n, shook) = blasts(&mut s, enemies::SFX_BLAST_CANNON, (14600.0, 700.0), 240);
    assert!((6..=7).contains(&n) && shook, "{n}");

    camera_to(&mut s, 18900.0, 700.0);
    let b = game_ref(&s).en.arcade.body().unwrap();
    hit(&mut s, b.0, b.1, 200.0);
    let (n, shook) = blasts(&mut s, enemies::SFX_BLAST_ARCADE, (18900.0, 700.0), 240);
    assert!((8..=9).contains(&n) && shook, "{n}");
}
