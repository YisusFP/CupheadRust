use super::*;
use crate::math::{cosf, sinf};

/// Centro de la cabeza respecto del punto del globo.
const HEAD: (f32, f32) = (-6.6, 122.61);

fn head(s: &mut GameState) -> (f32, f32) {
    let g = game(s);
    (g.x + HEAD.0, g.y + HEAD.1)
}

fn only_the_head(s: &mut GameState) {
    let g = game(s);
    g.mobs.clear();
    g.spawn_in = 99.0;
    g.train = Coaster::default();
}

fn only_the_head_but_dogs(s: &mut GameState) {
    let g = game(s);
    g.spawn_in = 99.0;
    g.train = Coaster::default();
}

#[test]
fn the_head_sways_like_in_steam() {
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    // (1404..1632) la cabeza quedo entre -26.6 y -6.9 en x, y entre 275.9 y 295.5 en y
    let (mut lo, mut hi) = ((f32::MAX, f32::MAX), (f32::MIN, f32::MIN));
    for _ in 0..240 {
        only_the_head(&mut s);
        update(&mut s, DT);
        let (x, y) = head(&mut s);
        assert!(close(s.enemy.x, x, 0.01) && close(s.enemy.y, y, 0.01) && s.enemy.half_w == 138.54);
        (lo, hi) = ((lo.0.min(x), lo.1.min(y)), (hi.0.max(x), hi.1.max(y)));
    }
    // (1404) recien aparecida esta arriba y va a la izquierda: [-17.81, 295.54]
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    for _ in 0..4 {
        update(&mut s, DT);
    }
    assert!(close(s.enemy.x, -17.81, 0.1) && close(s.enemy.y, 295.54, 0.1));
    assert!(close(lo.0, -26.6, 0.2) && close(hi.0, -6.6, 0.4) && close(lo.1, 275.7, 0.3) && close(hi.1, 295.6, 0.2));
}

/// Fallo conocido de la prueba `feat/clown`: tocar la cabeza quitaba vida. En Unity solo recibe balas.
#[test]
fn touching_the_head_never_hurts() {
    for difficulty in 0..3 {
        let mut s = at_stage(difficulty, BALLOON, 1);
        // la vuelta completa del vaiven, con el jugador en cualquier punto de la cabeza
        for _ in 0..210 {
            only_the_head(&mut s);
            update(&mut s, DT);
            let (hx, hy) = head(&mut s);
            for ox in [-130.0, -60.0, 0.0, 60.0, 130.0] {
                for oy in [-130.0, -60.0, 0.0, 60.0, 130.0] {
                    assert!(!hits_player(&mut s, hx + ox, hy + oy, 25.0, 52.5));
                }
            }
            assert!(circle_hits(&mut s, hx, hy, 1.0) && vulnerable(&s), "pero si recibe balas");
        }
        let boss: Vec<_> = boxes::BOSS.at(0.0, 0.0, BALLOON, 0.0).iter().collect();
        assert!(boss.len() == 1 && boss[0].1.role == HitRole::Hurt);
    }
}

/// Los tres primeros de la grabacion: tubo, donde estaba el jugador al nacer (1407, 1540 y 1625) y centro de su caja.
#[test]
fn dogs_leave_the_pipe_where_steam_does_and_wait_to_inflate() {
    for (pipe, pink, player, x, y) in [
        (2, false, (1.8, 69.1), -542.3, 257.0),
        (4, false, (83.5, 190.2), 296.1, 244.8),
        (1, true, (-168.1, -174.7), -574.4, -24.6),
    ] {
        let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
        only_the_head(&mut s);
        game(&mut s).spawn_dog(pipe, pink, player);
        let b = game(&mut s).mobs[0].body;
        assert!(close(b.x, x, 0.3) && close(b.y, y, 0.3), "tubo {pipe}: {} {}", b.x, b.y);
        // sale 33 cuadros despues de nacer
        let mut n = 0;
        while game(&mut s).mobs[0].foe.x == b.x {
            only_the_head_but_dogs(&mut s);
            update(&mut s, DT);
            n += 1;
        }
        assert_eq!(n, 34, "un cuadro para nacer y 33 quieto");
    }
}

/// Lo mismo con el juego completo: el jugador real metido en la cabeza durante tres segundos no pierde vida.
#[test]
fn a_real_player_inside_the_head_keeps_all_its_health() {
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    s.hp = 3;
    for _ in 0..180 {
        only_the_head(&mut s);
        let (x, y) = head(&mut s);
        (s.x, s.y, s.y_norm, s.grounded) = (x, y - 60.0, 0.0, false);
        play(&mut s, 1, &pad(0, 0, false));
        let (cy, hw, hh) = player_combat_box(&s);
        let (hx, hy) = head(&mut s);
        assert!(circle_box(hx, hy, 138.0, s.x, cy, hw, hh), "tiene que estar dentro");
    }
    assert_eq!((s.hp, s.invuln_timer), (3, 0.0));
}

#[test]
fn a_dog_flies_like_the_one_in_steam() {
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    only_the_head(&mut s);
    game(&mut s).spawn_dog(2, false, (0.0, FLOOR));
    // el primero de la grabacion salio de (-542.3, 257) a -20 grados en el cuadro 1439
    let mut m = game(&mut s).mobs[0];
    let a = -20.0f32.to_radians();
    (m.body.x, m.body.y, m.body.vx, m.body.vy) = (-542.32, 257.0, 300.0 * cosf(a), 300.0 * sinf(a));
    m.foe.t = 1.0;
    game(&mut s).mobs[0] = m;
    let steam = [(1446, -506.4, 252.7), (1458, -444.7, 246.9), (1476, -368.5, 193.6), (1500, -248.8, 171.3)];
    let mut frame = 1439;
    for (f, x, y) in steam {
        while frame < f {
            let mut g = *game(&mut s);
            g.step_mobs(&mut s, (0.0, 0.0), DT);
            *game(&mut s) = g;
            frame += 1;
        }
        let b = game(&mut s).mobs[0].body;
        assert!(close(b.x, x, 1.2) && close(b.y, y, 1.2), "({f}) {} {} en vez de {x} {y}", b.x, b.y);
    }
}

#[test]
fn the_wave_always_starts_to_the_right() {
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    // derecho hacia abajo y hacia arriba (`CalculateSin` da una normal con x positiva)
    for (pipe, target) in [(3, (-366.0, FLOOR)), (1, (-621.4, 400.0))] {
        let g = game(&mut s);
        g.mobs.clear();
        g.spawn_dog(pipe, false, target);
        let mut b = g.mobs[0].body;
        let x = b.x;
        for _ in 0..18 {
            let motion = super::super::balloon::dog_motion(&b);
            b.step(&motion, target, FLOOR, DT);
        }
        assert!(close(b.x - x, 24.0, 1.0), "{}", b.x - x);
    }
}

#[test]
fn dogs_come_out_of_the_pipes_aimed_at_the_player() {
    for difficulty in 0..3 {
        let mut s = at_stage(difficulty, BALLOON, 4);
        let p = &PROPS[difficulty as usize].balloon;
        let (mut most, mut left, mut right, mut pink) = (0, false, false, false);
        for _ in 0..60 * 25 {
            let before = game(&mut s).mobs;
            update(&mut s, DT);
            let g = *game(&mut s);
            let new = g.live_mobs().filter(|(i, m)| before[*i].is_free() || m.foe.t < before[*i].foe.t);
            let new: Vec<Mob> = new.map(|(_, m)| *m).collect();
            most = most.max(new.len());
            for m in new {
                assert!(m.foe.hp == p.dog_hp && m.foe.contact_free());
                // la recta que apunta sale del tubo; su caja va 12 o 17 px a un lado de ella
                let (dx, dy, speed) = (s.x - m.foe.x, s.y - m.foe.y, p.dog_speed);
                let aside = (dx * m.body.vy - dy * m.body.vx).abs() / speed;
                let nose = if m.body.kind == 2 { 16.62 } else { 12.4 };
                assert!(close(aside, nose, 0.1), "apunta a los pies del jugador: {aside}");
                assert_eq!(m.body.bounces == 1, m.foe.x > 0.0, "los de la derecha van de cabeza");
                (left, right) = (left || m.foe.x < 0.0, right || m.foe.x > 0.0);
                pink |= m.body.kind == 2;
            }
        }
        assert!(left && right && pink, "en {difficulty}: {left} {right} {pink}");
        assert_eq!(most > 1, difficulty == DIFF_HARD, "solo en Expert salen varios a la vez");
    }
}

impl Minion {
    /// Recien salido y vivo.
    fn contact_free(&self) -> bool {
        self.alive && self.t <= DT * 1.5
    }
}

#[test]
fn a_dog_covers_the_boss_dies_and_can_be_parried() {
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    only_the_head(&mut s);
    let hp = s.enemy.hp;
    game(&mut s).spawn_dog(1, true, (0.0, FLOOR));
    let (hx, hy) = head(&mut s);
    let m = &mut game(&mut s).mobs[0];
    (m.foe.x, m.foe.y) = (hx, hy);
    assert!(hurts_at(&mut s, hx, hy), "el perro si lastima");
    assert!(circle_hits(&mut s, hx, hy, 2.0));
    apply_damage(&mut s, 5.0);
    assert!(close(game(&mut s).mobs[0].foe.hp, 0.3, 1e-3) && game(&mut s).mobs[0].foe.flash > 0.0);
    // un super no pasa por `circle_hits`: le pega a Beppi aunque la ultima bala haya dado en el perro
    apply_damage(&mut s, 1.0);
    let boss_hp = s.enemy.hp;
    assert!(boss_hp < hp + 1e-3 && close(game(&mut s).mobs[0].foe.hp, 0.3, 1e-3));
    assert!(circle_hits(&mut s, hx, hy, 2.0));
    apply_damage(&mut s, 5.0);
    assert!(game(&mut s).mobs[0].is_free() && s.enemy.hp == boss_hp && s.sfx_flags & SFX_WORM_EXPLODE != 0);
    // rosa: un parry lo revienta
    game(&mut s).spawn_dog(1, true, (0.0, FLOOR));
    let b = game(&mut s).mobs[0].body;
    assert!(parry_at(&mut s, b.x + 100.0, b.y) && game(&mut s).mobs[0].is_free());
    assert_eq!(s.parries_count, 1);
    game(&mut s).spawn_dog(1, false, (0.0, FLOOR));
    assert!(!parry_at(&mut s, b.x, b.y));
}

#[test]
fn dogs_burst_on_the_floor() {
    let mut s = at_stage(DIFF_NORMAL, BALLOON, 1);
    only_the_head(&mut s);
    game(&mut s).spawn_dog(3, false, (-374.0, FLOOR));
    let mut lowest = f32::MAX;
    for _ in 0..60 * 3 {
        game(&mut s).spawn_in = 99.0;
        update(&mut s, DT);
        if let Some(d) = pieces(&s, PieceKind::Dog).first() {
            lowest = lowest.min(d.y);
        }
    }
    assert!(game(&mut s).mobs.used() == 0 && (FLOOR + 50.0..FLOOR + 62.0).contains(&lowest), "{lowest}");
}
