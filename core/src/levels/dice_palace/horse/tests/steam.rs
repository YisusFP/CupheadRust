//! Golden Master: la traza entera con sus mandos, por `game_update`.
//!
//! En la fila `k` el jefe, sus caballitos y sus proyectiles estan como al empezar ese cuadro, y el avion y la vida, como al
//! acabarlo. Se le da a la pelea lo que Steam sorteo (listas, turnos, velocidades) y el cuadro en que salio cada caballito:
//! el reloj de Steam no es parejo y cada espera se le va hasta un cuadro.
use super::super::super::trace::{self, Trace};
use super::*;

const NAME: &str = "dicepalaceflyinghorse_20261222_000749";

fn steam_draw(g: &mut HorseState) {
    g.track.replay((0, 0), (19, 12, 4));
    g.boss.replay((8, 8), 4);
    // en la fila 0 su galope va por 0,11124 s: esta escena cargo 0,003 s antes que la media de `MINI_LEAD`
    g.boss.t += 0.11124 - (3.525 - 2.25 - 28.0 / 24.0);
}

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("horse_horse_").unwrap().1 {
        "intro" => gifts::INTRO,
        "idle" => gifts::IDLE,
        "attack" => gifts::ATTACK,
        "death" => gifts::DEATH,
        other => panic!("{other}"),
    }
}

/// Cuadros en los que estallan los regalos en la traza.
const STEAM_BURSTS: [usize; 5] = [393, 796, 1012, 1370, 1733];

fn births(t: &Trace, name: &str) -> Vec<(usize, i64, (f32, f32))> {
    t.births.iter().filter(|b| b.name.ends_with(name)).map(|b| (b.frame, b.id, b.at)).collect()
}

/// Velocidad de un caballito de la traza (media de sus cuadros sobre la pista).
fn speed(t: &Trace, id: i64) -> f32 {
    let run: Vec<_> = t.shots.iter().filter(|s| s.1 == id && s.4 < -100.0).collect();
    let (a, b) = (run[0], run[run.len() - 1]);
    (a.3 - b.3) / (b.0 - a.0) as f32 * 60.0
}

/// El mayor desvio visto y su cuadro.
#[derive(Default, Clone, Copy, Debug)]
struct Worst(f32, usize);

impl Worst {
    fn see(&mut self, d: f32, k: usize) {
        if d > self.0 {
            *self = Worst(d, k);
        }
    }
}

/// Lo que paso en la repeticion.
#[derive(Default)]
struct Take {
    /// Esperas entre caballitos: cuadros de mas o de menos.
    waits: Vec<i32>,
    /// Cuadro y destino de cada regalo; cuadro de cada estallido.
    gifts: Vec<(usize, (f32, f32))>,
    bursts: Vec<usize>,
    /// Golpes al avion, y al jefe con su dano.
    hurt: Vec<usize>,
    hits: Vec<(usize, i32)>,
    ko: usize,
    clips_off: usize,
    plane: Worst,
    body: Worst,
    /// Cuadros con la caja del caballo a mas de 1 px.
    body_off: usize,
    riders: Worst,
    jockeys: Worst,
    gift_at: Worst,
    shoes: Worst,
    /// Cuadros en los que no hay los mismos jinetes con collider.
    jockeys_off: usize,
}

/// Repite la partida. `exit_hit`: cuadro en el que se le da al jefe el golpe de EX que el port no cuenta (ver la prueba).
fn play(t: &Trace, exit_hit: Option<usize>) -> Take {
    let mut out = Take::default();
    let born = births(t, "MiniHorse");
    let mut s = start_with(DIFF_NORMAL, 1, steam_draw);
    let clips: Vec<u8> = t.clips.iter().filter(|c| c.1 == "Horse").map(|c| clip_of(&c.2)).collect();
    let mut n = 0;
    for (k, row) in t.rows.iter().enumerate() {
        let hp = s.hp;
        let g = game(&mut s);
        while n < born.len() && born[n].0 <= k {
            let v = speed(t, born[n].1);
            let live = g.riders.active_mut().iter_mut().filter(|r| r.st != 0);
            live.min_by(|a, b| a.t.total_cmp(&b.t)).unwrap().set_speed(v, DT);
            n += 1;
            if let Some(next) = born.get(n) {
                let steam = (next.0 - k) as u16;
                out.waits.push(g.track.left() as i32 - steam as i32);
                g.track.hold_for(steam);
            }
        }
        out.compare(t, g, k, clips[k]);
        let (life, bursts) = (g.life.hp, g.cues[Cue::Burst as usize]);
        let flying = |g: &HorseState| g.gifts.active().iter().filter(|p| p.st == gifts::FLY).count();
        let before = flying(g);
        // la traza no trae la pausa de la tarjeta de K.O.
        s.win_timer = if s.level_won { s.win_timer.max(WIN_KO_LEN) } else { 0.0 };
        crate::game_update(&mut *s, &row.input, DT);
        if exit_hit == Some(k) {
            apply_damage(&mut s, 15.0);
        }
        if s.hp < hp {
            out.hurt.push(k);
        }
        if s.level_won && out.ko == 0 {
            out.ko = k;
        }
        let g = game(&mut s);
        if flying(g) > before {
            out.gifts.push((k + 1, g.gifts.active().iter().rfind(|p| p.st == gifts::FLY).unwrap().goal));
        }
        if g.cues[Cue::Burst as usize] != bursts {
            out.bursts.push(k + 1);
        }
        if g.life.hp < life {
            out.hits.push((k, (life - g.life.hp) as i32));
        }
        // el golpe llega un cuadro antes que en Steam y el retroceso corre al avion: se le devuelve a su sitio
        let m = &mut g.rig.plane.motor;
        let off = (m.x - row.at.0).abs().max((m.y - row.at.1).abs());
        out.plane.see(off, k);
        if off > 0.5 {
            (m.x, m.y, m.target_x, m.target_y) = (row.at.0, row.at.1, row.at.0, row.at.1);
        }
    }
    out
}

impl Take {
    /// El nivel al empezar el cuadro `k`.
    fn compare(&mut self, t: &Trace, g: &HorseState, k: usize, clip: u8) {
        self.clips_off += (g.boss.clip != clip) as usize;
        let far = |a: Boxed, b: &[f32; 4]| {
            (a.0 - b[0]).abs().max((a.1 - b[1]).abs()).max((a.2 - b[2]).abs()).max((a.3 - b[3]).abs())
        };
        let riders = || g.riders.active().iter().filter(|r| r.st != 0);
        let boxes = &t.boxes[t.boxes.partition_point(|b| b.0 < k)..];
        let mut jockeys = 0;
        for b in boxes.iter().take_while(|b| b.0 == k).filter(|b| b.3) {
            if b.1.starts_with("Caddy") {
                jockeys += 1;
                self.jockeys.see(riders().filter_map(Rider::jockey).map(|a| far(a, &b.2)).fold(f32::MAX, f32::min), k);
            } else if b.1.starts_with("Horse") && !g.life.dead {
                let d = far(g.boss.body(), &b.2);
                self.body_off += (d > 1.0) as usize;
                self.body.see(d, k);
            }
        }
        // la captura solo pone al dia su lista de colliders cada 30 cuadros: los recien salidos aun no estan
        let listed = |r: &&Rider| r.jockey().is_some() && r.t * 60.0 + 0.5 >= (k % 30) as f32;
        self.jockeys_off += (riders().filter(listed).count() != jockeys) as usize;
        for b in t.shots[t.shots.partition_point(|b| b.0 < k)..].iter().take_while(|b| b.0 == k) {
            let d = |x: f32, y: f32| (x - b.3).abs().max((y - b.4).abs());
            let near = |it: &mut dyn Iterator<Item = (f32, f32)>| it.map(|(x, y)| d(x, y)).fold(f32::MAX, f32::min);
            match b.2.as_str() {
                // al llegar a la orilla de vuelta, el port ya lo borro
                "FlyingHorse_MiniHorse" if b.3 < 730.0 => self.riders.see(near(&mut riders().map(|r| (r.x, r.y))), k),
                // un cuadro de margen al nacer y al estallar
                "FlyingHorse_Present" if g.gifts.active().iter().any(|p| matches!(p.st, gifts::FLY | gifts::TICK)) => {
                    let mut live = g.gifts.active().iter().filter(|p| p.st != 0).map(|p| (p.x, p.y));
                    self.gift_at.see(near(&mut live), k);
                }
                // desde el cuadro siguiente al estallido: uno de los cinco cae un cuadro despues que en Steam
                "FlyingHorse_Bullet" if self.burst_before(k) && b.3.abs() < 780.0 && b.4.abs() < 500.0 => {
                    let mut live = g.shoes.active().iter().filter(|p| p.kind != 0).map(|p| (p.x, p.y));
                    self.shoes.see(near(&mut live), k);
                }
                _ => {}
            }
        }
    }
}

impl Take {
    /// Nada ha estallado en este cuadro ni falta por estallar en el siguiente.
    fn burst_before(&self, k: usize) -> bool {
        self.bursts.last().is_some_and(|&b| k > b) && !STEAM_BURSTS.iter().any(|&b| k.abs_diff(b) <= 1)
    }
}

/// Golpes de Steam al jefe: (fila, dano).
fn steam_hits(t: &Trace) -> Vec<(usize, i32)> {
    let drop = |w: &[trace::Row]| (w[0].boss - w[1].boss) as i32;
    t.rows.windows(2).enumerate().filter(|(_, w)| drop(w) > 0).map(|(k, w)| (k + 1, drop(w))).collect()
}

/// Empareja por orden los golpes de las dos partidas. Devuelve los desfases y los que quedaron sin pareja (nuestros, suyos).
fn pair(ours: &[(usize, i32)], theirs: &[(usize, i32)]) -> (Vec<i32>, Vec<(usize, i32)>, Vec<(usize, i32)>) {
    let (mut i, mut j, mut lag, mut a, mut b) = (0, 0, Vec::new(), Vec::new(), Vec::new());
    while i < ours.len() && j < theirs.len() {
        let d = ours[i].0 as i32 - theirs[j].0 as i32;
        if d.abs() <= 3 && ours[i].1 == theirs[j].1 {
            lag.push(d);
            (i, j) = (i + 1, j + 1);
        } else if d < 0 {
            a.push(ours[i]);
            i += 1;
        } else {
            b.push(theirs[j]);
            j += 1;
        }
    }
    a.extend(&ours[i..]);
    b.extend(&theirs[j..]);
    (lag, a, b)
}

/// El caballo no pierde ni un cuadro en toda la pelea; los regalos salen en el suyo y van adonde fueron (el quinto, al
/// jugador); los caballitos salen por el mismo carril y corren al lado de los de Steam.
#[test]
fn the_whole_steam_fight_replays_frame_by_frame() {
    let Some(t) = trace::load(NAME) else { return };
    let o = play(&t, Some(KO_HIT));
    std::println!("clips {} caja {:?} ({} cuadros a mas de 1 px) avion {:?}", o.clips_off, o.body, o.body_off, o.plane);
    std::println!("esperas {:?}", o.waits);
    std::println!("caballitos {:?} jinetes {:?} ({} cuadros sin cuadrar)", o.riders, o.jockeys, o.jockeys_off);
    std::println!("regalos {:?} {:?} estallan {:?} herraduras {:?}", o.gifts, o.gift_at, o.bursts, o.shoes);
    assert_eq!(o.clips_off, 0);
    // 12 cuadros en los que el reloj de Steam dio un paso desigual; el peor, entre el fin de una vuelta y la siguiente
    assert!(o.body_off <= 12 && o.body.0 < 30.0 && o.plane.0 < 9.0);
    // las 21 esperas, a un cuadro como mucho
    assert!(o.waits.len() == 21 && o.waits.iter().all(|w| (0..=1).contains(w)), "{:?}", o.waits);
    // un cuadro de carrera (7,5 px) y uno de salto (10 px)
    assert!(o.riders.0 < 7.5 && o.jockeys.0 < 10.5 && o.jockeys_off == 0);
    let gifts: Vec<usize> = births(&t, "Present").iter().map(|b| b.0).collect();
    assert_eq!(o.gifts.iter().map(|g| g.0).collect::<Vec<_>>(), gifts);
    let bursts: Vec<_> = births(&t, "Bullet").iter().step_by(props::SPREAD).map(|b| (b.0, b.2)).collect();
    assert_eq!(o.bursts.len(), 5);
    assert!(bursts.iter().map(|b| b.0).eq(STEAM_BURSTS));
    for ((goal, at), (frame, steam)) in o.gifts.iter().zip(&o.bursts).map(|(g, b)| (g.1, *b)).zip(bursts) {
        assert!(at.abs_diff(frame) <= 1, "estalla en {at} (Steam {frame})");
        // el dirigido al jugador hereda el medio pixel con el que `play` recoloca al avion
        near(goal.0, steam.0, 0.5, "x del regalo");
        near(goal.1, steam.1, 0.5, "y del regalo");
    }
    assert!(o.gift_at.0 < 5.5 && o.shoes.0 < 4.0);
}

/// Cuadro del golpe de EX que en Steam entra al *salir* el proyectil de la caja (se congela en x = 512, ya sin tocarla).
/// `plane::fight` solo cuenta el contacto y no lo da. Es comun a todos los jefes de avion, asi que aqui solo se mide.
const KO_HIT: usize = 1638;

/// Cada golpe de Steam al jefe tiene su pareja con el mismo dano (Steam anota la vida un cuadro despues), menos aquel de EX.
#[test]
fn every_steam_hit_lands() {
    let Some(t) = trace::load(NAME) else { return };
    let steam = steam_hits(&t);
    let (lag, ours, theirs) = pair(&play(&t, None).hits, &steam);
    std::println!("{} golpes de {}; sin pareja: {ours:?} y {theirs:?}", lag.len(), steam.len());
    assert_eq!((steam.len(), lag.len()), (216, 215));
    assert_eq!(theirs, [(1639, 15)]);
    assert!(lag.iter().all(|d| (-3..=0).contains(d)), "{lag:?}");
    // con el, no falta ni sobra ninguno y el K.O. es el mismo golpe
    let o = play(&t, Some(KO_HIT));
    let (lag, ours, theirs) = pair(&o.hits, &steam);
    std::println!("con el golpe de salida: {} golpes, K.O. en {} (Steam 1667)", lag.len(), o.ko);
    assert!(lag.len() == 216 && ours.is_empty() && theirs.is_empty(), "{ours:?} {theirs:?}");
    assert!(o.ko.abs_diff(1667) <= 1);
}

/// El jinete que salta le da en 185 y una herradura en 886: esos dos y ninguno mas.
#[test]
fn the_plane_takes_the_two_steam_hits_and_no_other() {
    let Some(t) = trace::load(NAME) else { return };
    let steam: Vec<_> = t.rows.windows(2).enumerate().filter(|(_, w)| w[1].hp < w[0].hp).map(|(k, _)| k + 1).collect();
    assert_eq!(steam, [185, 886]);
    let o = play(&t, Some(KO_HIT));
    std::println!("golpes en {:?} (Steam {steam:?})", o.hurt);
    assert_eq!(o.hurt.len(), 2, "{:?}", o.hurt);
    assert!(o.hurt.iter().zip(&steam).all(|(a, b)| a.abs_diff(*b) <= 2));
}
