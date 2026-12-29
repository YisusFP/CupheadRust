//! Repite una partida de Steam con sus pulsaciones y apunta en que se separa el port.
//!
//! A la simulacion solo se le da lo que Steam sorteo (rumbos, reparto y recargas), la vida del jefe que ve el tablero
//! (las balas del jugador salen con un desvio al azar y no dan en el mismo cuadro) y su reloj: las esperas de Unity
//! suman el `deltaTime` real y se van un cuadro arriba o abajo. Cada correccion del reloj queda apuntada en
//! `Report::waits`.
use super::*;
use board::Step;
use toy::Fury;

pub struct Run {
    pub id: &'static str,
    pub deck: usize,
    pub angles: u8,
    pub angle_i: u8,
    pub hp: i32,
    /// Por disparo: cuadro en que salen las notas y cuadros hasta que pide el siguiente ataque. Steam no lo graba; es
    /// el centro del hueco que dejan los ataques de despues, y siempre cabe en `shotDelayRange` (108 a 198).
    pub reloads: &'static [(usize, u16)],
    /// Parrys que Steam no acepto porque seguia enfriando uno fallado. `plane::player` arranca ese enfriamiento al
    /// acabar el clip `Parry`, y en Steam lo hace `OnParryEnd`, 20 cuadros despues, en `Parry_End`: es del motor
    /// comun, no de este nivel.
    pub ignored: &'static [usize],
    /// Cuadro del super que acaba la pelea: desde ahi la vida del jefe la lleva el port.
    pub finale: usize,
}

#[rustfmt::skip]
pub const A: Run = Run {
    id: "001724", deck: 0, angles: 2, angle_i: 7, hp: 5, ignored: &[], finale: 7444,
    reloads: &[
        (319, 126), (497, 171), (733, 171), (968, 171), (1203, 162), (1732, 127), (1910, 125), (2085, 125), (2260, 168),
        (3951, 153), (4070, 153), (4185, 153), (4300, 138), (4415, 153), (5228, 153), (5345, 153), (5461, 153), (5577, 166),
        (5692, 153), (6172, 172), (6411, 159), (6855, 126), (7032, 171), (7268, 171),
    ],
};
#[rustfmt::skip]
pub const B: Run = Run {
    id: "001122", deck: 1, angles: 1, angle_i: 11, hp: 3, ignored: &[1214], finale: usize::MAX,
    reloads: &[
        (319, 173), (557, 171), (793, 153), (1388, 173), (1626, 125), (1802, 171), (2038, 162), (3316, 153), (3436, 153),
        (3551, 160), (3667, 153), (4800, 172), (5036, 125), (5212, 171), (5448, 171), (5684, 153), (6121, 172), (6359, 125),
        (6534, 125), (6709, 169), (7305, 153), (7424, 153), (7540, 153),
    ],
};

#[derive(Default, Debug)]
pub struct Report {
    pub rows: usize,
    /// Mayor distancia del mono y de las notas a su sitio, y de la camara (px).
    pub toy: f32,
    pub notes: f32,
    pub camera: f32,
    /// Cuadros con otro clip, con el avion a mas de 0,1 px y con otro numero de notas.
    pub clips: usize,
    pub plane: usize,
    pub note_rows: usize,
    /// Mayor salto del reloj del Animator en un cuadro (en cuadros).
    pub clock: f32,
    /// (espera, cuadro, cuadros que Steam tardo de mas).
    pub waits: Vec<(&'static str, usize, i32)>,
    /// Cuadros (fila de la traza) de cada disparo, golpe y parry del port.
    pub volleys: Vec<usize>,
    pub hits: Vec<usize>,
    pub parries: Vec<usize>,
    /// Golpes de Steam al jefe que aqui habrian dado con el receptor apagado.
    pub deaf: usize,
    /// Dano de las balas del port y el de Steam.
    pub damage: (f32, f32),
    pub ko: Option<usize>,
}

pub struct Steam {
    pub t: Trace,
    clips: Vec<u8>,
    at: Vec<(f32, f32)>,
    norm: Vec<f32>,
    cam: Vec<f32>,
    pub volleys: Vec<usize>,
    /// Cuadros en los que el tablero abrio al mono o le aviso del fallo.
    calls: Vec<usize>,
}

fn clip_of(name: &str) -> u8 {
    match name.rsplit_once("monkey_").unwrap().1 {
        "idle_closed" => anim::CLOSED,
        "shake" => anim::SHAKE,
        "open_attack_a" => anim::ATTACK_A,
        "open_attack_b" => anim::ATTACK_B,
        "open_attack_anti" => anim::BRACE_A,
        "open_attack_end" => anim::RELEASE,
        "open_start" => anim::OPENING,
        "open_loop" => anim::OPEN,
        "open_to_close" => anim::CLOSING,
        "death" => anim::DEATH,
        other => panic!("{other}"),
    }
}

fn camera(id: &str) -> Option<Vec<f32>> {
    let file = std::format!("src/tests/traces/trace_dicepalaceflyingmemory_20261222_{id}_boss.csv");
    let text = std::fs::read_to_string(std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join(file)).ok()?;
    let rows = text.lines().filter_map(|l| l.split_once(",K,camera,"));
    Some(rows.map(|(_, r)| r.split(',').next().unwrap().parse().unwrap()).collect())
}

impl Steam {
    pub fn load(id: &str) -> Option<Steam> {
        let t = trace::load(&std::format!("dicepalaceflyingmemory_20261222_{id}"))?;
        let toy: Vec<_> = t.clips.iter().filter(|c| c.1 == "StuffedToy").collect();
        let clips: Vec<u8> = toy.iter().map(|c| clip_of(&c.2)).collect();
        let (at, norm) = (toy.iter().map(|c| (c.4, c.5)).collect::<Vec<_>>(), toy.iter().map(|c| c.3).collect());
        let mut volleys: Vec<usize> = t.births.iter().filter(|b| is_note(&b.name)).map(|b| b.frame).collect();
        volleys.dedup();
        let mut s = Steam { t, clips, at, norm, cam: camera(id)?, volleys, calls: Vec::new() };
        for f in 2..s.at.len() - 1 {
            if s.clips[f] == anim::ATTACK_A && s.clips[f - 1] != anim::ATTACK_A {
                // si venia temblando pasa un cuadro por `Idle_Closed`
                s.calls.push(if s.clips[f - 2] == anim::SHAKE { f - 2 } else { f - 1 });
            } else if s.still(f) && !s.still(f - 1) && !s.t.rows[f - 1].paused && s.clips[f] <= anim::SHAKE {
                s.calls.push(f - 2);
            }
        }
        Some(s)
    }

    /// En el cuadro `f` entra un parry: la pausa empieza antes de que el mono avance.
    fn parries(&self, f: usize) -> bool {
        !self.t.rows[f].paused && self.t.rows.get(f + 1).is_some_and(|r| r.paused)
    }

    fn still(&self, f: usize) -> bool {
        !self.t.rows[f].paused && !self.parries(f) && self.at[f] == self.at[f + 1]
    }

    /// Donde tiene que estar el reloj del clip antes del cuadro `f` para que acabe como en Steam.
    fn clock(&self, f: usize) -> Option<f32> {
        let len = |c: u8| anim::FRAMES[c as usize] / 24.0;
        let (from, to) = (self.clips[f], *self.clips.get(f + 1)?);
        let next = self.norm[f + 1] * len(to) - DT;
        let laps = matches!(to, anim::BRACE_A | anim::RELEASE | anim::OPENING | anim::OPEN | anim::ATTACK_B);
        if from == to {
            Some(next.max(0.0))
        } else {
            (laps || from == anim::CLOSING)
                .then(|| crate::math::ceilf(self.norm[f] - 1e-4) * len(from) + next.clamp(1e-5 - DT, -1e-5))
        }
    }
}

pub fn is_note(name: &str) -> bool {
    name.starts_with("DicePalaceFlyingMemory_Bullet")
}

pub fn replay(run: &Run) -> Option<Report> {
    let steam = Steam::load(run.id)?;
    let rows = &steam.t.rows;
    let mut s = start(DIFF_NORMAL, 1);
    s.hp = run.hp;
    let g = game(&mut s);
    g.rig.plane.spawn(PLANE_START.0, PLANE_START.1);
    g.rig.set_health(run.hp);
    (g.cam_x, g.board.deck) = (steam.cam[0], PROPS[1].decks[run.deck]);
    let toy = &mut g.toy;
    let deg = PROPS[1].angles[run.angles as usize][run.angle_i as usize];
    ((toy.x, toy.y), toy.body) = (steam.at[0], steam.at[0]);
    (toy.angles, toy.angle_i, toy.bearing) = (run.angles, run.angle_i, deg);
    (toy.clip, toy.entry, toy.moving) = (anim::CLOSED, Entry::Playing, true);
    toy.aim_at(deg);
    let mut out = Report::default();
    // la sacudida de un golpe o de un EX mueve la camara de Steam; en el port solo se suma al dibujar
    let mut shaken = 0;
    let mut shots = steam.t.shots.iter().filter(|q| is_note(&q.2)).peekable();
    for (k, r) in rows.iter().enumerate() {
        if s.shake_duration > 0.0 {
            shaken = k;
        }
        // la fila `k` es el estado antes de este cuadro, menos el avion, que ya se movio
        let g = game(&mut s);
        if g.life.dead {
            out.ko = Some(k);
            break;
        }
        out.rows += 1;
        let far = |a: (f32, f32), b: (f32, f32)| (a.0 - b.0).abs().max((a.1 - b.1).abs());
        out.toy = out.toy.max(far((g.toy.x, g.toy.y), steam.at[k]));
        let cam = (g.cam_x - steam.cam[k]).abs();
        if k > shaken + 60 && r.boss > 0.0 {
            out.camera = out.camera.max(cam);
        }
        let clip = if g.toy.clip == anim::BRACE_B { anim::BRACE_A } else { g.toy.clip };
        out.clips += (clip != steam.clips[k]) as usize;
        let theirs: Vec<_> = core::iter::from_fn(|| shots.next_if(|q| q.0 == k)).collect();
        let mine: Vec<_> = g.notes.active().iter().filter(|n| n.on).collect();
        out.note_rows += (mine.len() != theirs.len()) as usize;
        for n in &mine {
            let near = theirs.iter().map(|q| far((n.x, n.y), (q.3, q.4))).fold(f32::MAX, f32::min);
            if near < f32::MAX && (2..notes::WANE).contains(&n.age) {
                out.notes = out.notes.max(near);
            }
        }
        // la vida que vera el tablero en este cuadro, y el reloj de Steam
        let next = rows.get(k + 1).map_or(r.boss, |n| n.boss);
        if next < r.boss && k < run.finale {
            out.deaf += !g.toy.hurts as usize;
            out.damage.1 += r.boss - next;
        }
        // el margen evita que una bala del port cierre al mono antes que las de Steam
        let shares = (g.life.max_hp - next) * board::PAIRS as f32 / g.life.max_hp;
        let margin = if k >= run.finale || shares >= g.board.matches as f32 { 0.0 } else { 60.0 };
        g.life.hp = next + margin;
        if !r.paused && !steam.parries(k) && clip == steam.clips[k] && g.toy.clip != anim::BRACE_B {
            if let Some(t) = steam.clock(k) {
                let jump = (t - g.toy.t).abs() * 60.0;
                // al arrancar se pone el que traia Steam, que depende de lo que tardo en cargar
                out.clock = out.clock.max(if k > 0 { jump } else { 0.0 });
                g.toy.t = t;
            }
            let calm = steam.clips[k] == anim::SHAKE && steam.clips.get(k + 1) == Some(&anim::CLOSED);
            if calm && g.toy.fury == Fury::Mad && !steam.calls.contains(&k) {
                out.waits.push(("castigo", k, ((g.toy.fury_t - props::PUNISH) * 60.0) as i32));
                g.toy.fury_t = props::PUNISH;
            }
        }
        let was = *g;
        let ends = rows.get(k + 1).is_some_and(|n| !n.paused);
        s.hitstop_timer = if !r.paused {
            0.0
        } else if ends {
            DT
        } else {
            2.0 * DT
        };
        s.super_meter = r.meter;
        let hp = s.hp;
        let mut input = r.input;
        input.jump_pressed &= !run.ignored.contains(&k);
        crate::game_update(&mut *s, &input, DT);
        // la entrada del super corre con el juego en pausa y el grabador no la escribe
        while super_paused(&s) {
            crate::game_update(&mut *s, &IDLE_INPUT, DT);
        }
        if s.hp < hp {
            out.hits.push(k + 1);
        }
        if !r.paused && s.hitstop_timer > 0.0 {
            out.parries.push(k + 1);
        }
        let (x, y) = (s.x, s.y);
        let g = game(&mut s);
        if k < run.finale {
            out.damage.0 += next + margin - g.life.hp;
        }
        if g.notes.active().iter().any(|n| n.on && n.age == 0) {
            out.volleys.push(k + 1);
        }
        if g.board.step == Step::Judge && was.board.step != Step::Judge {
            let at = *steam.calls.iter().find(|&&f| f > k).unwrap();
            out.waits.push(("juicio", k, (at - k) as i32 - 30));
            g.board.hurry((at - k) as u16);
        }
        for (v, was) in g.toy.volleys.iter_mut().zip(was.toy.volleys).filter(|(v, was)| v.step != was.step) {
            match v.step {
                volley::Step::Brace => {
                    let at = steam.volleys.iter().find(|&&f| f > k + 1).map_or(k + 30, |f| f - 1);
                    out.waits.push((
                        if was.step == volley::Step::Halt { "abre" } else { "apunta" },
                        k,
                        (at - k) as i32 - 30,
                    ));
                    v.left = (at - k) as u16;
                }
                volley::Step::Reload => v.left = run.reloads.iter().find(|r| r.0 == k).expect("recarga").1,
                _ => {}
            }
        }
        // un golpe aturde 0,15 s, que en Steam son 9 o 10 cuadros: tras contar la diferencia, el avion vuelve a su
        // sitio
        if far((x, y), r.at) > 0.1 {
            out.plane += 1;
            let m = &mut g.rig.plane.motor;
            let prev = rows[k - 1].at;
            (m.x, m.y, m.stun) = (r.at.0, r.at.1, 0.0);
            (m.target_x, m.target_y) = (prev.0 + (r.at.0 - prev.0) * 4.0, prev.1 + (r.at.1 - prev.1) * 4.0);
        }
    }
    Some(out)
}
