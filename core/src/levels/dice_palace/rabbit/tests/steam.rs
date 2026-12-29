//! La pelea de Steam repetida cuadro por cuadro.
//!
//! De la traza se copia lo que Steam sorteo: turnos iniciales, giro del circulo, duracion de cada ataque y el reloj con el que
//! cargo la escena. Clips, nacimientos, trayectorias, plataforma, golpes y parrys salen solos.
use super::*;

const RING: &str = "Rabbit_Orb";
const CARD: &str = "Rabbit_Magic";

pub struct Fight {
    pub t: Trace,
    clips: Vec<u8>,
    plat: Vec<f32>,
    /// Cuadros en los que nace cada circulo y cada tanda, y en los que acaba cada ataque.
    rings: Vec<usize>,
    cards: Vec<usize>,
    ends: Vec<usize>,
    /// Cuadro del K.O.
    pub ko: usize,
    /// Turnos iniciales de `PATTERN` y `SAFE_ZONES`.
    pattern: u8,
    zone: u8,
    /// Cuadros que tardo de mas en cargar la escena respecto de A.
    late: u32,
}

/// Lo que se aparta de Steam, en cuadros (sin contar las pausas de los parrys) y en px.
#[derive(Default, Debug)]
struct Report {
    frames: usize,
    /// Cuadros con otro clip, y la racha mas larga.
    clip_off: usize,
    clip_late: usize,
    /// Adelanto o retraso de cada nacimiento, y de cada circulo o tanda al desaparecer.
    births: Vec<i32>,
    gone: Vec<i32>,
    ring_px: f32,
    cards_px: f32,
    plat_px: f32,
    hits: Vec<usize>,
    parries: usize,
}

/// Mayor distancia entre cada punto de `ours` y el mas cercano de `theirs`.
fn worst(ours: &[(f32, f32)], theirs: &[(f32, f32)]) -> f32 {
    let far = |p: &(f32, f32)| theirs.iter().map(|q| (p.0 - q.0).hypot(p.1 - q.1)).fold(f32::MAX, f32::min);
    ours.iter().map(far).fold(0.0, f32::max)
}

fn orbs(r: &Ring) -> Vec<(f32, f32)> {
    r.orbs().map(|o| (o.0, o.1)).collect()
}

impl Fight {
    fn load(name: &str, zone: u8, late: u32) -> Option<Fight> {
        let t = trace::load(name)?;
        let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
        let boss = std::fs::read_to_string(dir.join(std::format!("trace_{name}_boss.csv"))).ok()?;
        let plat = boss.lines().filter(|l| l.contains(",L,Rabbit_Platform_A,"));
        let plat = plat.map(|l| l.split(',').nth(4).unwrap().parse().unwrap()).collect();
        let clips: Vec<u8> = t.clips.iter().filter(|c| c.1 == "Rabbit").map(|c| clip_of(&c.2)).collect();
        let ko = clips.iter().position(|&c| c == boss::DEATH).unwrap();
        let births = |n: &str| {
            let mut v: Vec<usize> = t.births.iter().filter(|b| b.name == n).map(|b| b.frame).collect();
            v.dedup();
            v
        };
        let (rings, cards) = (births(RING), births(CARD));
        let starts = |c: u8| (1..ko).filter(|&k| clips[k] == c && clips[k - 1] != c).collect();
        let ends = starts(boss::ATTACK_END);
        Some(Fight { rings, cards, ends, clips, plat, ko, t, pattern: 17, zone, late })
    }

    pub fn a() -> Option<Fight> {
        Fight::load(A, 29, 0)
    }

    pub fn b() -> Option<Fight> {
        Fight::load(B, 30, 2)
    }

    pub fn start(&self) -> Box<GameState> {
        start_with(DIFF_NORMAL, 1, |g| {
            *g = RabbitState::new(DIFF_NORMAL, &mut 1, LEAD - self.late);
            (g.boss.pattern, g.boss.zone, g.boss.top) = (self.pattern, self.zone, false);
        })
    }

    /// Cuadros sin pausa de `a` a `b`.
    fn moving(&self, a: usize, b: usize) -> i32 {
        let n = self.t.rows[a.min(b)..a.max(b)].iter().filter(|r| !r.paused).count() as i32;
        if a <= b { n } else { -n }
    }

    fn places(&self, name: &str, k: usize) -> Vec<(f32, f32)> {
        self.t.shots.iter().filter(|s| s.0 == k && s.2 == name).map(|s| (s.3, s.4)).collect()
    }

    /// Primer cuadro sin ningun `name`, desde `from`.
    fn gone(&self, name: &str, from: usize) -> usize {
        (from..).find(|&k| self.places(name, k).is_empty()).unwrap()
    }

    /// El conejo acaba de cambiar de espera y va por el cuadro `now`: le da lo que sorteo Steam. Los nacimientos salen solos
    /// (devuelve su retraso) y despues se ponen en su cuadro, para comparar las trayectorias.
    pub fn deal(&self, g: &mut RabbitState, now: usize) -> Option<i32> {
        let until = |list: &[usize]| list.iter().find(|&&f| f > now).map(|&f| self.moving(now, f));
        match g.boss.step {
            Step::WandDelay | Step::CardsDelay => {
                let theirs = until(if g.boss.step == Step::WandDelay { &self.rings } else { &self.cards })?;
                let late = g.boss.left() as i32 - theirs;
                g.boss.hold_for(theirs as u16);
                return Some(late);
            }
            Step::WandSpin => {
                let now = *self.rings.iter().min_by_key(|f| f.abs_diff(now)).unwrap();
                // el giro inicial no esta en la traza: es el entero que deja las siete en su sitio
                let (steam, safe) = (self.places(RING, now), props::SAFE_ZONES[(g.boss.zone as usize + 32) % 33]);
                let turned = |a: i32| Ring::new(safe, a as f32, (g.ring.x, g.ring.y));
                let miss = |r: &Ring| worst(&orbs(r), &steam);
                g.ring.turn = (0..350).map(turned).min_by(|a, b| miss(a).total_cmp(&miss(b))).unwrap().turn;
                g.boss.hold_for(until(&self.ends).unwrap_or(120) as u16);
            }
            Step::CardsCharge => {
                g.boss.hold_for(until(&self.ends).unwrap() as u16);
            }
            _ => {}
        }
        None
    }

    fn replay(&self) -> Report {
        let (t, mut s) = (&self.t, self.start());
        let mut r = Report { frames: self.ko, ..Report::default() };
        let (mut streak, mut was_paused, mut safe_until, mut ring_at) = (0, false, 0, 0);
        for k in 0..self.ko {
            let row = &t.rows[k];
            let g = game_ref(&s);
            streak = if g.boss.clip == self.clips[k] { 0 } else { streak + !row.paused as usize };
            r.clip_off += (streak > 0) as usize;
            r.clip_late = r.clip_late.max(streak);
            r.plat_px = r.plat_px.max((g.platform_at().1 - self.plat[k.max(1) - 1]).abs());
            let (px, py, hw, hh) = row.body;
            if !row.paused && k >= safe_until && hits_player(&mut s, px, py, hw, hh) {
                r.hits.push(k);
                safe_until = k + 121;
            }
            if row.parry && !was_paused {
                let i = game_ref(&s).pink_near(px, py).unwrap_or_else(|| panic!("f{k}: ninguna carta rosa a tiro"));
                game(&mut s).cards[i].stage = cards::Stage::Off;
                r.parries += 1;
            }
            was_paused = row.paused;
            if row.paused {
                continue;
            }
            let before = *game_ref(&s);
            (s.x, s.y, s.grounded) = (row.at.0, row.at.1, row.grounded);
            s.p_collider = [PCOL_DEFAULT, PCOL_AIR, PCOL_DUCKING][(hh < 50.0) as usize + (hh < 20.0) as usize];
            // sobre la plataforma, el suelo del jugador es su tapa (al bajar al suelo encaja desde 20 px antes)
            let up = row.grounded && row.at.1 > -200.0;
            s.ground_y = if up { before.platform_at().1 + 15.06 } else { FLOOR };
            update(&mut s, DT);
            let (now, g) = (k + 1, game(&mut s));
            if before.boss.step != g.boss.step {
                r.births.extend(self.deal(g, now));
                ring_at = if g.boss.step == Step::WandSpin { now } else { ring_at };
            }
            if now == self.ko || t.rows[now].paused {
                continue;
            }
            if g.ring.stage != ring::Stage::Off {
                r.ring_px = r.ring_px.max(worst(&self.places(RING, now), &orbs(&g.ring)));
            } else if before.ring.stage != ring::Stage::Off {
                r.gone.push(self.moving(self.gone(RING, ring_at), now));
            }
            let flying = |g: &RabbitState| -> Vec<(f32, f32)> {
                g.cards.iter().filter(|c| c.stage == cards::Stage::Fly).map(|c| (c.x, c.y)).collect()
            };
            let (ours, steam) = (flying(g), self.places(CARD, now));
            if ours.is_empty() && !flying(&before).is_empty() {
                let from = *self.cards.iter().rfind(|&&f| f < now).unwrap();
                r.gone.push(self.moving(self.gone(CARD, from), now));
            } else if !ours.is_empty() && !steam.is_empty() {
                r.cards_px = r.cards_px.max(worst(&steam, &ours));
            }
        }
        r
    }
}

fn check(name: &str, fight: Option<Fight>, hits: &[usize]) {
    let Some(f) = fight else { return };
    let r = f.replay();
    std::println!("{name}: {r:?}");
    assert!(r.clip_late <= 1, "un cambio de clip cae a 1 cuadro como mucho");
    // `WaitForSeconds` suma el deltaTime real: 1 s son 60 o 61 cuadros, y hay hasta tres esperas entre dos nacimientos
    assert!(r.births.iter().all(|d| d.abs() <= 2), "{:?}", r.births);
    assert!(r.gone.iter().all(|d| d.abs() <= 1), "{:?}", r.gone);
    assert!(r.ring_px < 1.0 && r.cards_px < 1.0 && r.plat_px < 1.0);
    assert_eq!((r.parries, r.hits.len()), (3, hits.len()), "{:?}", r.hits);
    assert!(r.hits.iter().zip(hits).all(|(a, b)| a.abs_diff(*b) <= 1), "{:?}", r.hits);
}

/// Con esta se calibro. El unico golpe es el que baja la vida en f1492.
#[test]
fn the_calibration_fight_matches_steam() {
    check("A", Fight::a(), &[1492]);
}

/// Con esta no se ajusto nada: ni un golpe.
#[test]
fn the_check_fight_matches_steam() {
    check("B", Fight::b(), &[]);
}
