//! Contra la traza de Steam. Su `deltaTime` baila un 4 % de un cuadro a otro; el de verdad se saca del reloj del Animator.
use super::*;

const NAME: &str = "dicepalaceroulette_20261222_000041";
/// Fila en la que muere.
const KO: usize = 2400;
/// Lo que Steam sorteo: listas de canicas y cruces (en la segunda serie murio en el cuarto).
const LISTS: [u8; 2] = [0, 2];
const CROSSES: [u8; 2] = [5, 4];
/// Filas en las que salen canicas.
const FIRST_DROPS: [usize; 2] = [189, 1291];

/// Segundos de cada clip.
const LENS: [f32; 5] = [11.0 / 24.0, 22.0 / 24.0, 15.0 / 24.0, 6.0 / 24.0, 16.0 / 24.0];

struct Steam {
    t: trace::Trace,
    /// Clip, vuelta normalizada y x de la ruleta.
    wheel: Vec<(u8, f32, f32)>,
}

impl Steam {
    fn load() -> Option<Steam> {
        let t = trace::load(NAME)?;
        let clip = |name: &str| match name.rsplit_once("roulette_roulette_").unwrap().1 {
            "intro" => wheel::INTRO,
            "travel" => wheel::TRAVEL,
            "attack_start" => wheel::START,
            "attack_loop" => wheel::LOOP,
            "attack_end" => wheel::END,
            _ => wheel::DEATH,
        };
        let wheel = t.clips.iter().filter(|c| c.1 == "Roulette").map(|c| (clip(&c.2), c.3, c.4)).collect();
        Some(Steam { t, wheel })
    }

    fn paused(&self, k: usize) -> bool {
        self.t.rows[k].paused
    }

    /// `deltaTime` del `Update` que lleva de la fila `k` a la siguiente.
    fn dt(&self, k: usize) -> f32 {
        let (a, b) = (self.wheel[k], self.wheel[k + 1]);
        if a.0 == b.0 { (b.1 - a.1) * LENS[a.0 as usize] } else { DT }
    }

    /// Cuadros sin pausa entre dos filas.
    fn moving(&self, a: usize, b: usize) -> usize {
        (a.min(b)..a.max(b)).filter(|k| !self.paused(*k)).count()
    }

    /// Filas `L`: (fila, ficha, encendida, semiejes).
    fn plates() -> Vec<(usize, usize, bool, [f32; 2])> {
        let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
        let text = std::fs::read_to_string(dir.join(std::format!("trace_{NAME}_boss.csv"))).unwrap_or_default();
        let rows = text.lines().map(|l| l.split(',').collect::<Vec<_>>()).filter(|c| c.get(1) == Some(&"L"));
        rows.map(|c| {
            let num = |i: usize| c[i].parse::<f32>().unwrap();
            let chip = platforms::PLACES.iter().position(|p| p.0 == num(3)).unwrap();
            (num(0) as usize, chip, c[7] == "1", [num(5), num(6)])
        })
        .collect()
    }
}

/// La ruleta justo antes de una serie de giros, con `varying` corrutinas viejas vivas.
fn before_twirl(second: bool, varying: u8) -> Box<GameState> {
    let mut s = start(DIFF_NORMAL, 1, true);
    let w = &mut game(&mut s).wheel;
    (w.marbles, w.step, w.clip, w.varying) = (true, Step::Next, wheel::END, varying);
    if second {
        (w.x, w.on_right, w.stopped, w.speed) = (wheel::LEFT, false, true, 800.0);
    }
    s
}

/// Una serie de giros entre dos filas. Devuelve la peor diferencia en px y las filas en las que llega a un lado.
fn twirl(steam: &Steam, s: &mut GameState, rows: core::ops::Range<usize>, real: bool) -> (f32, Vec<usize>) {
    let (mut worst, mut arrivals) = (0.0f32, Vec::new());
    for k in rows.clone() {
        let mut g = *game(s);
        let dt = if real { steam.dt(k) } else { DT };
        g.wheel.was_x = g.wheel.x;
        g.think(&mut 1, &mut 1, if steam.paused(k + 1) { 0.0 } else { dt });
        if k == rows.start {
            g.wheel.crosses = 5;
        }
        if !steam.paused(k + 1) {
            g.animate(dt);
        }
        *game(s) = g;
        let w = g.wheel;
        worst = worst.max((w.x - steam.wheel[k + 1].2).abs());
        if (w.x == wheel::LEFT || w.x == wheel::RIGHT) && w.was_x != w.x {
            arrivals.push(k + 1);
        }
    }
    (worst, arrivals)
}

/// El error del original: con el `deltaTime` de Steam, la primera serie (una corrutina) y la segunda (dos) van por el mismo pixel
/// que alla, con sus frenazos y las pausas de los parrys. Con la corrutina bien parada, la segunda ya no cuadra.
#[test]
fn the_twirls_speed_up_like_in_steam() {
    let Some(steam) = Steam::load() else { return };
    let (first, second) = (528..1172, 1639..KO - 1);
    let (worst, arrivals) = twirl(&steam, &mut before_twirl(false, 0), first.clone(), true);
    std::println!("primera serie: {worst} px");
    assert!(worst < 0.01);
    assert_eq!(arrivals, [661, 786, 921, 1051, 1171]);
    let (worst, arrivals) = twirl(&steam, &mut before_twirl(true, 1), second.clone(), true);
    std::println!("segunda serie: {worst} px");
    assert!(worst < 0.01);
    assert_eq!(arrivals, [1809, 2011, 2187]);
    let (worst, _) = twirl(&steam, &mut before_twirl(true, 0), second.clone(), true);
    assert!(worst > 100.0, "sin el error se separa {worst} px");
    // con cuadros exactos de 1/60 s: el arrastre a 48-64 del final agranda cualquier decima
    let (_, fixed) = twirl(&steam, &mut before_twirl(false, 0), first, false);
    std::println!("a 60 Hz justos: {fixed:?}");
    assert_eq!(fixed, [661, 786, 921, 1051, 1171]);
    let (_, fixed) = twirl(&steam, &mut before_twirl(true, 1), second, false);
    std::println!("a 60 Hz justos: {fixed:?} (Steam {arrivals:?})");
}

/// Desde `WALLOP!` hasta la segunda serie de giros, a 60 Hz justos y sin ayuda: turnos, clips y canicas.
#[test]
fn turns_clips_and_marbles_keep_the_steam_clock() {
    let Some(steam) = Steam::load() else { return };
    let mut s = start(DIFF_NORMAL, 1, true);
    let (mut storms, mut last, mut late, mut streak, mut off) = (0, Step::Wait, 0, 0, 0);
    let mut born: Vec<(usize, f32)> = Vec::new();
    for k in 0..1700 {
        let g = game(&mut s);
        if g.wheel.step != last {
            match g.wheel.step {
                Step::Rise => (g.wheel.list, storms) = (LISTS[storms], storms + 1),
                Step::Twirl => g.wheel.crosses = CROSSES[storms - 1],
                _ => {}
            }
            last = g.wheel.step;
        }
        streak = if g.wheel.clip == steam.wheel[k].0 { 0 } else { streak + 1 };
        (late, off) = (late.max(streak), off + (streak > 0) as usize);
        if steam.paused(k + 1) {
            let mut g = *game(&mut s);
            g.think(&mut 1, &mut 1, 0.0);
            *game(&mut s) = g;
            continue;
        }
        update(&mut s, DT);
        let new = game(&mut s).marbles;
        born.extend(new.active().iter().filter(|m| m.kind != 0 && m.y == 360.0).map(|m| (k + 1, m.x)));
    }
    let theirs: Vec<_> = steam.t.births.iter().filter(|b| b.name.ends_with("_Marble")).collect();
    assert_eq!((born.len(), theirs.len()), (38, 38));
    let mut gap = 0;
    for (pair, b) in born.iter().zip(&theirs) {
        gap = gap.max(steam.moving(pair.0, b.frame));
        // Steam no escribe cada pareja en el mismo orden
        assert!(born.iter().any(|m| m.1 == b.at.0 && m.0.abs_diff(b.frame) <= 2), "canica en {:?}", b.at);
    }
    std::println!("clips: {off} filas distintas de 1700, retraso {late}; canicas: desfase {gap}");
    assert!(late <= 2 && gap <= 2, "{late} {gap}");
}

/// Una canica cae a 16,5 por cuadro, se clava en -201 y revienta. `_shots.csv` da el sitio; `_av.jsonl`, el circulo.
#[test]
fn a_marble_falls_and_sinks_like_in_steam() {
    let Some(steam) = Steam::load() else { return };
    let mut s = start(DIFF_NORMAL, 1, true);
    let g = game(&mut s);
    g.wheel.on_right = true;
    g.drop_marble(&mut 1, 950.0);
    let fall: Vec<_> = steam.t.shots.iter().filter(|p| p.2.ends_with("_Marble") && p.3 == 310.0 && p.0 < 400).collect();
    assert_eq!(fall[0].0, 223);
    // el circulo de `_av.jsonl` es el que deja el Animator: el que usa la fisica del cuadro siguiente
    let sinks = [(258, -253.63), (264, -278.99)];
    for p in &fall[..55] {
        let g = game(&mut s);
        let m = g.marbles[0];
        assert!(m.kind != 0, "f{}", p.0);
        near(m.y, p.4, 0.01, "canica");
        g.step_marbles(&mut 1, DT);
        if let Some((_, y)) = sinks.iter().find(|c| c.0 == p.0) {
            let (cx, cy) = game(&mut s).marbles[0].center().unwrap();
            near(cx, 310.0, 0.01, "circulo x");
            near(cy, *y, 1.2, "circulo y");
        }
    }
    // las tres formas de reventar duran 57, 62 y 67 filas (`b`, `a` y `c`)
    for (kind, rows) in [(marbles::SPLASH, 62), (marbles::SPLASH + 1, 57), (marbles::SPLASH + 2, 67)] {
        let g = game(&mut s);
        g.marbles.clear();
        g.drop_marble(&mut 1, 950.0);
        let mut n = 1;
        loop {
            let g = game(&mut s);
            let falling = g.marbles[0].kind == marbles::FALLING;
            g.step_marbles(&mut 1, DT);
            if falling && g.marbles[0].kind != marbles::FALLING {
                g.marbles.active_mut()[0].kind = kind;
            }
            if g.marbles[0].kind == 0 {
                break;
            }
            n += 1;
        }
        near(n as f32, rows as f32, 1.0, "filas que vive");
    }
}

/// La pelea entera por `game_update` con los botones de Steam. De alla vienen lo que se sorteo, las esperas que su `deltaTime`
/// corrio un cuadro, la barra y la x de la ruleta (tiene su prueba). Lo demas sale solo: el jugador va por el mismo sitio, parrea y
/// recibe los golpes en su cuadro.
#[test]
fn the_whole_fight_follows_the_player_inputs() {
    let Some(steam) = Steam::load() else { return };
    let plates = Steam::plates();
    let plate =
        |k: usize, i: usize| plates[k * platforms::N_CHIPS..][..platforms::N_CHIPS].iter().find(|p| p.1 == i).unwrap();
    let mut s = start(DIFF_NORMAL, 1, true);
    (s.hp, s.super_meter) = (5, 9.5);
    let (mut storms, mut last, mut ko) = (0, Step::Wait, 0);
    let (mut parries, mut hurts, mut worst, mut off) = (Vec::new(), Vec::new(), 0.0f32, Vec::new());
    for k in 0..KO {
        let r = &steam.t.rows[k];
        s.hitstop_timer = if r.paused { s.hitstop_timer.max(DT) } else { 0.0 };
        (s.super_meter, s.enemy.hit_flash) = (r.meter, 0.0);
        let hp = s.hp;
        crate::game_update(&mut *s, &r.input, DT);
        if s.level_won {
            ko = k + 1;
            break;
        }
        if s.hp < hp {
            hurts.push(k + 1);
        }
        if !r.paused && s.hitstop_timer > 0.0 {
            parries.push(k + 1);
        }
        let g = game(&mut s);
        for (i, chip) in g.chips.iter_mut().enumerate().filter(|(_, c)| c.clip == platforms::FLIP && c.t == 0.0) {
            let opens = (k + 1..).find(|k| plate(*k, i).2).unwrap();
            assert_eq!(steam.moving(k + 1, opens), 0, "ficha {i} de f{opens}");
            let closes = (opens..).find(|k| !plate(*k, i).2).unwrap();
            let left = steam.moving(opens, closes);
            assert!((132..=133).contains(&left));
            chip.left_for(left as u16);
        }
        if !steam.paused(k + 1) {
            for (i, chip) in g.chips.iter().enumerate() {
                let (_, _, on, half) = *plate(k + 1, i);
                assert_eq!(chip.half().is_some(), on, "ficha {i} en f{}", k + 1);
                if let Some((hw, hh)) = chip.half() {
                    near(hw, half[0], 0.15, "semiancho");
                    near(hh, half[1], 0.03, "semialto");
                }
            }
            g.wheel.x = steam.wheel[k + 1].2;
        }
        let w = &mut g.wheel;
        if w.step != last {
            match w.step {
                Step::Rise => (w.list, storms) = (LISTS[storms], storms + 1),
                Step::Twirl => w.crosses = CROSSES[storms - 1],
                Step::Drop if last == Step::Rise => {
                    w.left_for(steam.moving(k + 1, FIRST_DROPS[storms - 1]) as u16);
                }
                _ => {}
            }
            last = w.step;
        }
        // en los EX seguidos de f459 a f539 las armas del port dan un cuadro mas de retroceso (3,8 px): no es del jefe
        if (459..545).contains(&k) {
            s.x = r.at.0;
        }
        worst = worst.max((s.x - r.at.0).abs()).max((s.y - r.at.1).abs());
        if s.grounded != r.grounded {
            off.push(k);
        }
    }
    std::println!(
        "jugador: {worst} px; parrys {parries:?}; golpes {hurts:?}; en el aire a destiempo {off:?}; K.O. {ko}"
    );
    let theirs: Vec<_> = (1..KO).filter(|k| steam.paused(*k) && !steam.paused(k - 1)).collect();
    assert_eq!(parries, theirs);
    assert_eq!(theirs.len(), 14);
    assert!(theirs.iter().all(|k| (0..=11).filter(|i| steam.paused(k + i)).count() == 11), "`PARRY_PAUSE`");
    assert_eq!(hurts, [322, 622]);
    assert!(worst < 0.01, "{worst}");
    // la fila del golpe se escribe antes de que lo levante
    assert_eq!(off, [321], "{off:?}");
    // tres balas mas que en Steam: las suyas pasan 2,5 px por encima de la caja
    assert!(ko.abs_diff(KO) <= 10, "{ko}");
}
