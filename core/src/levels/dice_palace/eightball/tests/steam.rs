//! Mangosteen contra sus dos trazas (Normal, hasta el K.O.): `A` = 20261222_000843, con la que se calibro, y `B` =
//! 20261222_001607, que solo comprueba. Entre parentesis, el cuadro.
use super::super::super::super::proj::angle_of;
use super::super::super::trace::{self, Trace};
use super::*;
use std::string::String;

/// Una traza y lo unico que Steam sorteo en ella: el orden de los tipos y el lado de la primera bola.
struct Case {
    name: &'static str,
    order: [u8; 3],
    from_left: bool,
}

const A: Case = Case { name: "20261222_000843", order: [2, 0, 1], from_left: false };
const B: Case = Case { name: "20261222_001607", order: [1, 2, 0], from_left: true };

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("eight_ball_eight_").unwrap().1 {
        "right_idle" => mango::RIGHT_IDLE,
        "right_to_middle" => mango::RIGHT_TO_MIDDLE,
        "middle_idle" => mango::MIDDLE_IDLE,
        "middle_to_left" => mango::MIDDLE_TO_LEFT,
        "left_idle" => mango::LEFT_IDLE,
        "left_to_middle" => mango::LEFT_TO_MIDDLE,
        "middle_to_right" => mango::MIDDLE_TO_RIGHT,
        "attack_start" => mango::ATTACK_START,
        "attack" => mango::ATTACK,
        "attack_end" => mango::ATTACK_END,
        "death" => mango::DEATH,
        other => panic!("{other}"),
    }
}

/// Una bola cuadro a cuadro desde que se ve caer: `path[i]` es su sitio en el cuadro `born + i`.
struct Path {
    born: usize,
    path: Vec<(f32, f32)>,
}

impl Path {
    /// Cuadros en los que se para o arranca, y donde: suelo, despega, gira, sigue, suelo...
    fn beats(&self) -> Vec<(usize, (f32, f32))> {
        let mut out = Vec::new();
        let mut moving = true;
        // en lo alto de la caida hay un cuadro con velocidad cero: no cuenta como parada
        let still = |i: usize| self.path[i..].windows(2).take(2).all(|w| w[0] == w[1]);
        for (i, w) in self.path.windows(2).enumerate() {
            if if moving { still(i) } else { w[0] != w[1] } {
                moving = !moving;
                // al pararse cuenta el ultimo cuadro que se movio; al arrancar, el primero
                out.push((self.born + i + moving as usize, w[0]));
            }
        }
        out
    }
}

/// Todo lo que paso en una pelea repetida: el port corre solo desde que carga la escena; de la traza salen el sitio del jugador y
/// el dano que hizo en cada cuadro.
struct Run {
    clips: Vec<u8>,
    /// Cuadro y angulo de cada disparo.
    shots: Vec<(usize, f32)>,
    balls: Vec<Path>,
    ko: Option<usize>,
}

fn replay(t: &Trace, case: &Case) -> Run {
    let mut s = start(DIFF_NORMAL, 1, |g| (g.order, g.from_left) = (case.order, case.from_left));
    let mut run = Run { clips: Vec::new(), shots: Vec::new(), balls: Vec::new(), ko: None };
    let mut slot = [None; N_BALLS];
    let mut fired = 0;
    for (k, r) in t.rows.iter().enumerate() {
        let g = *game_ref(&s);
        run.clips.push(g.mango.clip);
        if g.cues[Cue::Fire as usize] != fired {
            fired = g.cues[Cue::Fire as usize];
            let p = g.shots.active().iter().find(|p| p.kind != 0 && p.t == 0.0).unwrap();
            run.shots.push((k, angle_of(p.vx, p.vy).rem_euclid(360.0)));
        }
        for (i, seen) in slot.iter_mut().enumerate() {
            let b = &g.balls.all()[i];
            if !b.on {
                *seen = None;
            } else if b.y != 360.0 + 271.5 {
                // recien creada todavia no cae: en la traza se ve por primera vez un cuadro despues
                let n = *seen.get_or_insert_with(|| {
                    run.balls.push(Path { born: k, path: Vec::new() });
                    run.balls.len() - 1
                });
                run.balls[n].path.push((b.x, b.y));
            }
        }
        (s.x, s.y) = r.at;
        let before = if k == 0 { 600.0 } else { t.rows[k - 1].boss };
        if r.boss < before {
            assert!(vulnerable(&s) && circle_hits(&mut s, -13.0, 100.0, PEASHOT_RADIUS));
            apply_damage(&mut s, before - r.boss);
            near(game_ref(&s).life.hp, r.boss, 0.01, "vida");
        }
        if s.level_won {
            run.ko = Some(k);
            break;
        }
        update(&mut s, DT);
    }
    run
}

/// Las bolas de la traza hasta el K.O. o hasta que salen de la pantalla, por orden de llegada.
fn steam_balls(t: &Trace, end: usize) -> Vec<Path> {
    let born = t.births.iter().filter(|b| b.name.ends_with("_Cuemen"));
    born.map(|b| {
        let all = t.shots.iter().filter(|s| s.1 == b.id && s.0 < end).map(|s| (s.3, s.4));
        let path = all.take_while(|p| p.0 * b.at.0 > 0.0 || p.0.abs() <= 840.0).collect();
        Path { born: b.frame, path }
    })
    .collect()
}

fn load(case: &Case) -> Option<Trace> {
    let mut name = String::from("dicepalaceeightball_");
    name.push_str(case.name);
    trace::load(&name)
}

/// El jefe corre solo toda la pelea (24 y 27 s): cada cambio de clip y cada disparo salen a 2 cuadros o menos de Steam, y cada bala
/// apunta a donde apunto alli.
#[test]
fn he_sways_and_shoots_on_the_steam_clock() {
    for case in [&A, &B] {
        let Some(t) = load(case) else { return };
        let run = replay(&t, case);
        let theirs: Vec<u8> = t.clips.iter().filter(|c| c.1 == "8Ball").map(|c| clip_of(&c.2)).collect();
        let ko = run.ko.unwrap();
        let (mut off, mut late, mut streak) = (0, 0, 0);
        for k in 0..ko {
            streak = if run.clips[k] == theirs[k] { 0 } else { streak + 1 };
            (off, late) = (off + (streak > 0) as usize, late.max(streak));
        }
        let turns = |c: &[u8]| c[..ko].windows(2).filter(|w| w[0] != w[1]).count();
        let born: Vec<_> = t.births.iter().filter(|b| b.name.ends_with("_Projectile")).collect();
        assert_eq!((turns(&run.clips), run.shots.len()), (turns(&theirs), born.len()));
        let gaps: Vec<_> = run.shots.iter().zip(&born).map(|(a, b)| a.0 as i32 - b.frame as i32).collect();
        std::println!("{}: clip {off} cuadros fuera de {ko}, {late} seguidos; disparos {gaps:?}", case.name);
        assert!(late <= 2 && gaps.iter().all(|g| g.abs() <= 2));
        for ((k, got), b) in run.shots.iter().zip(&born) {
            assert_eq!(b.at, ROOT, "nace en `root`, no donde apunta");
            let want = t.shots.iter().find(|s| s.1 == b.id).unwrap().5;
            // el jugador puede andar 8 px por cuadro mientras tanto
            near(*got, want, 0.02 + 1.2 * k.abs_diff(b.frame) as f32, "angulo");
        }
    }
}

/// Mismo jugador, misma bala: con el cuadro exacto de Steam el angulo es identico, la bala va a 550 px/s y su collider cae donde
/// lo pone Steam (`_av.jsonl`).
#[test]
fn a_bullet_flies_like_in_steam() {
    for (case, want_box) in
        [(&A, [(192, -6.33, 127.02), (258, 45.59, -475.75)]), (&B, [(192, -14.49, 126.56), (258, -69.05, -475.97)])]
    {
        let Some(t) = load(case) else { return };
        let mut boxes = want_box.iter();
        let mut next = boxes.next();
        for b in t.births.iter().filter(|b| b.name.ends_with("_Projectile")) {
            let mut s = start(DIFF_NORMAL, 1, |_| {});
            let (px, py) = t.rows[b.frame - 1].at;
            let g = game(&mut s);
            g.fire(px, py);
            let steam: Vec<_> = t.shots.iter().filter(|p| p.1 == b.id).collect();
            near(angle_of(g.shots[0].vx, g.shots[0].vy).rem_euclid(360.0), steam[0].5, 0.002, "angulo");
            for p in &steam {
                let mine = game_ref(&s).shots[0];
                assert!(mine.kind != 0, "f{}: ya no esta", p.0);
                near(mine.x, p.3, 0.05, "bala x");
                near(mine.y, p.4, 0.05, "bala y");
                if let Some(&(k, x, y)) = next.filter(|n| n.0 == p.0) {
                    let c = hits::shot_center(&mine);
                    near(c.0, x, 0.02, "collider x");
                    near(c.1, y, 0.02, "collider y");
                    assert_eq!(k, p.0);
                    next = boxes.next();
                }
                update(&mut s, DT);
            }
            assert!(game_ref(&s).shots[0].kind == 0, "desaparece a 150 px de la pantalla");
        }
        assert!(next.is_none(), "faltan cajas por comparar");
    }
}

/// Las bolas, desde que nacen hasta que salen de la pantalla: mismo tipo, mismo lado y los mismos saltos. Cada tramo (caer,
/// esperar, despegar quieta, subir, girar quieta, bajar) dura lo que en Steam con 1 cuadro de margen: sus esperas caen justo en el
/// limite de un cuadro y Steam no corre a 60 exactos.
#[test]
fn the_balls_hop_and_freeze_like_in_steam() {
    for case in [&A, &B] {
        let Some(t) = load(case) else { return };
        let run = replay(&t, case);
        let theirs = steam_balls(&t, run.ko.unwrap());
        assert_eq!(run.balls.len(), theirs.len());
        let (mut worst, mut drift, mut birth, mut n, mut exact) = (0, 0, 0, 0, 0);
        for (i, (a, b)) in run.balls.iter().zip(&theirs).enumerate() {
            birth = birth.max(a.born.abs_diff(b.born));
            assert_eq!(a.path[0].0, b.path[0].0, "bola {i}: lado");
            let (ours, steam) = (a.beats(), b.beats());
            assert!(ours.len().abs_diff(steam.len()) <= 1, "bola {i}: {} y {}", ours.len(), steam.len());
            let (mut last, mut hops) = ((a.born, b.born), 0);
            for (j, (o, s)) in ours.iter().zip(&steam).enumerate() {
                let (mine, his) = (o.0 - last.0, s.0 - last.1);
                worst = worst.max(mine.abs_diff(his));
                drift = drift.max((o.0 + b.born).abs_diff(s.0 + a.born));
                (n, exact) = (n + 1, exact + (mine == his) as usize);
                last = (o.0, s.0);
                hops += (j % 4 == 2) as usize;
                // en cada salto puede avanzar un cuadro mas o menos que en Steam
                near(o.1.0, s.1.0, 1.0 + 13.5 * hops as f32, "bola x");
                near(o.1.1, s.1.1, 3.0, "bola y");
            }
        }
        std::println!(
            "{}: {} bolas, {exact} de {n} tramos exactos y los demas a {worst}; nacen a {birth}, acumulan {drift}",
            case.name,
            theirs.len()
        );
        assert!(worst <= 1 && birth <= 2, "tramo {worst}, nacimiento {birth}");
    }
}

/// La partida entera desde los botones: se le dan a `game_update` los controles de la traza y salen solos el camino del jugador, sus
/// balas y EX, la vida del jefe y el K.O. en el mismo cuadro. La vida del jefe solo difiere en los seis toques de dos EX de A,
/// que llegan un cuadro antes o despues.
#[test]
fn the_whole_fight_replays_from_the_pad() {
    for (case, ko, apart) in [(&A, 1439, 6), (&B, 1635, 0)] {
        let Some(t) = load(case) else { return };
        let mut s = start(DIFF_NORMAL, 1, |g| (g.order, g.from_left) = (case.order, case.from_left));
        (s.hp, s.super_meter) = (t.rows[0].hp, t.rows[0].meter);
        (s.intro_state, s.intro_timer) = (INTRO_STATE_FIGHT, 0.0);
        let (mut off, mut streak, mut meter) = (0, 0, 0);
        for (k, r) in t.rows.iter().enumerate().take(ko + 1) {
            assert!(!s.level_won, "{}: K.O. antes de f{k}", case.name);
            crate::game_update(&mut *s, &r.input, DT);
            near(s.x, r.at.0, 0.01, "jugador x");
            near(s.y, r.at.1, 0.01, "jugador y");
            assert_eq!(s.hp, r.hp, "{} f{k}: vida del jugador", case.name);
            streak = if (game_ref(&s).life.hp - r.boss).abs() < 0.01 { 0 } else { streak + 1 };
            assert!(streak <= 1, "{} f{k}: el jefe tiene {} (Steam {})", case.name, game_ref(&s).life.hp, r.boss);
            off += streak;
            meter += ((s.super_meter - r.meter).abs() > 0.01) as usize;
        }
        std::println!("{}: {off} cuadros con otra vida del jefe, barra {meter}, K.O. {}", case.name, s.level_won);
        assert!(s.level_won && off <= apart && meter <= 4);
    }
}
