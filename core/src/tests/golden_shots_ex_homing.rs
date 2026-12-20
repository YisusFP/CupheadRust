//! EX del Homing contra shots de Steam (HomingProjectile EX: busqueda de blanco, giro y vida).
use super::golden_shots::Track;
use super::golden_shots_ex::*;
use crate::weapons::kinds::homing_ex;
use std::collections::BTreeMap;

pub(super) fn homing(name: &str, shots: &BTreeMap<i64, Track>, ctx: &Ctx, rep: &mut ExReport) {
    let mut volleys: BTreeMap<u32, Vec<&Track>> = BTreeMap::new();
    for t in tracks_of(shots, "Level_Weapon_Homing_Ex") {
        volleys.entry(t.rows[0].frame).or_default().push(t);
    }
    let starts: Vec<u32> = volleys.keys().copied().collect();
    for (vi, (&f0, tracks)) in volleys.iter().enumerate() {
        let stop = starts.get(vi + 1).copied();
        let aim = ex_aim(ctx, f0);
        let (sx, sy) = (tracks[0].rows[0].x, tracks[0].rows[0].y);
        let mut sims = homing_ex::fire_ex(sx, sy, aim);
        // hijo i de Rust <-> proyectil de Steam por su primer paso (la columna rot es la del sprite, no swirlLaunchRotation)
        let p1 = ctx.rows.get(&f0).copied().unwrap_or_default();
        let mut probe = sims;
        for h in probe.iter_mut() {
            homing_ex::step_swirl(h, (p1.cx, p1.cy), DT);
        }
        let mut pairs: Vec<(&Track, usize, bool)> = Vec::new();
        let mut used = [false; homing_ex::BULLET_COUNT];
        for t in tracks {
            let Some(r1) = row_at(t, f0 + 1) else { continue };
            let best = (0..homing_ex::BULLET_COUNT).filter(|&i| !used[i]).min_by(|&a, &b| {
                let da = (probe[a].x - r1.x).abs() + (probe[a].y - r1.y).abs();
                let db = (probe[b].x - r1.x).abs() + (probe[b].y - r1.y).abs();
                da.partial_cmp(&db).unwrap()
            });
            if let Some(i) = best {
                used[i] = true;
                pairs.push((t, i, false));
            }
        }
        rep.shots += pairs.len();
        // objetivo de cada proyectil: nombre y ultima posicion (hay varios colliders con el mismo nombre, p. ej.
        // dos CarrotHitbox;Veggies_Carrot_Homing a la vez: se sigue al mas cercano a donde estaba)
        let mut targets: Vec<Option<(String, f32, f32)>> = vec![None; homing_ex::BULLET_COUNT];
        let last = tracks.iter().map(|t| t.rows.last().unwrap().frame).max().unwrap();
        for f in f0 + 1..=last + 1 {
            if !ctx.paused.contains(&(f - 1)) {
                // player.center del FixedUpdate del proyectil: el motor del jugador aun no corrio (fila f-1);
                // en f4996 de 180243 el retroceso del EX (-3.83/cuadro) lo delata.
                let p = ctx.rows.get(&(f - 1)).copied().unwrap_or_default();
                let cam = ctx.cam.get(&f).copied().unwrap_or((0.0, 0.0, 360.0));
                let bosses = ctx.boss.get(&(f - 1)).cloned().unwrap_or_default();
                for (i, h) in sims.iter_mut().enumerate() {
                    if !h.active {
                        continue;
                    }
                    match h.state {
                        homing_ex::HomingState::Swirling => homing_ex::step_swirl(h, (p.cx, p.cy), DT),
                        homing_ex::HomingState::Homing => {
                            let tc = targets[i].as_ref().and_then(|(n, lx, ly)| {
                                bosses
                                    .iter()
                                    .filter(|b| &b.0 == n)
                                    .min_by(|a, b| {
                                        let da = (a.1 - lx).abs() + (a.2 - ly).abs();
                                        let db = (b.1 - lx).abs() + (b.2 - ly).abs();
                                        da.partial_cmp(&db).unwrap()
                                    })
                                    .map(|b| (b.1, b.2))
                            });
                            // si un enemigo menor seguido desaparece (zanahoria derribada) el mas cercano con su nombre
                            // queda lejos: target == null en Unity y deja de girar. Un jefe puede saltar >60 px al cambiar
                            // de cuadro de animacion (Steam flower 183742 f1962->f1963: +73.6 px en FlowerMan).
                            let tc = match (targets[i].as_ref(), tc) {
                                (Some(t), Some((x, y)))
                                    if t.0.contains("Carrot_Homing") && (x - t.1).abs() + (y - t.2).abs() > 60.0 =>
                                {
                                    None
                                }
                                _ => tc,
                            };
                            match (targets[i].as_mut(), tc) {
                                (Some(t), Some((x, y))) => {
                                    t.1 = x;
                                    t.2 = y;
                                }
                                _ => targets[i] = None,
                            }
                            homing_ex::step_homing(h, tc, cam, DT);
                        }
                    }
                    if Some(f) == stop && h.state == homing_ex::HomingState::Swirling {
                        let list: Vec<(f32, f32, f32, f32)> = bosses.iter().map(|b| (b.1, b.2, b.3, b.4)).collect();
                        homing_ex::stop_swirling(h, &list, cam);
                        targets[i] = h.target.map(|k| (bosses[k].0.clone(), bosses[k].1, bosses[k].2));
                    }
                }
            }
            for (t, i, done) in pairs.iter_mut() {
                if *done {
                    continue;
                }
                let h = &sims[*i];
                match row_at(t, f) {
                    Some(r) if r.dead => {
                        rep.impacts += 1;
                        *done = true;
                    }
                    Some(r) if !h.active => {
                        rep.errors.push(format!(
                            "{name} Chaser EX f{f}: Rust ya lo destruyo, Steam sigue en ({}, {})",
                            r.x, r.y
                        ));
                        *done = true;
                    }
                    Some(r) if !near(h.x, h.y, r) => {
                        rep.errors.push(format!(
                            "{name} Chaser EX f{f} (volea f{f0}, {:?}): esperado=({}, {}) actual=({}, {})",
                            h.state, r.x, r.y, h.x, h.y
                        ));
                        *done = true;
                    }
                    Some(_) => rep.frames_ok += 1,
                    None => {
                        if h.active && ctx.rows.contains_key(&f) {
                            rep.errors.push(format!(
                                "{name} Chaser EX f{f}: Steam ya lo destruyo, Rust sigue en ({}, {})",
                                h.x, h.y
                            ));
                        }
                        *done = true;
                    }
                }
            }
        }
    }
}
