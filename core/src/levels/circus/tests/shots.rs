//! Cadencias y trayectorias de los proyectiles de los enemigos.
use super::super::enemies::shots::*;
use super::*;

/// Cuadros (y posicion inicial) en que nace cada proyectil `kind` con el jugador quieto en `at`.
fn births(s: &mut GameState, kind: u8, at: (f32, f32), frames: u32) -> Vec<(u32, Shot)> {
    let mut out = Vec::new();
    for f in 0..frames {
        let old = game_ref(s).en.shots;
        tick_at(s, at.0, at.1);
        for (o, n) in old.iter().zip(game_ref(s).en.shots.iter()) {
            if n.kind == kind && n.alive() && (!o.active() || n.t < o.t) {
                out.push((f, *n));
            }
        }
    }
    out
}

fn gaps(v: &[(u32, Shot)]) -> Vec<u32> {
    v.windows(2).map(|w| w[1].0 - w[0].0).collect()
}

/// 220752 y 220901: un tiro cada 160 a 162 filas (160.8 de media), por turno en las tres bocas, a 805 px/s.
#[test]
fn circus_cannon_cadence() {
    let mut s = start(7);
    camera_to(&mut s, 14600.0, 700.0);
    let b = births(&mut s, K_CANNON, (14600.0, 700.0), 900);
    assert!(b.len() >= 5 && gaps(&b).iter().all(|&g| g == 161), "{:?}", gaps(&b));
    assert!(b.windows(3).all(|w| w[0].1.y != w[1].1.y && w[1].1.y != w[2].1.y && w[0].1.y != w[2].1.y));
    assert!(b.iter().all(|q| q.1.vx == -805.0 && q.1.vy == 0.0));
    assert!(b.iter().all(|q| q.1.pink() == (q.1.var & 15 == 0)));
}

/// Rafagas de cinco balas de la maquina, a 100 px y alternando de lado, que caen a 950 px/s.
#[test]
fn circus_arcade_volleys() {
    let mut s = start(7);
    camera_to(&mut s, 18900.0, 700.0);
    let b = births(&mut s, K_ARCADE, (18900.0, 700.0), 700);
    assert!(b.len() >= 10);
    let g = gaps(&b[..5]);
    // WaitForSeconds(0.22) + yield return null
    assert!(g.iter().all(|k| *k == g[0] && (14..=16).contains(k)), "{g:?}");
    let dx = |k: usize| b[k + 1].1.x - b[k].1.x;
    assert!(near(dx(0).abs(), 100.0, 0.01) && near(dx(5), -dx(0), 0.01), "{} {}", dx(0), dx(5));
    assert!(b.iter().all(|q| q.1.vy == -950.0));
}

/// El mago dispara 1.1667 s (70 cuadros) despues de aparecer, a 500 px/s hacia el jugador.
#[test]
fn circus_magician_attack_time() {
    let mut s = start(7);
    let at = (916.0, 0.0);
    camera_to(&mut s, at.0, at.1);
    let mut on = None;
    for f in 0..400u32 {
        tick_at(&mut s, at.0, at.1);
        let en = &game_ref(&s).en;
        if en.magicians[0].on && on.is_none() {
            on = Some(f);
        }
        if let Some(q) = en.shots.iter().find(|q| q.active() && q.kind == K_MAGIC) {
            let n = f - on.unwrap();
            assert!((70..=71).contains(&n), "{n}");
            assert!(near(q.vx.hypot(q.vy), 500.0, 0.01) && q.vy < 0.0);
            return;
        }
    }
    panic!("sin disparo");
}

/// shotDelayPattern: entre hot dogs pasan de 3 a 6 medios bailes (30 cuadros); crecen de 0 a 1 en 0.2 s.
#[test]
fn circus_hotdog_cadence() {
    let mut s = start(7);
    camera_to(&mut s, 19814.0, 900.0);
    camera_to(&mut s, 26000.0, 900.0);
    let b = births(&mut s, K_HOTDOG, (26000.0, 900.0), 900);
    assert!(b.len() >= 5);
    assert!(gaps(&b).iter().all(|g| g % 30 == 0 && (90..=180).contains(g)), "{:?}", gaps(&b));
    assert!(b.iter().all(|q| q.1.vx == -705.0 && q.1.scale() < 0.2));
    let mut grown = b[0].1;
    grown.t = 0.2;
    assert_eq!(grown.scale(), 1.0);
}

/// AbstractProjectile: vive mientras no se haya visto y muere a 150 px del borde.
#[test]
fn circus_shots_despawn_off_screen() {
    let mut s = start(7);
    let at = (14000.0, 700.0);
    camera_to(&mut s, at.0, at.1);
    let en = &mut game(&mut s).en;
    en.shots.iter_mut().for_each(|q| q.free());
    spawn(&mut en.shots, K_HOTDOG, 0, false, (at.0 + 100.0, 300.0), (6000.0, 0.0));
    let half = super::super::camera::HALF_W;
    let mut last = 0.0f32;
    for _ in 0..30 {
        if let Some(q) = game_ref(&s).en.shots.iter().find(|q| q.active() && q.kind == K_HOTDOG) {
            last = q.x;
        }
        tick_at(&mut s, at.0, at.1);
    }
    let edge = super::super::camera_pos(&s).0 + half + 150.0;
    assert!(last <= edge && last > edge - 101.0, "{last} {edge}");
}
