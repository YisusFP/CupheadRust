//! Las olas de los mausoleos corriendo solas contra las de Steam (golden_mausoleum.rs hace lo contrario: las apariciones
//! salen de la grabacion).
use super::TraceGhost;
use crate::levels::mausoleum::props::Props;
use crate::levels::mausoleum::sim::MausoleumGame;
use crate::levels::mausoleum::{SPAWN_POSITIONS, game, game_ref};
use crate::tests::golden_master::parse::TraceRow;
use crate::types::*;

/// Las apariciones, solas: con el mismo sorteo de listas que tuvo Steam, main_pattern_cr debe sacar los mismos
/// fantasmas, por los mismos sitios y a la vez, y cambiar de ola cuando toca. Aqui los fantasmas mueren cuando
/// murieron en la grabacion.
/// Se compara la espera entre grupo y grupo en cuadros sin pausa, no el cuadro exacto: a las corrutinas de Steam cada
/// parry les quita 10 u 11 cuadros segun caiga, y eso se acumula. Al cambiar de ola puede saltar una revision entera.
pub(super) fn spawner(
    name: &str,
    mut st: Box<GameState>,
    props: &Props,
    ghosts: &[&TraceGhost],
    rows: &[TraceRow],
    lost: bool,
) -> Result<(), String> {
    let count = |s: &str| s.split(',').count() as u8;
    let clock = |f: u32| rows.iter().filter(|r| !r.paused && r.frame <= f).count() as i64;
    let mut from_row = 0;
    let mut born: Vec<u32> = Vec::new();
    let mut slots: Vec<usize> = Vec::new();
    for (wave, lists) in props.waves.iter().enumerate() {
        let mut best: Option<(u64, Box<GameState>, usize, Vec<u32>, Vec<usize>)> = None;
        let mut routes = Vec::new();
        let done = born.len();
        let late = |b: &[u32]| -> Vec<i64> {
            b.iter().zip(ghosts).skip(done).map(|(b, g)| clock(*b) - clock(g.born)).collect()
        };
        for type_main_idx in 0..lists.types.len() as u8 {
            for type_idx in 0..count(lists.types[type_main_idx as usize]) {
                for spawn_main_idx in 0..lists.spawns.len() as u8 {
                    for spawn_idx in 0..count(lists.spawns[spawn_main_idx as usize].0) {
                        let pick = |g: &mut MausoleumGame| {
                            (g.type_main_idx, g.type_idx) = (type_main_idx, type_idx);
                            (g.spawn_main_idx, g.spawn_idx) = (spawn_main_idx, spawn_idx);
                        };
                        if same_ghosts(&st, wave as u8, &pick, &ghosts[born.len()..], lost) {
                            routes.push((type_main_idx, type_idx, spawn_main_idx, spawn_idx));
                        }
                    }
                }
            }
        }
        let Some(&(tm, ti, sm, si)) = routes.first() else {
            return Err(format!("{name}: ningun sorteo de listas da la ola {} de Steam", wave + 1));
        };
        for delay_main_idx in 0..lists.delays.len() as u8 {
            for delay_idx in 0..count(lists.delays[delay_main_idx as usize]) {
                let mut s = copy(&st);
                let g = game(&mut s);
                (g.type_main_idx, g.type_idx, g.spawn_main_idx, g.spawn_idx) = (tm, ti, sm, si);
                (g.delay_main_idx, g.delay_idx) = (delay_main_idx, delay_idx);
                let (mut b, mut k) = (born.clone(), slots.clone());
                let end = run_wave(&mut s, wave as u8, ghosts, &rows[from_row..], &mut b, &mut k) + from_row;
                let off = late(&b).windows(2).map(|w| w[0].abs_diff(w[1])).max().unwrap_or(u64::MAX);
                if best.as_ref().is_none_or(|x| off < x.0) {
                    best = Some((off, s, end, b, k));
                }
            }
        }
        let (off, s, end, b, k) = best.unwrap();
        let late = late(&b);
        std::println!("  ola {}: {} fantasmas que salen solos; retraso acumulado: {late:?}", wave + 1, late.len());
        let whole = wave < 2 || !lost;
        if off > 2 || (whole && late.len() < props.ghost_count as usize) || late[0].abs() > 20 {
            return Err(format!(
                "{name}: ola {}: Rust {b:?} contra Steam {:?}",
                wave + 1,
                ghosts.iter().map(|g| g.born).collect::<Vec<_>>()
            ));
        }
        (st, from_row, born, slots) = (s, end, b, k);
    }
    if born.len() != ghosts.len() || game_ref(&st).won == lost {
        return Err(format!(
            "{name}: salieron {} fantasmas de {} (ganado: {})",
            born.len(),
            ghosts.len(),
            game_ref(&st).won
        ));
    }
    if !lost {
        std::println!("  gana solo en {}", rows[from_row.min(rows.len()) - 1].frame);
    }
    Ok(())
}

/// `GameState` son datos planos: se puede copiar por bytes.
fn copy(st: &GameState) -> Box<GameState> {
    Box::new(unsafe { core::ptr::read(st) })
}

/// Saca la ola entera sin esperas y mira si coincide con lo que grabo Steam.
fn same_ghosts(st: &GameState, wave: u8, pick: &dyn Fn(&mut MausoleumGame), want: &[&TraceGhost], lost: bool) -> bool {
    let mut s = copy(st);
    s.hp = 3;
    pick(game(&mut s));
    for (n, t) in want.iter().enumerate() {
        let g = game(&mut s);
        if !g.ghosts.iter().any(|x| x.active) {
            if g.spawn_counter >= g.props().ghost_count && g.repeat == 0 {
                return true;
            }
            g.next_t = 0.0;
            crate::levels::mausoleum::update(&mut s, 1e-6);
            let together = want[n..].iter().take_while(|o| o.born == t.born).count();
            if game_ref(&s).ghosts.iter().filter(|x| x.active).count() != together {
                return false;
            }
        }
        let g = game(&mut s);
        let Some(got) = g.ghosts.iter_mut().find(|x| x.active) else { return false };
        let at = SPAWN_POSITIONS[t.root()];
        if g.wave != wave || got.kind != t.kind || (got.x - at.0).hypot(got.y - at.1) > 8.0 {
            return false;
        }
        got.active = false;
    }
    let g = game_ref(&s);
    let whole = g.spawn_counter >= g.props().ghost_count && g.repeat == 0;
    (whole || (lost && wave == 2)) && !g.ghosts.iter().any(|x| x.active)
}

/// Corre la ola hasta que empieza la siguiente (o se gana). Devuelve cuantas filas gasto.
fn run_wave(
    st: &mut GameState,
    wave: u8,
    ghosts: &[&TraceGhost],
    rows: &[TraceRow],
    born: &mut Vec<u32>,
    slots: &mut Vec<usize>,
) -> usize {
    for (n, row) in rows.iter().enumerate() {
        for (i, k) in slots.iter_mut().enumerate() {
            if *k != usize::MAX && ghosts[i].until <= row.frame {
                game(st).ghosts[*k].active = false;
                *k = usize::MAX;
            }
        }
        if row.paused {
            continue;
        }
        crate::levels::mausoleum::update(st, row.dt);
        let g = game_ref(st);
        for k in 0..g.ghosts.len() {
            if g.ghosts[k].active && !slots.contains(&k) && born.len() < ghosts.len() {
                born.push(row.frame);
                slots.push(k);
            }
        }
        if g.wave != wave || g.won {
            return n + 1;
        }
    }
    rows.len()
}
