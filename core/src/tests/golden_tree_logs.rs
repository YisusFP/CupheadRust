//! Treetop Trouble, LogHandler y troncos (Logstacker) en las filas de BossCapture. Los troncos no tienen nombre unico
//! (dos Logstocker_E en el mismo handler): cada fila se asigna al handler por su x y a su puesto en la pila (0 = abajo)
//! por el tipo (logOrder) y, entre repetidos, por la altura final de cada puesto. Las filas resultantes se llaman
//! "<handler> #<puesto>". De Steam se toma el azar (que tronco dispara en cada vuelta de shoot_cr) y el dano de las balas
//! (filas H del handler); lo demas lo simula Rust.
use crate::levels::tree::enemies::data::*;
use std::collections::HashMap;

/// Filas A (x, y, clip, normalizado) y B (cx, cy, hw, hh, enabled) de un tronco o handler.
pub(super) type RowA = (f32, f32, String, f32);
pub(super) type RowB = (f32, f32, f32, f32, bool);

#[derive(Default)]
pub(super) struct LogTrace {
    /// (fila, clave, A, B).
    pub rows: Vec<(u32, String, Option<RowA>, Option<RowB>)>,
    /// Dano de las balas a cada handler en el tick (fila H f -> tick f-1).
    pub dmg: HashMap<u32, [f32; LOG_HANDLERS.len()]>,
    /// (fila, handler, puesto, primer tick posible de su OnShoot): el tronco entra en su clip de ataque. Con transicion
    /// inmediata (A) el OnShoot fue en el tick anterior; con Has Exit Time (B, C) en algun tick desde la vuelta anterior
    /// de su idle.
    pub picks: Vec<(u32, usize, u8, u32)>,
    /// (fila, handler): el collider del handler deja de ser 1 x 1 (fin de drop_logs_cr).
    pub box_set: Vec<(u32, usize)>,
}

pub(super) fn key(h: usize, rank: usize) -> String {
    format!("{} #{rank}", LOG_HANDLERS[h].name)
}

fn handler_of(x: f32) -> Option<usize> {
    LOG_HANDLERS.iter().position(|d| (d.x - x).abs() < 1.0)
}

fn type_of(name: &str) -> Option<usize> {
    LOG_TYPES.iter().position(|t| t.name == name)
}

/// Altura final (transform.y) de cada puesto: drop_logs_cr apila desde la y del handler.
fn finals(h: usize) -> Vec<f32> {
    let d = &LOG_HANDLERS[h];
    let mut out = Vec::new();
    let mut y = d.y;
    for (i, &k) in d.order.iter().enumerate() {
        if i > 0 {
            y += LOG_TYPES[k as usize].size.1 / 2.0 + LOG_TYPES[d.order[i - 1] as usize].size.1 / 2.0;
        }
        out.push(y);
    }
    out
}

pub(super) fn parse(text: &str) -> LogTrace {
    let mut lt = LogTrace::default();
    let fin: Vec<Vec<f32>> = (0..LOG_HANDLERS.len()).map(finals).collect();
    // por fila: (handler, tipo) -> filas A y B en el orden del archivo
    let mut frame_a: HashMap<(usize, usize), Vec<RowA>> = HashMap::new();
    let mut frame_b: HashMap<(usize, usize), Vec<RowB>> = HashMap::new();
    let mut cur = u32::MAX;
    let mut last_clip: HashMap<(usize, usize), String> = HashMap::new();
    // fila en que el idle de cada tronco cruzo su ultima vuelta (o entro en el idle)
    let mut lap_row: HashMap<(usize, usize), (u32, i32)> = HashMap::new();
    let mut box_small = [false; LOG_HANDLERS.len()];
    let mut flush = |f: u32,
                     fa: &mut HashMap<(usize, usize), Vec<RowA>>,
                     fb: &mut HashMap<(usize, usize), Vec<RowB>>,
                     lt: &mut LogTrace| {
        for (h, d) in LOG_HANDLERS.iter().enumerate() {
            let mut taken = vec![false; d.order.len()];
            let mut assign: Vec<(usize, Option<RowA>, Option<RowB>)> = Vec::new();
            for t in 0..LOG_TYPES.len() {
                let a = fa.remove(&(h, t)).unwrap_or_default();
                let b = fb.remove(&(h, t)).unwrap_or_default();
                let n = a.len().max(b.len());
                let ranks: Vec<usize> = (0..d.order.len()).filter(|&r| d.order[r] as usize == t).collect();
                let mut items: Vec<(Option<RowA>, Option<RowB>)> =
                    (0..n).map(|k| (a.get(k).cloned(), b.get(k).copied())).collect();
                // primero los que ya estan en la altura final de un puesto, luego el resto en orden de puesto
                let mut left: Vec<usize> = Vec::new();
                for (k, it) in items.iter().enumerate() {
                    let y = it.0.as_ref().map(|a| a.1);
                    match ranks.iter().find(|&&r| !taken[r] && y.is_some_and(|y| (y - fin[h][r]).abs() < 0.5)) {
                        Some(&r) => {
                            taken[r] = true;
                            assign.push((r, it.0.clone(), it.1));
                        }
                        None => left.push(k),
                    }
                }
                for k in left {
                    if let Some(&r) = ranks.iter().find(|&&r| !taken[r]) {
                        taken[r] = true;
                        let it = std::mem::take(&mut items[k]);
                        assign.push((r, it.0, it.1));
                    }
                }
            }
            for (r, a, b) in assign {
                if let Some(a) = &a {
                    let prev = last_clip.insert((h, r), a.2.clone());
                    let lap = a.3.max(0.0) as i32;
                    if a.2.contains("attack") && prev.as_ref().is_some_and(|p| !p.contains("attack")) {
                        let immediate = LOG_TYPES[d.order[r] as usize].name == "Logstacker_A";
                        let lo = if immediate { f - 1 } else { lap_row.get(&(h, r)).map_or(f - 1, |x| x.0) };
                        lt.picks.push((f, h, r as u8, lo));
                    }
                    let e = lap_row.entry((h, r)).or_insert((f, lap));
                    if prev.as_deref() != Some(a.2.as_str()) || lap != e.1 {
                        *e = (f, lap);
                    }
                }
                lt.rows.push((f, key(h, r), a, b));
            }
        }
    };
    for line in text.lines() {
        let c: Vec<&str> = line.split(',').collect();
        if c.len() < 8 || !matches!(c[1], "A" | "B" | "H") {
            continue;
        }
        let Ok(f) = c[0].parse::<u32>() else { continue };
        if f != cur {
            if cur != u32::MAX {
                flush(cur, &mut frame_a, &mut frame_b, &mut lt);
            }
            cur = f;
        }
        let name = c[2].split(';').next().unwrap_or("");
        let num = |i: usize| c.get(i).and_then(|s| s.parse::<f32>().ok()).unwrap_or(0.0);
        if let Some(h) = LOG_HANDLERS.iter().position(|d| d.name == name) {
            match c[1] {
                "H" => lt.dmg.entry(f.saturating_sub(1)).or_insert([0.0; LOG_HANDLERS.len()])[h] += num(5),
                "B" => {
                    let small = num(5) <= 0.5;
                    if box_small[h] && !small {
                        lt.box_set.push((f, h));
                    }
                    box_small[h] = small;
                    lt.rows.push((f, name.to_string(), None, Some((num(3), num(4), num(5), num(6), c[7] == "1"))));
                }
                _ => {}
            }
            continue;
        }
        let (Some(t), Some(h)) = (type_of(name), handler_of(num(3))) else { continue };
        match c[1] {
            "A" => frame_a.entry((h, t)).or_default().push((
                num(3),
                num(4),
                c.get(8).map(|s| s.trim()).unwrap_or("").to_string(),
                num(6),
            )),
            "B" => frame_b.entry((h, t)).or_default().push((num(3), num(4), num(5), num(6), c[7] == "1")),
            _ => {}
        }
    }
    if cur != u32::MAX {
        flush(cur, &mut frame_a, &mut frame_b, &mut lt);
    }
    lt
}

/// Estado del arnes de los troncos dentro de golden_tree_enemies::Audit.
#[derive(Default)]
pub(super) struct LogAudit {
    pub dmg: HashMap<u32, [f32; LOG_HANDLERS.len()]>,
    pub picks: Vec<(u32, usize, u8, u32)>,
    pub box_set: Vec<(u32, usize)>,
    /// Falta alinear con Steam (inicio de la traza o reinicio del nivel).
    pub pending: bool,
    /// DamageMultiplier de las balas en esta vida: las filas H dan el dano sin multiplicar (DealDamage devuelve
    /// `damage`) y Heart / Twin Heart lo bajan un 5 / 10 %. Sale de la vida con que empieza (3 + healthIncrease): el
    /// jugador puede cambiar de amuleto en el mapa y volver (144823: vida 4 desde la fila 3120).
    pub mult: f32,
}

impl LogAudit {
    pub fn new(lt: &mut LogTrace) -> LogAudit {
        LogAudit {
            dmg: std::mem::take(&mut lt.dmg),
            picks: std::mem::take(&mut lt.picks),
            box_set: std::mem::take(&mut lt.box_set),
            pending: true,
            mult: 1.0,
        }
    }

    /// Antes del tick `frame`, con las filas de Steam: alinea drop_logs_cr (vueltas ya corridas, contadas desde la fila
    /// en que el collider de un handler deja de ser 1 x 1), el Animator de cada tronco y la cola de disparos.
    pub fn init(&mut self, frame: u32, state: &mut crate::types::GameState, a_row: impl Fn(u32, &str) -> Option<RowA>) {
        self.pending = false;
        self.mult = match state.hp {
            4 => 1.0 - 0.05,
            5 => 1.0 - 0.1,
            _ => 1.0,
        };
        let Some(&(r, h)) = self.box_set.iter().find(|(r, _)| *r > frame) else { return };
        let mut anims = Vec::new();
        for (hi, d) in LOG_HANDLERS.iter().enumerate() {
            for rank in 0..d.order.len() {
                if let Some(a) = a_row(frame, &key(hi, rank)) {
                    anims.push((hi, rank, a.2.clone(), a.3));
                }
            }
        }
        let mut q: [std::collections::VecDeque<(u8, u32)>; LOG_HANDLERS.len()] = Default::default();
        for &(_, hi, rank, lo) in self.picks.iter().filter(|p| p.0 > frame) {
            q[hi].push_back((rank, lo));
        }
        crate::levels::tree::enemies::harness_logs_init(state, h, r - frame, &anims);
        crate::levels::tree::enemies::LOG_PICKS.with(|c| *c.borrow_mut() = Some(q));
    }

    /// Dano de Steam a cada handler en el tick `frame`.
    pub fn damage(&self, frame: u32) -> [f32; LOG_HANDLERS.len()] {
        self.dmg.get(&frame).copied().unwrap_or([0.0; LOG_HANDLERS.len()]).map(|d| d * self.mult)
    }
}

/// Lo que Rust tiene en cada clave de fila: (clave, posicion, clip, collider). Un handler destruido o un tronco muerto
/// va sin collider (y lejos), asi una fila de Steam que siga ahi cuenta como error.
pub(super) fn rust_rows(
    state: &crate::types::GameState,
) -> Vec<(String, (f32, f32), &'static str, Option<(f32, f32, f32, f32)>)> {
    use crate::levels::tree::enemies::logs;
    let en = crate::levels::tree::enemies_ref(state);
    let mut out = Vec::new();
    for (hi, (h, d)) in en.handlers.iter().zip(LOG_HANDLERS.iter()).enumerate() {
        out.push((d.name.to_string(), (d.x, d.y), "", h.alive.then(|| logs::handler_box(h, d))));
        for rank in 0..d.order.len() {
            if h.alive && rank < h.n as usize {
                out.push((key(hi, rank), (d.x, h.logs[rank].y), logs::clip(h, rank), Some(logs::log_box(h, d, rank))));
            } else {
                out.push((key(hi, rank), (d.x, -1.0e5), "", None));
            }
        }
    }
    out
}
