//! La pelea entera contra las dos trazas de Steam (no estan en git: sin ellas no comprueba nada).
//!
//! El jugador, su vida y la del jefe son los de la traza, y lo que Steam sorteo (orden, patron, retardos) se copia de
//! ella. Todo lo demas corre solo: cuando empieza cada ataque, cada disparo, las animaciones y las cajas.
use super::trace::{Attack, Trace, load};
use super::*;
use std::vec::Vec;

/// Cuanto se aparta la pelea de Rust de la de Steam.
#[derive(Default, Debug)]
struct Off {
    /// Cuadros de diferencia al empezar un ataque y al disparar.
    attack: u32,
    shot: u32,
    /// Cuadros en los que no coinciden, con 4 de margen, la animacion del capitan y la campanilla.
    clip: u32,
    uvula: u32,
    pirate_y: f32,
    ball: f32,
    barrel: u32,
}

fn replay(t: &Trace) -> Off {
    let mut s = start(DIFF_NORMAL, 1);
    let (mut off, mut next, mut fired, mut dog, mut asked) = (Off::default(), 0, Vec::new(), 0, usize::MAX);
    let mut was_paused = false;
    for (k, r) in t.rows.iter().enumerate().take(t.seen.len()) {
        let f = k as u32;
        if !r.paused {
            choose(t, &mut s, f, next, &mut asked, &mut off);
        }
        // el jugador y las dos vidas, los de Steam
        s.invuln_timer = 1.0;
        s.hitstop_timer = if r.paused { DT } else { 0.0 };
        if r.parry && !was_paused {
            take_pink(&mut s, r.at);
        }
        was_paused = r.paused;
        (s.hp, s.super_meter) = (r.hp, r.meter);
        let (step, state) = (game_ref(&s).dir.step, game_ref(&s).dir.state);
        crate::game_update(&mut *s, &r.input, DT);
        (s.x, s.y) = r.at;
        let mut g = *game(&mut s);
        g.life.hp = r.boss;
        change_state(t, &mut g, state, f);
        if step == director::PICK && g.dir.step != step {
            match t.attacks.get(next) {
                Some(Attack::Gun { shots, kinds }) => {
                    let gun = &g.props().states[g.dir.held as usize].gun;
                    g.dir.pattern = t.solve(gun, shots).expect("patron").0 as u8;
                    let n = gun.shots.len();
                    let same = |i: &usize| kinds.iter().enumerate().all(|(j, &c)| gun.shots[(i + j) % n] == c);
                    g.gunner.shot = (0..n).find(same).expect("orden de balas") as u8;
                    fired = shots.clone();
                }
                _ => dog = 0,
            }
            next += 1;
        }
        if let Some(Attack::Visit { who, dogs, x, .. }) = next.checked_sub(1).and_then(|i| t.attacks.get(i)) {
            if *who == b'Q' && step == director::SQUID_SPAWN && g.dir.step != step {
                (g.squid.x, g.squid.hp) = (*x, 999.0);
            }
            if *who == b'D' && g.dogs.active().iter().any(|d| d.stage == dogfish::DOG_JUMP && d.t <= 1) {
                dog += 1;
                if let Some(at) = dogs.get(dog) {
                    g.dir.wait = (at.saturating_sub(f)).max(1) as u16;
                }
            }
        }
        if t.squid_dies.contains(&k) {
            g.squid.die();
        }
        *game(&mut s) = g;
        if g.gunner.clip == gunner::P_SHOOT && g.gunner.clip_t == 1 && !r.paused && !fired.is_empty() {
            off.shot = off.shot.max(t.gap(fired.remove(0), f));
        }
        compare(t, &g, k, &mut off);
    }
    off
}

/// Antes de elegir: que salga el ataque de la traza, en su cuadro. Anota cuanto se habria adelantado o retrasado.
fn choose(t: &Trace, s: &mut GameState, f: u32, next: usize, asked: &mut usize, off: &mut Off) {
    let g = game(s);
    if g.dir.step != director::PICK {
        return;
    }
    let state = &g.props().states[g.dir.state as usize];
    let (want, at) = match t.attacks.get(next) {
        Some(Attack::Gun { shots, .. }) => match t.solve(&state.gun, shots) {
            Some((_, at)) => (b'P', at),
            None => return,
        },
        Some(Attack::Visit { who, at, .. }) => (*who, *at),
        None => (b'B', t.boat - u32::from(frames(0.3))),
    };
    let after_dogs = next > 0 && matches!(t.attacks.get(next - 1), Some(Attack::Visit { who: b'D', .. }));
    if *asked != next && !after_dogs && g.dir.wait > 1 {
        let mine = t.after(f, u32::from(g.dir.wait) - 1);
        // el estado de vida puede cambiar durante la espera y, con el, los patrones
        off.attack = off.attack.max(if mine.abs_diff(at) < 30 { mine.abs_diff(at) } else { 0 });
    }
    *asked = next;
    g.dir.wait = (f..at).filter(|&k| !t.rows[k as usize + 1].paused).count() as u16 + 1;
    let place = |l: &&[u8]| l.iter().position(|&c| c == want).map(|i| (i + l.len() - 1) % l.len());
    if let Some((i, at)) = state.lists.iter().enumerate().find_map(|(i, l)| Some((i, place(l)?))) {
        (g.dir.list, g.dir.at) = (i as u8, at as u8);
    }
}

/// `was`: el estado antes del cuadro (las balas de Rust pueden haberlo cambiado ya).
fn change_state(t: &Trace, g: &mut PirateState, was: u8, f: u32) {
    let props = g.props();
    let now = props.states.iter().rposition(|s| g.life.fraction() < s.trigger).unwrap_or(0) as u8;
    if now == was {
        g.dir.state = was;
        return;
    }
    let cannon = props.states[now as usize].cannon.as_ref();
    g.dir.enter_state(props, now, &mut 5);
    g.barrel.restart(props.barrel.move_time);
    g.gunner.restart_cannon(cannon, &mut 5);
    if let (Some(first), true) = (t.cannon.iter().find(|&&c| c > f), cannon.is_some()) {
        let every = t.cannon.windows(2).map(|w| w[1] - w[0]).min().unwrap_or(200);
        (g.gunner.cannon_in, g.gunner.cannon_every) = ((first - f) as u16, every as u16);
    }
}

/// La bala rosa que Steam parreo en este cuadro.
fn take_pink(s: &mut GameState, at: (f32, f32)) {
    let far = |b: &Proj| (b.x - at.0).hypot(b.y - at.1 - 60.0);
    let bullets = game(s).gunner.bullets.active_mut().iter_mut().filter(|b| b.kind == 2);
    if let Some(b) = bullets.min_by(|a, b| far(a).total_cmp(&far(b))).filter(|b| far(b) < 160.0) {
        b.kind = 0;
    }
}

fn compare(t: &Trace, g: &PirateState, k: usize, off: &mut Off) {
    let want = &t.seen[k];
    let around = &t.seen[k.saturating_sub(4)..(k + 5).min(t.seen.len())];
    let clip = match g.gunner.clip {
        gunner::P_LAUGH => "laugh",
        gunner::P_GUN_START => "gun_start",
        gunner::P_GUN => "gun_idle",
        gunner::P_SHOOT => "gun_shoot",
        gunner::P_GUN_END => "gun_end",
        gunner::P_WHISTLE => "whistle",
        _ => "idle",
    };
    if !g.boat.started() {
        off.clip += u32::from(!around.iter().any(|s| s.clip.starts_with(clip)));
        off.pirate_y = off.pirate_y.max((g.boss_box().map_or(0.0, |b| b.1) - want.pirate_y).abs());
    }
    if g.boat.raised() {
        off.uvula += u32::from(!around.iter().any(|s| s.uvula == g.boat.uvula().is_some()));
    }
    off.barrel += u32::from((g.barrel.x - want.barrel.0).hypot(g.barrel.y - want.barrel.1) > 60.0);
    if let Some(x) = want.ball {
        let balls = g.gunner.balls.active().iter().filter(|b| b.kind != 0);
        off.ball = off.ball.max(balls.map(|b| (b.x - x).abs()).fold(1e3, f32::min).min(1e3));
    }
}

#[test]
fn the_whole_fight_follows_steam() {
    crate::levels::pirate::PARRY_FROM_TRACE.with(|c| c.set(true));
    for id in ["20261221_223312", "20261221_223119"] {
        let Some(t) = load(id) else { continue };
        let off = replay(&t);
        std::println!("  {id}: {} cuadros, {off:?}", t.seen.len());
        assert!(off.attack <= 8 && off.shot <= 3, "{id}: ataques {off:?}");
        assert!(off.pirate_y < 1.5 && off.uvula == 0 && off.ball < 60.0, "{id}: cajas {off:?}");
        // lo que tarda en sacar la pistola depende de si le toco parpadear
        assert!(off.clip * 20 < t.seen.len() as u32, "{id}: animaciones {off:?}");
        assert!(off.barrel * 50 < t.seen.len() as u32, "{id}: barril {off:?}");
    }
    crate::levels::pirate::PARRY_FROM_TRACE.with(|c| c.set(false));
}
