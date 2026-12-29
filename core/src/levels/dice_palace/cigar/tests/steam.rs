//! Cada pieza por separado contra las trazas: reloj del jefe, colliders, espirales, fantasmas y camara.
use super::*;

/// (cuadro, clip, x) cada vez que cambia el clip o el sitio del jefe.
type Marks = Vec<(usize, u8, f32)>;

fn mark(out: &mut Marks, k: usize, clip: u8, x: f32) {
    if out.last().is_none_or(|l| l.1 != clip || (l.2 - x).abs() > 0.5) {
        out.push((k, clip, x));
    }
}

/// Clips, teletransportes y cambios de cenicero, en orden durante toda la pelea. Cada ciclo arranca del anterior, asi que con el
/// reloj libre el error de `copy_wait` se suma: 4 cuadros como mucho. Copiando esas esperas, 1.
#[test]
fn the_boss_keeps_the_steam_clock() {
    for (name, turns) in RUNS {
        let Some(t) = trace::load(name) else { continue };
        let end = knockout(&t);
        let steam: Vec<_> = t.clips.iter().filter(|c| c.1 == "Cigar" && c.0 < end).collect();
        for (copied, margin) in [(false, 4), (true, 1)] {
            let (mut ours, mut theirs, mut off) = (Marks::new(), Marks::new(), 0);
            let mut s = start_run(turns);
            for (k, _, clip, _, x, _) in steam.iter().copied() {
                let b = game(&mut s).smoker;
                mark(&mut ours, *k, b.clip, b.x);
                mark(&mut theirs, *k, clip_of(clip), *x);
                off += (b.clip != clip_of(clip)) as usize;
                tick(&mut s, &t, *k, copied);
            }
            let gap = ours.iter().zip(&theirs).map(|(a, b)| a.0.abs_diff(b.0)).max().unwrap();
            let n = ours.len().min(theirs.len());
            std::println!("{name}: {n} cambios, {off} cuadros fuera de {end}, desfase {gap} (copiado: {copied})");
            // el ultimo puede quedar al otro lado del K.O.
            assert!(n >= 25 && ours.len().abs_diff(theirs.len()) <= 1, "{ours:?} {theirs:?}");
            let order = |m: &Marks| m[..n].iter().map(|c| (c.1, c.2 as i32)).collect::<Vec<_>>();
            assert_eq!(order(&ours), order(&theirs));
            assert!(gap <= margin, "{name}: {ours:?} {theirs:?}");
        }
    }
}

/// Los dos colliders del jefe en cada cuadro, con el clip y la vuelta que dice Steam. Al deshacerse encoge hasta 34 px por
/// cuadro: de ahi el margen.
#[test]
fn the_boss_boxes_follow_the_animation() {
    const LEN: [f32; 9] = [6.0, 24.0, 17.0, 31.0, 41.0, 2.0, 41.0, 15.0, 14.0];
    for (name, _) in RUNS {
        let Some(t) = trace::load(name) else { continue };
        let end = knockout(&t);
        let (mut switched, mut worst, mut seen) = (0, 0.0f32, 0);
        for (k, _, clip, lap, x, _) in t.clips.iter().filter(|c| c.1 == "Cigar" && c.0 < end) {
            let mut b = Smoker::new(0, 0);
            (b.clip, b.x, b.turned) = (clip_of(clip), *x, *x < 0.0);
            b.t = lap % 1.0 * LEN[b.clip as usize] / 24.0;
            let boxes = [("CollisionChild;Cigar", b.head()), ("Cigar;Cigar", b.body())];
            for (who, got) in boxes {
                let (_, _, want, on) = t.boxes.iter().find(|c| c.0 == *k && c.1 == who).unwrap();
                if got.is_some() != *on {
                    switched += 1; // el cuadro justo en que se enciende o se apaga
                    continue;
                }
                let Some((x, y, hw, hh)) = got else { continue };
                seen += 1;
                worst = [x, y, hw, hh].iter().zip(want).fold(worst, |w, (a, b)| w.max((a - b).abs()));
            }
        }
        std::println!("{name}: {seen} cajas, error {worst} px, {switched} cuadros con otra encendida");
        assert!(seen > 1900 && worst < 8.0 && switched <= 3, "{name}: error {worst}, {switched}");
    }
}

/// Cada espiral nace a 1 cuadro o menos, en su sitio, y hace el mismo recorrido hasta salir de la pantalla.
#[test]
fn the_smoke_spirals_like_in_steam() {
    for (name, turns) in RUNS {
        let Some(t) = trace::load(name) else { continue };
        let theirs = births(&t, "_Spit");
        let mut s = start_run(turns);
        let (mut born, mut gap, mut worst, mut points) = (0, 0, 0.0f32, 0);
        for k in 0..knockout(&t) {
            tick(&mut s, &t, k, true);
            let g = game(&mut s);
            let Some(mut spit) = g.spits.active().iter().find(|s| s.on && s.t < 1.5 * DT).copied() else { continue };
            let (f, at, id) = theirs[born];
            (born, gap) = (born + 1, gap.max((k + 1).abs_diff(f)));
            near(spit.x, at.0, 0.01, "nace x");
            near(spit.y, at.1, 0.01, "nace y");
            for p in t.shots.iter().filter(|p| p.1 == id).take_while(|p| p.3.abs() <= 900.0) {
                worst = worst.max((spit.x - p.3).abs()).max((spit.y - p.4).abs());
                points += 1;
                spit.step(g.props(), DT);
            }
        }
        std::println!("{name}: {born} espirales, desfase {gap}, {points} puntos a {worst} px");
        assert_eq!(born, theirs.len());
        assert!(gap <= 1 && worst < 0.01 && points > 300 * born, "desfase {gap}, error {worst}, {points}");
    }
}

/// Los fantasmas salen cada `attackDelayString`, suben a 220 y se van en 560. Cada espera sale a 1 cuadro o menos; son catorce
/// seguidas, casi todas en el limite entre dos cuadros, y al final se juntan 5.
#[test]
fn the_ghosts_rise_on_time() {
    for (name, turns) in RUNS {
        let Some(t) = trace::load(name) else { continue };
        let end = knockout(&t);
        let theirs: Vec<_> = births(&t, "_CigaretteGhost").into_iter().filter(|b| b.0 < end).collect();
        let mut s = start_run(turns);
        let (mut born, mut worst) = (Vec::new(), 0.0f32);
        for k in 0..end + 6 {
            // la x es un `Random.Range`: se copia de la traza
            game(&mut s).haunt.x = theirs.get(born.len()).map_or(0.0, |b| b.1.0);
            tick(&mut s, &t, k, false);
            let g = game(&mut s);
            let Some(mut ghost) = g.ghosts.active().iter().find(|g| g.on && g.t < 1.5 * DT).copied() else { continue };
            let Some((_, _, id)) = theirs.get(born.len()).copied() else { break };
            born.push(k + 1);
            for p in t.shots.iter().filter(|p| p.1 == id && p.0 < end).take_while(|p| p.4 < 560.0) {
                worst = worst.max((ghost.x - p.3).abs()).max((ghost.y - p.4).abs());
                ghost.step(DT);
                assert!(ghost.on);
            }
            if ghost.y >= 560.0 {
                near(ghost.y, 561.666, 0.01, "donde muere");
                ghost.step(DT);
                assert!(!ghost.on);
            }
        }
        assert_eq!(born.len(), theirs.len());
        let gap = born.iter().zip(&theirs).map(|(a, b)| a.abs_diff(b.0)).max().unwrap();
        let waits = born.windows(2).zip(theirs.windows(2)).map(|(a, b)| (a[1] - a[0]).abs_diff(b[1].0 - b[0].0));
        let wait = waits.max().unwrap();
        std::println!("{name}: {} fantasmas, desfase {gap}, por espera {wait}, error {worst} px", born.len());
        assert!(gap <= 5 && wait <= 1 && worst < 0.01, "desfase {gap}, {wait}, error {worst}");
    }
}

/// `_av.jsonl` de la primera traza: la caja del fantasma se corre a los lados con su clip (nace en f10) y la de la espiral va
/// unos pixeles por delante (f120: sale en f69; f810: del cenicero izquierdo, en f809).
#[test]
fn small_boxes_sit_where_steam_puts_them() {
    let mut ghost = Ghost::new(-11.746, DT);
    for (f, x, y) in
        [(72, -3.48, -67.4), (78, 10.57, -45.4), (84, 19.69, -23.4), (90, 16.37, -1.4), (120, -8.27, 108.6)]
    {
        while ((ghost.t * 60.0 + 0.5) as i32) < f - 9 {
            ghost.step(DT);
        }
        let got = ghost.area();
        near(got.0, x, 0.1, "fantasma x");
        near(got.1, y, 0.1, "fantasma y");
        assert_eq!((got.2, got.3), (17.1, 71.35));
    }
    let p = &PROPS[DIFF_NORMAL as usize];
    let mut boss = Smoker::new(1, 5);
    for (x, turned, steps, want) in [(377.0, false, 51, (-198.76, -122.21)), (-398.0, true, 1, (-218.69, -15.66))] {
        (boss.x, boss.turned, boss.on_right) = (x, turned, !turned);
        let mut spit = Spit::new(p, &boss, DT);
        (0..steps).for_each(|_| spit.step(p, DT));
        near(spit.center().0, want.0, 0.1, "espiral x");
        near(spit.center().1, want.1, 0.1, "espiral y");
    }
}

/// Filas `K` de la primera traza, con el jugador donde estaba en cada cuadro.
#[test]
fn the_camera_follows_like_in_steam() {
    let Some(t) = trace::load(RUNS[0].0) else { return };
    let steam = [
        (0, -25.0155),
        (120, -24.6351),
        (360, -23.0440),
        (480, -15.0596),
        (600, -8.4357),
        (720, -7.8600),
        (1080, -21.2332),
        (1200, -21.4091),
        (1440, -25.2551),
        (1680, -22.5647),
        (1800, -20.5677),
        (1920, -7.9869),
    ];
    let mut s = start_run(RUNS[0].1);
    for (k, r) in t.rows.iter().enumerate().take(1921) {
        if let Some(c) = steam.iter().find(|c| c.0 == k) {
            near(s.cam_x, c.1, 0.2, "camara");
        }
        s.x = r.at.0;
        crate::vfx::update_camera(&mut s, DT);
    }
}
