//! Mariquitas del arbol en BossCapture. Son clones sin nombre unico y BossCapture solo busca objetos nuevos cada 30
//! cuadros, asi que cada mariquita aparece tarde en la traza: se siguen por continuidad ("Lady_Bug #<vida>") y el tick
//! de su Spawn se reconstruye con la camara (filas K) y su avance en x desde el borde derecho + 50. De Steam se toma
//! ese tick y el tipo (azar del spawner) y el dano de las balas (filas H); lo demas lo simula Rust.
use super::*;
use crate::levels::tree::enemies::ladybug;

/// Medio ancho de CupheadLevelCamera.Bounds (orthographicSize 360 / zoom 0.811 * 16/9).
const HALF_W: f32 = 360.0 / 0.811 * 1.777_777_8;

#[derive(Default)]
pub(super) struct LbAudit {
    /// tick -> (tipo, vida, camara de Steam: fila K del tick siguiente) de los Spawn.
    pub spawns: HashMap<u32, Vec<(u8, u8, (f32, f32))>>,
    /// tick -> (vida, dano sin multiplicar) de las filas H.
    pub dmg: HashMap<u32, Vec<(u8, f32)>>,
    /// Primera y ultima fila de cada vida.
    pub first: HashMap<u8, u32>,
    pub end: HashMap<u8, u32>,
    /// Vidas sin tick de Spawn reconstruible (rebotaron antes de aparecer en la traza).
    pub lost: Vec<u8>,
    /// Ticks con parry de Steam (flanco de parry_hit en la traza del jugador: fila p -> tick p-1).
    pub parry: std::collections::HashSet<u32>,
    /// Camara de Steam por fila (K, con el temblor al azar de la camara).
    pub cam: HashMap<u32, (f32, f32)>,
}

fn ty_of(clip: &str) -> Option<u8> {
    Some(match clip {
        "anim_platforming_ladybug_fast_ground" => ladybug::T_GROUND_FAST,
        "anim_platforming_ladybug_slow_ground" => ladybug::T_GROUND_SLOW,
        "anim_platforming_ladybug_fast_bounce" => ladybug::T_BOUNCE_FAST,
        "anim_platforming_ladybug_slow_bounce" => ladybug::T_BOUNCE_SLOW,
        "anim_platforming_ladybug_pink_slow_bounce" => ladybug::T_BOUNCE_PINK,
        _ => return None,
    })
}

pub(super) fn clip_of(ty: u8) -> &'static str {
    match ty {
        ladybug::T_GROUND_FAST => "anim_platforming_ladybug_fast_ground",
        ladybug::T_GROUND_SLOW => "anim_platforming_ladybug_slow_ground",
        ladybug::T_BOUNCE_FAST => "anim_platforming_ladybug_fast_bounce",
        ladybug::T_BOUNCE_SLOW => "anim_platforming_ladybug_slow_bounce",
        _ => "anim_platforming_ladybug_pink_slow_bounce",
    }
}

pub(super) fn key(id: u8) -> String {
    format!("Lady_Bug #{id}")
}

impl Audit {
    /// Vidas, sus filas, el tick de cada Spawn y el dano de las balas.
    pub(super) fn load_ladybugs(&mut self, text: &str, player: &str) {
        let mut prev = false;
        // ticks en la pausa del parry (camara "off" en la traza del jugador): ahi no hay Move
        let mut paused: std::collections::HashSet<u32> = Default::default();
        for line in player.lines().filter(|l| !l.starts_with('#') && !l.starts_with("frame")) {
            let c: Vec<&str> = line.split(',').collect();
            if c.get(21) == Some(&"off")
                && let Some(Ok(f)) = c.first().map(|s| s.parse::<u32>())
            {
                paused.insert(f);
            }
            let (Some(Ok(f)), Some(p)) = (c.first().map(|s| s.parse::<u32>()), c.get(17)) else { continue };
            let hit = *p == "1";
            if hit && !prev {
                self.lb.parry.insert(f.saturating_sub(1));
            }
            prev = hit;
        }
        self.pause_rows = paused.clone();
        let mut cam: HashMap<u32, f32> = HashMap::new();
        let mut cam_xy: HashMap<u32, (f32, f32)> = HashMap::new();
        let mut frames: std::collections::BTreeMap<
            u32,
            (Vec<(f32, f32, String, f32)>, Vec<(f32, f32, f32, f32, bool)>, Vec<(f32, f32, f32)>),
        > = Default::default();
        for line in text.lines() {
            let c: Vec<&str> = line.split(',').collect();
            if c.len() < 8 {
                continue;
            }
            let Ok(f) = c[0].parse::<u32>() else { continue };
            let num = |i: usize| c.get(i).and_then(|s| s.parse::<f32>().ok()).unwrap_or(0.0);
            if c[1] == "K" {
                cam.insert(f, num(3));
                cam_xy.insert(f, (num(3), num(4)));
                self.lb.cam.insert(f, (num(3), num(4)));
                continue;
            }
            if c[2].split(';').next() != Some("Lady_Bug") {
                continue;
            }
            let e = frames.entry(f).or_default();
            match c[1] {
                "A" => e.0.push((num(3), num(4), c.get(8).map(|s| s.trim()).unwrap_or("").to_string(), num(6))),
                "B" => e.1.push((num(3), num(4), num(5), num(6), c[7] == "1")),
                "H" => e.2.push((num(3), num(4), num(5))),
                _ => {}
            }
        }
        // vidas por continuidad. La primera fila de una vida puede ser la del cuadro del Spawn, aun sin Start: clip por
        // defecto (Fast_Ground) y sin bajar al suelo, asi que con una sola fila se empareja solo por x.
        struct Track {
            rows: Vec<(u32, (f32, f32, String, f32), Option<(f32, f32, f32, f32, bool)>)>,
        }
        let mut tracks: Vec<Track> = Vec::new();
        let mut live: Vec<usize> = Vec::new();
        for (&f, (a, b, _)) in &frames {
            let mut taken = vec![false; live.len()];
            let mut now = Vec::new();
            for (k, ra) in a.iter().enumerate() {
                if ty_of(&ra.2).is_none() {
                    continue;
                }
                let best = live
                    .iter()
                    .enumerate()
                    .filter(|(i, _)| !taken[*i])
                    .filter_map(|(i, &t)| {
                        let tr = &tracks[t];
                        let (lf, la, _) = tr.rows.last().unwrap();
                        if lf + 1 != f {
                            return None;
                        }
                        if tr.rows.len() == 1 {
                            let d = (la.0 - ra.0).abs();
                            return (d < 20.0).then_some((i, d));
                        }
                        if la.2 != ra.2 {
                            return None;
                        }
                        let vx = la.0 - tr.rows[tr.rows.len() - 2].1.0;
                        let d = (la.0 + vx - ra.0).abs() + (la.1 - ra.1).abs();
                        (d < 40.0).then_some((i, d))
                    })
                    .min_by(|x, y| x.1.total_cmp(&y.1));
                let t = match best {
                    Some((i, _)) => {
                        taken[i] = true;
                        live[i]
                    }
                    None => {
                        tracks.push(Track { rows: Vec::new() });
                        tracks.len() - 1
                    }
                };
                tracks[t].rows.push((f, ra.clone(), b.get(k).copied()));
                now.push(t);
            }
            live = now;
        }
        for (t, tr) in tracks.iter().enumerate() {
            let id = t as u8;
            let (r0, a0, _) = &tr.rows[0];
            let ty = ty_of(&tr.rows.get(1).unwrap_or(&tr.rows[0]).1.2).unwrap_or(0);
            let pre_start = tr.rows.len() > 1 && tr.rows[1].1.2 != a0.2;
            let s = if pre_start {
                Some(r0 - 1)
            } else {
                fall_tick(&tr.rows.iter().take(2).map(|r| (r.0, r.1.1)).collect::<Vec<_>>(), ty)
                    .or_else(|| spawn_tick(&cam, &paused, *r0, a0.0, ty))
            };
            match s {
                Some(s) => {
                    // camara del Spawn: la fila K siguiente salvo el temblor (al azar: Random.insideUnitCircle, y
                    // cambia entre la corrutina del spawner y el final del cuadro), que se descuenta con la x de la
                    // mariquita (avance lineal desde el Spawn) y, si rebota, con su caida libre hasta la fila r0
                    let mut c = cam_xy.get(&(s + 1)).copied().unwrap_or_default();
                    // en la pausa del parry no hay FixedUpdate
                    let moving = |t: &u32| !paused.contains(t);
                    let n = (s + 1..*r0).filter(moving).count() as f32;
                    let mut fall = 0.0f32;
                    let mut vy = 0.0f32;
                    for _ in (s + 1..*r0).filter(moving) {
                        vy += 2000.0 / 3600.0;
                        fall += vy;
                    }
                    if !pre_start {
                        c.0 = a0.0 + speed_px(ty) * n - HALF_W - 50.0;
                        // si ya subia en sus primeras filas acababa de aterrizar (y = suelo, no la caida desde el
                        // Spawn): queda la y de la fila K (151004 #50 f6240)
                        let rising = tr.rows.get(1).is_some_and(|r| r.1.1 > a0.1);
                        if ladybug::bounces(ty) && !rising {
                            c.1 = a0.1 + fall;
                        }
                    }
                    self.lb.spawns.entry(s).or_default().push((ty, id, c));
                }
                None => self.lb.lost.push(id),
            }
            for (f, ra, rb) in &tr.rows {
                let r = self.rows.entry((*f, key(id))).or_default();
                r.a = Some(ra.clone());
                r.b = *rb;
            }
            self.lb.end.insert(id, tr.rows.last().unwrap().0);
            self.lb.first.insert(id, *r0);
        }
        // la fila H lleva la posicion de ese cuadro: la de una que sigue o, si el golpe la mato, la que tendria
        for (&f, (_, _, h)) in &frames {
            for &(hx, hy, d) in h {
                let at = |tr: &Track, g: u32| tr.rows.iter().find(|r| r.0 == g).map(|r| (r.1.0, r.1.1));
                let id = tracks
                    .iter()
                    .position(|tr| at(tr, f).is_some_and(|p| (p.0 - hx).abs() < 0.01 && (p.1 - hy).abs() < 0.01))
                    .or_else(|| {
                        tracks.iter().position(|tr| {
                            tr.rows.last().is_some_and(|l| l.0 + 1 == f)
                                && at(tr, f - 1)
                                    .zip(at(tr, f.saturating_sub(2)))
                                    .is_some_and(|(p, q)| (2.0 * p.0 - q.0 - hx).abs() < 1.0 && (p.1 - hy).abs() < 20.0)
                        })
                    });
                // o una que BossCapture aun no habia encontrado (la busca cada 30 cuadros): su x hacia atras
                let id = id.or_else(|| {
                    tracks.iter().position(|tr| {
                        let (r0, a0, _) = &tr.rows[0];
                        tr.rows.len() > 1 && *r0 > f && r0 - f <= 32 && {
                            let v = tr.rows[1].1.0 - a0.0;
                            (a0.0 - v * (r0 - f) as f32 - hx).abs() < 15.0 && (a0.1 - hy).abs() < 80.0
                        }
                    })
                });
                if let Some(id) = id {
                    self.lb.dmg.entry(f.saturating_sub(1)).or_default().push((id as u8, d));
                }
            }
        }
    }

    /// Mariquitas de Steam para el tick `frame` (y LADYBUG_DAMAGE con el multiplicador de la vida).
    pub(super) fn ladybug_tick(&self, frame: u32) {
        let spawns = self.lb.spawns.get(&frame).cloned().unwrap_or_default();
        crate::levels::tree::enemies::LADYBUG_SYNC.with(|c| *c.borrow_mut() = Some(spawns));
        let mult = self.logs.mult;
        let dmg: Vec<(u8, f32)> =
            self.lb.dmg.get(&frame).map(|v| v.iter().map(|&(i, d)| (i, d * mult)).collect()).unwrap_or_default();
        crate::levels::tree::enemies::LADYBUG_DAMAGE.with(|c| *c.borrow_mut() = Some(dmg));
        crate::levels::tree::enemies::LADYBUG_PARRY.with(|c| c.set(self.lb.parry.contains(&frame)));
        // salida de pantalla en la franja dudosa de la camara: la de Steam (sigue viva si tiene la fila del tick)
        let fate: Vec<(u8, bool)> = self
            .lb
            .end
            .iter()
            .filter(|(i, e)| self.lb.first[i] <= frame + 1 && **e + 2 >= frame)
            .map(|(i, e)| (*i, *e > frame))
            .collect();
        crate::levels::tree::enemies::LADYBUG_FATE.with(|c| *c.borrow_mut() = Some(fate));
        // ContainsPoint en el Update del tick: camara de la fila siguiente (como el Spawn), temblor incluido
        crate::levels::tree::enemies::LADYBUG_VIEW.with(|c| c.set(self.lb.cam.get(&(frame + 1)).copied()));
    }

    /// Tras el tick: cada vida de Steam con fila contra la mariquita de Rust de la misma vida; una que Rust mantiene viva
    /// despues de la ultima fila de Steam cuenta como error.
    pub(super) fn record_ladybugs(&mut self, frame: u32, state: &GameState) {
        let en = crate::levels::tree::enemies_ref(state);
        let rust: HashMap<u8, ladybug::LadyBug> = en.ladybugs.iter().filter(|b| b.active).map(|b| (b.id, *b)).collect();
        let ids: Vec<u8> = self.lb.end.keys().copied().collect();
        for id in ids {
            if self.lb.lost.contains(&id) {
                continue;
            }
            let k = key(id);
            match rust.get(&id) {
                Some(b) => {
                    let b = &crate::levels::tree::enemies::harness_lb_preview(state, b);
                    let c = ladybug::circle(b);
                    let clip = if b.fresh { clip_of(ladybug::T_GROUND_FAST) } else { clip_of(b.ty) };
                    self.compare(&k, frame, (b.x, b.y), clip, Some((c.0, c.1, c.2, c.2)));
                    if frame > self.lb.end[&id] + 1 && self.rows.keys().any(|(f, _)| *f == frame + 1) {
                        if std::env::var("TREE_LB").is_ok() && st_first(&self.stats, &k) {
                            std::println!(
                                "LBEXTRA f{} {} end={} rust=({:.1},{:.1}) g={} ready={} vy={:.1}",
                                frame + 1,
                                k,
                                self.lb.end[&id],
                                b.x,
                                b.y,
                                b.grounded,
                                b.ready,
                                b.vy
                            );
                        }
                        let st = self.stats.entry(k).or_default();
                        st.2 = st.2.max(999.0);
                    }
                }
                None => self.compare(&k, frame, (0.0, -1.0e5), "", None),
            }
        }
    }
}

/// Tick del Spawn de una mariquita que rebota y aun cae desde el Spawn: su vy entre las dos primeras filas cuenta los
/// FixedUpdate con gravedad (uno por tick desde s+1). La x no basta cuando la camara tiembla (144823 #16, f1131).
fn fall_tick(rows: &[(u32, f32)], ty: u8) -> Option<u32> {
    if !ladybug::bounces(ty) || rows.len() < 2 || rows[1].0 != rows[0].0 + 1 {
        return None;
    }
    let k = (rows[0].1 - rows[1].1) / (2000.0 / 3600.0);
    let kr = k.round();
    (kr >= 1.0 && (k - kr).abs() < 0.02 && kr as u32 <= rows[0].0).then(|| rows[0].0 - kr as u32)
}

/// Velocidad horizontal (px por FixedUpdate) segun el tipo.
fn speed_px(ty: u8) -> f32 {
    let v: f32 = if ty == ladybug::T_GROUND_FAST || ty == ladybug::T_BOUNCE_FAST { 525.0 } else { 405.0 };
    v / 60.0
}

/// Tick del Spawn: en ese Update la camara ya es la de la fila siguiente (K s+1); x = xMax + 50 y luego avanza a su
/// velocidad en cada FixedUpdate (el primero en el tick s+1) hasta la fila `r` en que BossCapture la encuentra.
fn spawn_tick(cam: &HashMap<u32, f32>, paused: &std::collections::HashSet<u32>, r: u32, x: f32, ty: u8) -> Option<u32> {
    let v = speed_px(ty);
    (r.saturating_sub(40)..r).find(|&s| {
        let n = (s + 1..r).filter(|t| !paused.contains(t)).count() as f32;
        !paused.contains(&s) && cam.get(&(s + 1)).is_some_and(|cx| (cx + HALF_W + 50.0 - v * n - x).abs() < 0.5)
    })
}

fn st_first(stats: &HashMap<String, (u32, u32, f32, f32, Option<u32>)>, k: &str) -> bool {
    stats.get(k).is_none_or(|s| s.2 < 999.0)
}

/// Fin del tick: nada de Steam queda para el siguiente.
pub(super) fn after_tick() {
    use crate::levels::tree::enemies::{LADYBUG_DAMAGE, LADYBUG_FATE, LADYBUG_SYNC, LADYBUG_VIEW};
    LADYBUG_SYNC.with(|c| *c.borrow_mut() = None);
    LADYBUG_DAMAGE.with(|c| *c.borrow_mut() = None);
    LADYBUG_VIEW.with(|c| c.set(None));
    LADYBUG_FATE.with(|c| *c.borrow_mut() = None);
    crate::levels::tree::enemies::PAUSE_END.with(|c| c.set(None));
}
