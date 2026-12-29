//! Las tres peleas grabadas, enteras: `A` = 20261222_000959 (con ella se calibro), `B` = 20261222_001452 y `C` =
//! 20261222_000427.
//!
//! Solo se copia de la traza lo que Steam sorteo, el reloj con el que cargo la escena, los botones, la barra de cartas y los
//! eventos del Animator de Cuphead durante el EX. El jugador, la pareja, las bolas, el pajaro, el piso y los golpes corren
//! solos con `game_update`; los parrys salen en su cuadro y se apunta cuanto les faltaba.
use super::*;

struct Case {
    id: &'static str,
    /// Turnos con los que empiezan el patron, el angulo, el sentido y el color.
    turns: [u8; 4],
    /// `happyAttackDelay` y `sadAttackDelay`.
    delays: (f32, f32),
    /// Cuadros que la animacion y el piso empezaron despues que en A.
    late: (u16, u16),
}

const CASES: [Case; 3] = [
    Case { id: "20261222_000959", turns: [5, 7, 4, 4], delays: (1.025, 1.208), late: (0, 0) },
    Case { id: "20261222_001452", turns: [0, 10, 1, 4], delays: (1.475, 1.0), late: (1, 2) },
    Case { id: "20261222_000427", turns: [2, 2, 2, 4], delays: (1.0417, 1.025), late: (2, 2) },
];

/// `_ev.csv`: filas en las que el Animator de Cuphead disparo y acabo cada EX (dependen del `deltaTime` real).
#[derive(Default)]
struct Ex {
    fire: Vec<usize>,
    end: Vec<usize>,
    /// La gravedad vuelve en la misma fila o una despues de lo normal.
    early: Vec<usize>,
    late: Vec<usize>,
}

impl Ex {
    fn load(id: &str) -> Ex {
        let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
        let text = std::fs::read_to_string(dir.join(std::format!("trace_dicepalacedomino_{id}_ev.csv"))).unwrap();
        let (mut ex, mut ticks, mut ends) = (Ex::default(), std::collections::HashMap::new(), Vec::new());
        for l in text.lines().filter(|l| !l.starts_with('#') && !l.starts_with("event")) {
            let c: Vec<_> = l.split(',').collect();
            let (row, frame): (usize, usize) = (c[1].parse().unwrap(), c[2].parse().unwrap());
            match c[0] {
                "ex_fire" => ex.fire.push(row),
                "ex_end" => {
                    ex.end.push(row);
                    ends.push((row, frame));
                }
                "tick" | "tick_paused" => {
                    ticks.insert(row, frame);
                }
                _ => {}
            }
        }
        for (row, f) in ends {
            if ticks.get(&(row + 1)).is_some_and(|&k| k >= f + 2) {
                ex.early.push(row);
            } else if ticks.get(&(row + 2)).is_some_and(|&k| k < f + 2) {
                ex.late.push(row + 1);
            }
        }
        ex
    }

    fn set(&self, k: usize) {
        use crate::player::*;
        EX_FIRE_ASSIST.with(|c| c.set(Some(self.fire.contains(&k))));
        EX_END_ASSIST.with(|c| c.set(Some(self.end.contains(&k))));
        EX_REARM_DONE.with(|c| c.set(self.early.contains(&k)));
        EX_REARM_LATE.with(|c| c.set(self.late.contains(&k)));
    }
}

impl Drop for Ex {
    fn drop(&mut self) {
        use crate::player::*;
        EX_FIRE_ASSIST.with(|c| c.set(None));
        EX_END_ASSIST.with(|c| c.set(None));
        EX_REARM_DONE.with(|c| c.set(false));
        EX_REARM_LATE.with(|c| c.set(false));
    }
}

fn clip_of(name: &str) -> u8 {
    match name.strip_prefix("anim_level_dice_palace_domino_").unwrap() {
        "idle" => pair::IDLE,
        "bird_attack" => pair::BIRD,
        "projectile_attack" => pair::BALL,
        "death_start" => pair::DEATH_START,
        "death" => pair::DEATH,
        other => panic!("{other}"),
    }
}

/// Lo que se aparta una pelea de la de Steam.
#[derive(Default, Debug)]
struct Off {
    /// Cuadros en los que el jugador no esta donde en Steam (a mas de 0,05 px) y el mayor error.
    player: Vec<usize>,
    player_px: f32,
    /// Cuadros con otro clip y el mayor retraso seguido.
    clip: usize,
    clip_late: usize,
    /// Mayor error de la altura de la pareja y del centro de su caja, con un cuadro de margen.
    swing_px: f32,
    body_px: f32,
    /// Fila en la que baja la vida del jugador.
    hits: Vec<usize>,
    /// Cuadros de diferencia al nacer cada bola y cada pajaro.
    births: Vec<i32>,
    /// Mayor distancia a la bola y al pajaro de Steam, con [`SLACK`] cuadros de margen.
    ball_px: f32,
    bird_px: f32,
    /// Px que le faltaban a cada parry para salir solo en el cuadro de Steam.
    parries: Vec<f32>,
    /// Golpes a la pareja: los del port y los de Steam.
    shots: (usize, usize),
    ko: usize,
}

/// Cuadros de margen: en Steam `Update` no siempre corre una vez por `FixedUpdate` y las esperas se redondean distinto.
const SLACK: usize = 2;

/// El parry sale en el cuadro de Steam: en los demas las bolas rosas se esconden.
fn hide_pinks(s: &mut GameState, due: bool) -> [bool; N_BALLS] {
    let mut pinks = [false; N_BALLS];
    for (b, pink) in game(s).balls.active_mut().iter_mut().zip(&mut pinks).filter(|(b, _)| b.look == ball::PINK && !due)
    {
        (b.look, *pink) = (ball::ORANGE, true);
    }
    pinks
}

fn show_pinks(s: &mut GameState, pinks: [bool; N_BALLS]) {
    for (b, _) in game(s).balls.active_mut().iter_mut().zip(pinks).filter(|(b, pink)| *pink && b.look != 0) {
        b.look = ball::PINK;
    }
}

/// Lo hace a la fuerza y devuelve cuanto le faltaba para llegar.
fn force_parry(s: &mut GameState) -> f32 {
    assert!(s.parry_timer > 0.0, "Steam parreo sin que el port lo intentara");
    let (cy, ..) = player_hurtbox(s.y, s.grounded, s.ducking, s.dash_timer > 0.0);
    let (x, mut rng) = (s.x, 1);
    let g = game(s);
    let i = g.balls.active().iter().position(|b| b.look == ball::PINK).expect("no hay bola rosa");
    let b = g.balls[i];
    g.balls[i].look = 0;
    g.pop_ball(b.x, b.y, &mut rng);
    do_parry(s, b.x, b.y);
    (b.x - x).hypot(b.y - cy) - PARRY_RADIUS - ball::R
}

/// Distancia de (`x`, `y`) al objeto `prefab` de la traza cerca de la fila `k`; `None` si no hay ninguno.
fn nearest(t: &trace::Trace, prefab: &str, k: usize, x: f32, y: f32) -> Option<f32> {
    let from = t.shots.partition_point(|s| s.0 + SLACK < k);
    let near = t.shots[from..].iter().take_while(|s| s.0 <= k + SLACK).filter(|s| s.2.ends_with(prefab));
    near.map(|s| (s.3 - x).hypot(s.4 - y)).reduce(f32::min)
}

fn replay(c: &Case, t: &trace::Trace) -> Off {
    let ex = Ex::load(c.id);
    let mut s = start_with(DIFF_NORMAL, 1, |g| {
        let p = &mut g.pair;
        [p.pattern, p.angle_i, p.up_i, p.pink_i] = c.turns;
        (p.ball_delay, p.bird_delay) = c.delays;
        p.delay_start(c.late.0);
        g.floor.delay_start(c.late.1);
    });
    s.hp = t.rows[0].hp;
    let clips: Vec<_> = t.clips.iter().filter(|c| c.1 == "Domino").collect();
    let boxes: Vec<_> = t.boxes.iter().filter(|c| c.1.starts_with("Domino")).collect();
    let theirs: Vec<_> = t.births.iter().filter(|b| b.name.contains("Domino")).map(|b| b.frame).collect();
    let (mut off, mut streak, mut born) = (Off::default(), 0, Vec::new());
    for (k, r) in t.rows.iter().enumerate() {
        let g = game(&mut s);
        let same = g.pair.clip == clip_of(&clips[k].2);
        streak = if same { 0 } else { streak + 1 };
        (off.clip, off.clip_late) = (off.clip + !same as usize, off.clip_late.max(streak));
        let around = k.saturating_sub(1)..(k + 2).min(clips.len());
        let gap = |at: &dyn Fn(usize) -> f32| around.clone().map(at).fold(1e3, f32::min);
        off.swing_px = off.swing_px.max(gap(&|i| (g.pair.at().1 - clips[i].5).abs()));
        off.body_px = off.body_px.max(gap(&|i| (g.pair.area().0 - boxes[i].2[0]).abs()));
        for b in g.balls.active().iter().filter(|b| b.look != 0) {
            off.ball_px = off.ball_px.max(nearest(t, "Bouncy_Ball", k, b.x, b.y).unwrap_or(999.0));
        }
        for b in g.birds.active().iter().filter(|b| b.on) {
            off.bird_px = off.bird_px.max(nearest(t, "Boomerang", k, b.x, b.y).unwrap_or(999.0));
        }
        if g.life.dead && off.ko == 0 {
            off.ko = k;
        }
        // la vida de la pareja se iguala entre golpe y golpe: un tiro de diferencia moveria el K.O.
        let around = [k.saturating_sub(3), (k + 2).min(t.rows.len() - 1)].map(|i| t.rows[i].boss);
        if !g.life.dead && r.boss > 0.0 && around == [r.boss; 2] {
            g.life.hp = r.boss;
        }
        let bar = g.life.hp;
        ex.set(k);
        s.super_meter = r.meter;
        s.hitstop_timer = if r.paused { DT } else { 0.0 };
        while s.level_won && s.win_timer < WIN_KO_LEN {
            crate::game_update(&mut *s, &IDLE_INPUT, DT); // la tarjeta de K.O. no esta en la traza
        }
        let due = !r.parry && t.rows.get(k + 1).is_some_and(|n| n.parry);
        let pinks = hide_pinks(&mut s, due);
        let (hp, done, before) = (s.hp, s.parries_count, thrown(&s));
        crate::game_update(&mut *s, &r.input, DT);
        show_pinks(&mut s, pinks);
        if due {
            off.parries.push(if s.parries_count > done { 0.0 } else { force_parry(&mut s) });
        }
        if s.hp < hp {
            off.hits.push(k + 1);
        }
        off.shots.0 += (game_ref(&s).life.hp < bar && !game_ref(&s).life.dead) as usize;
        if thrown(&s) > before {
            born.push(k + 1);
        }
        let far = (s.x - r.at.0).abs().max((s.y - r.at.1).abs());
        off.player_px = off.player_px.max(far);
        if far > 0.05 {
            off.player.push(k);
            (s.x, s.y) = r.at;
        }
    }
    off.shots.1 = t.rows.windows(2).filter(|w| w[1].boss < w[0].boss && w[1].boss > 0.0).count();
    assert_eq!(born.len(), theirs.len(), "{born:?} {theirs:?}");
    off.births = born.iter().zip(&theirs).map(|(a, b)| *a as i32 - *b as i32).collect();
    off
}

/// Cuantos ataques llevan.
fn thrown(s: &GameState) -> u32 {
    let g = game_ref(s);
    let young = |t: f32| (t < 1.5 * DT) as u32;
    g.balls.active().iter().filter(|b| b.look != 0).map(|b| young(b.t)).sum::<u32>()
        + g.birds
            .active()
            .iter()
            .filter(|b| b.on && b.clip == bird::LEFT && b.x > 415.0)
            .map(|b| young(b.t))
            .sum::<u32>()
}

/// En A el jugador cae en el sitio de Steam en los 2627 cuadros, arrastrado por el piso y contra la pared. En B y C la escena
/// grabo tirones (dos `FixedUpdate` por `Update`): de ahi el cuadro suelto en los ataques y las decimas junto a la pared.
#[test]
fn the_three_fights_match_steam() {
    for (c, (hits, ko)) in CASES.iter().zip([(&[][..], 2489), (&[389][..], 2418), (&[1801][..], 0)]) {
        let Some(t) = trace::load(&std::format!("dicepalacedomino_{}", c.id)) else { continue };
        let off = replay(c, &t);
        std::println!("{}: {} cuadros, {off:?}", c.id, t.rows.len());
        // C se corta en f1801, cuando el pajaro alcanza al jugador en su ultima vida: el port lo pilla en ese cuadro
        let moved = off.player.iter().filter(|&&k| ko == 0 && k < 1801 || k < ko).count();
        assert_eq!(moved, 0, "{:?}", off.player);
        assert!(off.player.len() <= 15 && (ko == 0 || off.player_px < 0.2), "{off:?}");
        assert_eq!(off.hits, hits, "golpes al jugador");
        assert!(off.clip_late <= 1 && off.clip <= 5, "clips {off:?}");
        assert!(off.swing_px < 2.0 && off.body_px < 7.0, "pareja {off:?}");
        assert!(off.births.iter().all(|b| b.abs() <= 1), "ataques {:?}", off.births);
        assert!(off.ball_px < 20.0 && off.bird_px < 8.0, "{off:?}");
        assert!(off.parries.iter().all(|&px| px < 15.0), "parrys {:?}", off.parries);
        assert!(off.shots.0.abs_diff(off.shots.1) <= 2, "tiros {:?}", off.shots);
        assert!(off.ko.abs_diff(ko) <= 1, "K.O. en {}", off.ko);
    }
}

/// `_av.jsonl` de A: cuadro en que empieza cada sonido hasta el K.O.
#[rustfmt::skip]
const SOUNDS: [(Cue, &[usize]); 8] = [
    (Cue::SwingBack, &[6, 76, 143, 213, 408, 478, 546, 616, 808, 878, 946, 1015, 1208, 1278, 1345, 1416, 1610, 1681, 1748,
        1818, 2011, 2081, 2148, 2218, 2410]),
    (Cue::SwingForward, &[41, 108, 178, 246, 373, 443, 511, 580, 773, 843, 910, 981, 1173, 1243, 1311, 1381, 1448, 1576,
        1646, 1713, 1783, 1976, 2045, 2113, 2183, 2376]),
    (Cue::BirdAttack, &[246, 1448]),
    (Cue::BallAttack, &[649, 1049, 1852, 2252]),
    (Cue::BirdDive, &[495, 1697]),
    (Cue::BirdFlap, &[337, 354, 372, 389, 406, 424, 441, 459, 477, 583, 600, 618, 636, 653, 671, 688, 705, 723, 741, 758,
        775, 793, 1539, 1556, 1573, 1591, 1609, 1626, 1644, 1661, 1679, 1780, 1798, 1815, 1833, 1850, 1868, 1885, 1903,
        1920]),
    (Cue::Bounce, &[741, 813, 885, 934, 1140, 1213, 1286, 1317, 1938, 2009, 2080, 2151, 2156, 2342, 2415]),
    (Cue::BirdDeath, &[1928]),
];

/// Todos los sonidos de A, con dos cuadros de margen. El jugador esta quieto: solo se copian los sorteos y los cinco tiros que
/// matan al segundo pajaro.
#[test]
fn every_sound_starts_where_steam_starts_it() {
    let c = &CASES[0];
    let mut s = start_with(DIFF_NORMAL, 1, |g| {
        [g.pair.pattern, g.pair.angle_i, g.pair.up_i, g.pair.pink_i] = c.turns;
        (g.pair.ball_delay, g.pair.bird_delay) = c.delays;
    });
    let mut heard: Vec<(Cue, Vec<usize>)> = SOUNDS.iter().map(|&(cue, _)| (cue, Vec::new())).collect();
    for k in 1..=2425 {
        let was = game_ref(&s).cues;
        if k == 1928 {
            game(&mut s).target = hits::Target::Bird(0);
            apply_damage(&mut s, 20.0);
        }
        update(&mut s, DT);
        for (cue, at) in &mut heard {
            let n = game_ref(&s).cues[*cue as usize].wrapping_sub(was[*cue as usize]);
            at.extend((0..n).map(|_| k));
        }
    }
    for ((cue, ours), (_, theirs)) in heard.iter().zip(&SOUNDS) {
        assert_eq!(ours.len(), theirs.len(), "{cue:?}: {ours:?}");
        let gap = ours.iter().zip(*theirs).map(|(a, b)| a.abs_diff(*b)).max().unwrap();
        std::println!("{cue:?}: {} sonidos, {gap} cuadros", ours.len());
        assert!(gap <= 2, "{cue:?}: {ours:?}");
    }
}

/// `_av.jsonl` de A: centro de la caja del primer grupo de una mitad del piso, del ultimo de la otra y de la pared.
#[test]
fn the_floor_and_the_wall_run_like_in_steam() {
    let rows: [(usize, [f32; 3]); 11] = [
        (0, [-2611.46, 2069.8, -546.63]),
        (240, [2114.67, 1179.93, -554.86]),
        (480, [914.6, -20.14, -544.15]),
        (720, [-285.29, 4395.97, -552.91]),
        (960, [-1485.29, 3195.97, -544.73]),
        (1200, [-2685.37, 1995.9, -540.62]),
        (1440, [1730.74, 796.0, -552.68]),
        (1680, [530.71, -404.03, -546.63]),
        (1920, [-669.35, 4011.92, -554.86]),
        (2160, [-1869.3, 2811.96, -544.15]),
        (2400, [2546.75, 1612.01, -552.92]),
    ];
    let mut s = start_with(DIFF_NORMAL, 1, |_| {});
    for k in 0..=2400 {
        if let Some((_, want)) = rows.iter().find(|r| r.0 == k) {
            let f = game_ref(&s).floor;
            let got = [f.at[0] + floor::GROUPS[0] + 5.8, f.at[1] + floor::GROUPS[5] + 5.8, curves::wall_x(f.mid_t)];
            got.iter().zip(want).for_each(|(g, w)| near(*g, *w, 0.6, "piso o pared"));
        }
        update(&mut s, DT);
    }
}
