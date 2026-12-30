//! replay_once: reproduce una traza de Steam cuadro a cuadro contra el core y compara cada fila.
use super::*;

/// Reproduce la traza; en trazas de avion sin `super_meter` repite con la barra deducida (ver golden_blimp.rs).
/// Con `ev` (eventos reales de <traza>_ev.csv) el disparo del EX se toma del evento grabado (golden_ev.rs).
pub(super) fn replay_trace_ev(
    name: &str,
    csv: &str,
    moon: &mut Vec<AuditSample>,
    ev: Option<&ev_gm::ExEvents>,
) -> Result<usize, String> {
    let mut fixes: Vec<blimp_gm::MeterFix> = Vec::new();
    loop {
        moon.clear();
        match replay_once(name, csv, moon, &fixes, ev) {
            Ok(n) => {
                if !fixes.is_empty() {
                    std::println!("  {name}: barra deducida en las pulsaciones EX {fixes:?} (traza sin super_meter)");
                }
                return Ok(n);
            }
            Err((_, Some(fix))) if !fixes.contains(&fix) && fixes.len() < 8 => fixes.push(fix),
            Err((msg, _)) => return Err(msg),
        }
    }
}

pub(super) fn replay_once(
    name: &str,
    csv: &str,
    moon: &mut Vec<AuditSample>,
    fixes: &[blimp_gm::MeterFix],
    ev: Option<&ev_gm::ExEvents>,
) -> Result<usize, (String, Option<blimp_gm::MeterFix>)> {
    let (meta, rows) = parse_trace(csv).map_err(|e| (e, None))?;
    if meta.level_id == house_gm::LEVEL_HOUSE_TRACE {
        return house_gm::replay(name, &meta, &rows).map_err(|e| (e, None));
    }
    if meta.level_id == LEVEL_MAUSOLEUM {
        let path = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces").join(name);
        return mausoleum_gm::replay(name, &path, &meta, &rows).map_err(|e| (e, None));
    }
    let _assist = ev_gm::Reset;
    let _fan_assist = frogs_gm::Reset;
    let _span_assist = frogs_sync_gm::Reset;
    let _blimp_sync = blimp_sync_gm::Reset;
    let _devil_assist = devil_gm::Reset;
    let _slime_assist = slime_gm::Reset;
    let _flower_assist = flower_sync_gm::Reset;
    let _devil_sync = devil_sync_gm::Reset;
    let trace_path = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces").join(name);
    let fan = frogs_gm::load(&trace_path);
    frogs_gm::set_slots(fan.as_ref());
    frogs_sync_gm::load(&trace_path);
    blimp_sync_gm::load(&trace_path);
    let devil_sync = devil_gm::load(&trace_path, &meta);
    slime_gm::load(&trace_path, &meta);
    flower_sync_gm::load(&trace_path, &meta);
    devil_sync_gm::load(&trace_path, &meta);
    let slime_restarts = slime_gm::restarts(&trace_path, &meta);
    let spins = supers_gm::load_spins(&trace_path);
    let mut ev_notes: Vec<String> = Vec::new();
    let meter_known = rows.iter().any(|r| r.super_meter.is_some());
    let mut ex_log = blimp_gm::ExLog::default();
    let blimp_sync = meta.level_id == LEVEL_BLIMP && !meta.check_boss;
    let mut prev_pbox: Option<PlayerBox> = None;
    let mut state = init_state_for_trace(&meta);
    frogs_sync_gm::align_intro(&trace_path, &mut state);
    flower_gm::preroll_from_av(&trace_path, &meta, &mut state, 0);
    forest_gm::preroll_from_av(&trace_path, &meta, &mut state);
    let av_enemies = forest_en::load(&trace_path, &meta);
    forest_en::preroll(&av_enemies, &meta, &mut state);
    forest_en::sync_lobbers(&trace_path, &meta, &mut state);
    let mut en_audit = forest_en::Audit::default();
    let mut mountain = mountain_gm::Absorb::default();
    let maker_death = forest_en::maker_death_frame(&trace_path, &meta);
    let mut maker_notes: Vec<String> = Vec::new();
    let av_plats = flower_gm::load_av_plats(&trace_path, &meta);
    let av_movers = forest_gm::load_av_movers(&trace_path, &meta);
    let tree_sync = tree_gm::load(&trace_path, &meta);
    let tree_cam = tree_gm::load_cam(&trace_path, &meta);
    let mut tree_audit = tree_en::load(&trace_path, &meta);
    let audit = std::env::var_os("CUPHEAD_AUDIT").is_some();
    let mut live = live_gm::load(&trace_path);
    let mut sfx_tally = sfx_gm::Tally::default();
    let mut poses = pose_gm::Tally::load(&trace_path);
    if let Some(l) = &live {
        live_gm::apply_init(l, &mut state);
    }
    devil_gm::apply_init(&devil_sync, &mut state);
    let mut elapsed = 0.0f32;
    let mut prev_paused = false;
    // Pausa de parry en curso: al reanudar, los proyectiles del jugador pierden un cuadro (ver abajo).
    let mut parry_pause = false;
    let mut prev_shrunk = check::plane_shrunk(&meta, &state);
    let mut prev_meter: Option<f32> = meta.super_meter;

    let mut restarts: Vec<u32> = Vec::new();
    let mut prev_wind = false;
    let mut prev_flower_plat = false;
    let mut prev_devil_plat = -1i8;
    for (i, row) in rows.iter().enumerate() {
        // Retry dentro de la misma grabacion (el grabador 1.1.0 seguia escribiendo): la vida del jefe solo baja
        // durante una pelea, asi que si sube la fila empieza un intento nuevo y se reproduce como tramo propio
        // desde su posicion (155411 f2935: boss_hp 361.99 -> 1200, hp 1 -> 3, frame_count 15026 -> 15380).
        let boss_reset =
            matches!((row.boss_hp, rows[i.saturating_sub(1)].boss_hp), (Some(b), Some(pb)) if b > pb + 1.0);
        let hp_reset = matches!((row.hp, rows[i.saturating_sub(1)].hp), (Some(h), Some(ph)) if h > ph);
        // (sin repetir un reinicio que boss_hp/hp ya marcaron en las filas anteriores: 185838 f1778)
        let slime_restart = slime_restarts.contains(&row.frame) && !restarts.last().is_some_and(|&r| row.frame < r + 5);
        if i > 0 && (boss_reset || hp_reset || slime_restart) {
            let seg = TraceMeta {
                start_x: meta.start_x.or(Some(row.x)),
                start_y: meta.start_y.or(Some(row.y)),
                start_hp: row.hp,
                super_meter: row.super_meter.or(Some(0.0)),
                ..meta
            };
            state = init_state_for_trace(&seg);
            flower_gm::preroll_from_av(&trace_path, &meta, &mut state, row.frame);
            prev_paused = false;
            prev_shrunk = check::plane_shrunk(&meta, &state);
            prev_pbox = None;
            prev_meter = row.super_meter;
            prev_flower_plat = false;
            tree_audit.restart();
            restarts.push(row.frame);
        }
        elapsed += row.dt;
        // slime/frogs: la vida de Steam entra antes de la pausa del KO para que el cuadro de K.O. no se congele
        // dos veces (Steam frogs 181003 f4870 cae de 80.93 a 68.03 antes de la pausa de 70 cuadros).
        let prev_boss = if i > 0 && !boss_reset { rows[i - 1].boss_hp } else { None };
        slime_gm::before_tick(&meta, &mut state, row.frame, prev_boss);
        frogs_gm::sync_boss_hp(&meta, &mut state, row);
        flower_sync_gm::set_frame(&meta, row.frame);
        devil_sync_gm::set_frame(&meta, row.frame);
        // LevelEnd.win_cr: PauseManager.Pause() mientras corre la tarjeta KNOCKOUT (WIN_KO_LEN). El grabador
        // no escribe filas con CupheadTime.FixedDelta == 0, asi que esos frames no estan en la traza.
        while state.level_won && state.win_timer < WIN_KO_LEN {
            game_update(&mut state, &super::super::empty_input(), row.dt);
        }
        // Super Art II y III: igual, la intro va en pausa y no tiene filas.
        while crate::weapons::loadout::super_world_paused(&state) {
            game_update(&mut state, &super::super::empty_input(), row.dt);
        }
        if meta.level_id == LEVEL_BLIMP {
            super_gm::run_explosion(&mut state, row);
        }
        flower_gm::sync_boss_hp(&meta, &mut state, row);
        // En slime con check_boss=0, no dejes que la Lapida muera en Rust por un tiro cargado mientras Steam
        // siga con boss_hp > 0 (si level_won=true, player/ex.rs bloquea el EX: Steam slime 173144 f3561-3562).
        if meta.level_id == LEVEL_SLIME
            && !meta.check_boss
            && row.boss_hp.is_some_and(|b| b > 0.0)
            && state.slime.mode == crate::levels::slime::MODE_TOMB
        {
            state.enemy.hp = state.enemy.hp.max(200.0);
        }
        // con boss_hp > 0 (si level_won=true, player.rs bloquea el EX como en 215735/215912).
        if meta.level_id == LEVEL_VEGGIES
            && !meta.check_boss
            && row.boss_hp.is_some_and(|b| b > 0.0)
            && state.enemy.phase == 2
        {
            state.enemy.hp = state.enemy.hp.max(200.0);
        }
        // check_boss=0: boss_hp es la vida total del Root Pack (VeggiesLevel.Start: Papa + Cebolla + Zanahoria). Mientras
        // la fase actual siga viva en Steam, Rust usa la misma vida al empezar el cuadro (la fila anterior: la fila del
        // cuadro ya trae sus golpes). Si no, un golpe de diferencia la mata antes (180243 f4189: la Papa; 180552 f3968:
        // la Cebolla ya en onion_die con el collider apagado y Rust la sigue golpeando).
        if meta.level_id == LEVEL_VEGGIES
            && !meta.check_boss
            && state.enemy.anim_id != 5
            && let Some(b) = rows[i.saturating_sub(1)].boss_hp
        {
            let d = state.difficulty.min(DIFF_HARD);
            let onion = if d == DIFF_EASY { 0.0 } else { crate::levels::veggies::onion::props(d).hp };
            let carrot = crate::levels::veggies::carrot::props(d).hp;
            let later = match state.enemy.phase {
                0 => onion + carrot,
                1 => carrot,
                // La Zanahoria (fase final) no se sincroniza: su vida en Steam sigue reglas propias (180758 baja).
                _ => -1.0,
            };
            // VeggiesLevelOnion: el primer golpe solo pone SadStart (no resta health) pero si baja el boss_hp de Steam
            // (180243: boss_hp 474.23 < 475 de la Zanahoria con la Cebolla viva hasta el golpe de f6283).
            let bonus = if state.enemy.phase == 1 && !state.veggies.onion_passive {
                live.as_ref().map_or(0.0, |l| l.onion_first_hit)
            } else {
                0.0
            };
            if later >= 0.0
                && b + bonus > later
                && !(state.enemy.phase == 1
                    && (state.enemy.anim_id == 7
                        || state.veggies.onion_happy_timer >= crate::levels::veggies::onion::HAPPY_TIME))
            {
                state.enemy.hp = b + bonus - later;
            }
        }
        if blimp_sync {
            // El grabador escribe la fila en el postfix de PlanePlayerMotor.FixedUpdate, antes de las colisiones
            // del frame: boss_hp es la vida al empezar el frame. Rust aplica despues sus propios impactos.
            blimp_gm::sync_boss_hp(&mut state, row.boss_hp);
        }
        // En trazas puras de fisica del jugador (check_boss=0), evita falsos impactos/parry de balas del jefe si Steam no recibio dano.
        if !meta.check_boss {
            if row.hp == Some(state.hp) {
                state.invuln_timer = 1.0;
                if meta.level_id == LEVEL_BLIMP {
                    let cur_hp = state.hp;
                    let g = crate::levels::blimp::game(&mut state);
                    g.plane.status.revive(cur_hp);
                    for sh in &mut g.shots {
                        sh.active = false;
                    }
                }
            } else if meta.level_id != LEVEL_BLIMP && state.hp > 0 && row.hp == Some(state.hp - 1) {
                // El golpe registrado ya afecto al motor de esta fila. Reproduce el evento,
                // dejando que la simulacion calcule el desplazamiento y la caja.
                let hit_dir = -state.facing;
                crate::combat::apply_player_hit(&mut state, hit_dir);
            }
            if row.parry_hit && (row.paused || !prev_paused) {
                if meta.level_id == LEVEL_BLIMP {
                    state.hitstop_timer = HITSTOP_TIME;
                    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
                    crate::levels::blimp::game(&mut state).plane.parry_hit();
                } else {
                    if meta.level_id == LEVEL_FROGS {
                        crate::levels::frogs::parry_from_trace(&mut state);
                    }
                    // El parry de Steam ocurre en el FixedUpdate despues de que los proyectiles del jugador ya se
                    // movieron (180758 f324: las balas avanzan una vez y se congelan f325-f335); en el juego Rust
                    // do_parry corre dentro de game_update, despues de mover las balas.
                    if !row.paused || !prev_paused {
                        // fireWeapon_cr (WaitForFixedUpdate) ya ve la pausa con FixedDelta 0: no avanza, pero puede
                        // disparar si ya estaba listo (180758: f321 -> f341 tras el parry de f324; disparo en f1301).
                        let t = crate::weapons::loadout::ws(&mut state).fire.t;
                        crate::weapons::loadout::ws(&mut state).coroutine_paused = true;
                        crate::weapons::update_player_bullets(&mut state, row.dt);
                        crate::weapons::update_ex_bullets(&mut state, row.dt);
                        crate::weapons::loadout::ws(&mut state).coroutine_paused = false;
                        crate::weapons::loadout::ws(&mut state).fire.t = t;
                        crate::weapons::loadout::fire_on_pause_frame(&mut state, &row.input);
                        parry_pause = true;
                    }
                    let (x, y) = (state.x, state.y);
                    crate::levels::common::do_parry(&mut state, x, y);
                }
            } else if row.paused {
                if state.hitstop_timer <= 0.0 {
                    state.hitstop_timer = row.dt;
                }
            } else {
                state.hitstop_timer = 0.0;
            }
            if let Some(sm) = row.super_meter {
                state.super_meter = sm;
            }
        }
        // Golpe real recibido en Steam (hp baja en la traza): se reproduce antes de game_update para
        // reproducir el mismo frame donde PlayerDamageReceiver ya activo damageStun antes del motor.
        if !meta.check_boss
            && meta.level_id == LEVEL_BLIMP
            && let Some(exp_hp) = row.hp
            && exp_hp < state.hp
        {
            let g = crate::levels::blimp::game(&mut state);
            g.plane.status.clear_invulnerable();
            g.plane.hit();
            state.hp = g.plane.status.health;
            blimp_gm::set_stun_frames(&mut state, blimp_gm::stun_frames(&rows, i), row.dt);
        }
        if blimp_sync && blimp_gm::ending_hit(&mut state, prev_pbox.as_ref(), row) {
            blimp_gm::set_stun_frames(&mut state, blimp_gm::stun_frames(&rows, i), row.dt);
        }
        if blimp_sync && !meter_known {
            blimp_gm::apply_meter_fixes(&mut state, fixes, i);
        }
        if meta.level_id == LEVEL_BLIMP && super_gm::super_pressed(prev_meter, row) {
            super_gm::press_super(&mut state, row, prev_meter.unwrap_or(SUPER_METER_MAX));
        }
        if blimp_sync {
            super_gm::sync_shake(&mut state, row);
        }
        // Super Art I (PauseManager.Pause durante todo el rayo -> 0 filas grabadas entre StartSuper y DoPostSuperHop):
        // al reanudar, super_meter cae de >=50 a <15. Las trazas con `# super=` de la II o la III lo hacen solas.
        if !meta.check_boss
            && matches!(meta.super_art, SUPER_NONE | SUPER_BEAM)
            && meta.level_id != LEVEL_BLIMP
            && i > 0
            && !boss_reset
            && !hp_reset
            && prev_meter.is_some_and(|m| m >= SUPER_METER_MAX - 0.1)
            && row.super_meter.is_some_and(|m| m < 15.0)
            && ev.is_none_or(|e| !e.start.contains(&row.frame) && !e.start.contains(&rows[i - 1].frame))
        {
            state.grounded = false;
            state.y_norm = SUPER_KNOCK_UP;
            state.ex_timer = 0.0;
            state.ex_fired = false;
            state.ex_recoil = 0;
            state.buffered_input = 0;
            state.buffer_timer = INPUT_BUFFER_TIME;
            state.parry_ready = true;
            state.air_dash_used = false;
            state.jump_holding = false;
        }
        let meter_before = state.super_meter;
        let was_in_ex = state.ex_timer > 0.0;
        ev_gm::set_fire(ev, row.frame);
        supers_gm::set_frame(&spins, row.frame);
        frogs_gm::set_fan(fan.as_ref(), row.frame);
        frogs_sync_gm::set_frame(row.frame);
        blimp_sync_gm::set_frame(row.frame);
        flower_gm::absorb_plat_drift(&av_plats, &mut state, row);
        let forest_parent = forest_gm::parent_before(&state);
        let forest_pits = crate::levels::forest::pit_hits(&state);
        // veggies con check_boss=0: el patron de la Papa/Cebolla corre con el reloj de Update de Steam (Time.deltaTime)
        // y deriva 1-2 cuadros por serie respecto a Rust; una bala rosa desfasada daria un parry que Steam no
        // tuvo (20261204_180552 f882). Igual que la invulnerabilidad de abajo, sin parry real grabado no hay parry.
        let hide_parry =
            (meta.level_id == LEVEL_VEGGIES || meta.level_id == LEVEL_DEVIL) && !meta.check_boss && !row.parry_hit;
        let mut parry_mask = 0u64;
        if hide_parry {
            for (k, eb) in state.enemy_bullets.iter_mut().enumerate() {
                if eb.active && eb.parryable && k < 64 {
                    parry_mask |= 1 << k;
                    eb.parryable = false;
                }
            }
        }
        let mut devil_parry_mask = 0u32;
        if meta.level_id == LEVEL_DEVIL && !meta.check_boss && !row.parry_hit {
            for (k, fl) in state.devil.flames.iter_mut().enumerate() {
                if fl.active && fl.parryable {
                    devil_parry_mask |= 1 << k;
                    fl.parryable = false;
                }
            }
            for (k, h) in state.devil.hazards.iter_mut().enumerate() {
                if h.active && h.parryable {
                    devil_parry_mask |= 1 << (8 + k);
                    h.parryable = false;
                }
            }
        }
        if let Some(l) = &live {
            live_gm::sync_slot(l, &mut state, row.frame, &meta);
            mountain_gm::sync_pit(&mut state, row.frame.checked_sub(1).and_then(|f| l.cam_k.get(&f)));
        }
        devil_gm::before_tick(&devil_sync, &mut state, row, i > 0 && boss_reset, i > 0 && hp_reset);
        // ...y en el primer cuadro sin pausa el motor ya corre pero las balas todavia no (Steam 180758: balas
        // quietas f325-f335, jugador quieto f324-f334): el cuadro que se adelantaron en el parry se descuenta aqui.
        if parry_pause && !row.paused && prev_paused {
            crate::weapons::SKIP_PLAYER_SHOTS.with(|c| c.set(true));
            parry_pause = false;
        }
        forest_en::sync_maker(maker_death, &mut state, row.frame, &mut maker_notes);
        crate::levels::forest::enemies::PARRY_FROM_TRACE
            .with(|c| c.set(meta.level_id == LEVEL_FOREST && !meta.check_boss));
        crate::levels::tree::enemies::PARRY_FROM_TRACE.with(|c| c.set(meta.level_id == LEVEL_TREE));
        crate::levels::pirate::PARRY_FROM_TRACE.with(|c| c.set(meta.level_id == LEVEL_PIRATE && !meta.check_boss));
        tree_gm::sync_cam(&tree_cam, row.frame, &mut state);
        tree_gm::set_frame(&tree_sync, row.frame, &state);
        tree_audit.before_tick(row.frame, row.paused, &mut state);
        game_update(&mut state, &row.input, row.dt);
        tree_audit.after_tick();
        crate::levels::tree::enemies::UPDATES.with(|c| c.set((-1, 0.0)));
        crate::levels::tree::enemies::PAUSE_FRAMES.with(|c| c.set(-1));
        crate::levels::tree::enemies::BEETLE_SYNC.with(|c| c.set(None));
        tree_gm::clear();
        tree_gm::check_cam(&tree_cam, row.frame, &state);
        tree_gm::debug(row.frame, &state);
        tree_audit.record(row.frame, &state);
        crate::levels::forest::enemies::PARRY_FROM_TRACE.with(|c| c.set(false));
        crate::levels::tree::enemies::PARRY_FROM_TRACE.with(|c| c.set(false));
        crate::levels::pirate::PARRY_FROM_TRACE.with(|c| c.set(false));
        if let Some(l) = live.as_mut() {
            live_gm::compare(l, &state, row.frame, audit.then_some(name));
        }
        // Solo lectura, tras el tick y antes de las correcciones de fin de cuadro.
        if audit {
            let f = row.frame;
            match trace_level(name) {
                "slime" => {
                    let sl = &state.slime;
                    let (id, t) = if sl.mode == crate::levels::slime::MODE_TOMB && sl.tomb_smash_timer > 0.0 {
                        (crate::levels::slime::A_TOMB_SMASH, sl.tomb_smash_timer)
                    } else {
                        (sl.anim, sl.anim_time)
                    };
                    println!("GM_BOSS {name} {f} {} {id} {t}", sl.mode);
                }
                "veggies" => println!("GM_BOSS {name} {f} {} {} {}", state.enemy.phase, state.enemy.anim_id, state.enemy.anim_time),
                _ => {}
            }
            boss_audit_gm::print(trace_level(name), name, f, &state);
        }
        sfx_tally.record(&state);
        supers_gm::record(row, &state);
        poses.record(row.frame, &mut state);
        for (k, eb) in state.enemy_bullets.iter_mut().enumerate() {
            if k < 64 && parry_mask & (1 << k) != 0 && eb.active {
                eb.parryable = true;
            }
        }
        if devil_parry_mask != 0 {
            for (k, fl) in state.devil.flames.iter_mut().enumerate() {
                if devil_parry_mask & (1 << k) != 0 && fl.active {
                    fl.parryable = true;
                }
            }
            for (k, h) in state.devil.hazards.iter_mut().enumerate() {
                if devil_parry_mask & (1 << (8 + k)) != 0 && h.active {
                    h.parryable = true;
                }
            }
        }
        if let Some(e) = ev {
            ev_gm::audit(e, row.frame, was_in_ex, &state, &mut ev_notes);
        }
        ex_log.record(row, i, meter_before, state.super_meter);
        if blimp_sync {
            moon.push((row.frame, blimp_gm::moon_circle(&state), row.b_box, super_gm::boss_hits(&state)));
        }

        let wind = frogs_gm::wind_now(&state);
        frogs_gm::absorb_fan_jitter(&meta, &mut state, row, wind, prev_wind);
        flower_gm::absorb_plat_jitter(&meta, &mut state, row, prev_flower_plat);
        devil_gm::absorb_plat_jitter(&devil_sync, &meta, &mut state, row, prev_devil_plat);
        forest_gm::absorb_drag_jitter(&mut state, row, forest_parent);
        forest_gm::absorb_pit_shake(&mut state, row, forest_pits);
        forest_gm::absorb_mover_drift(&av_movers, &mut state, row);
        mountain.absorb(&meta, &mut state, row);
        en_audit.record(&av_enemies, &state, row.frame);
        forest_en::absorb_spikers(&av_enemies, &mut state, row.frame);
        prev_wind = wind;
        prev_flower_plat = flower_gm::on_plat_now(&state);
        prev_devil_plat = devil_gm::on_plat_now(&state);
        let errs = check::compare(&meta, &state, row, prev_shrunk);
        if !errs.is_empty() {
            let fix = if blimp_sync && !meter_known { blimp_gm::meter_fix_for(&state, row, i, &ex_log) } else { None };
            let msg = check::divergence(name, elapsed, &meta, &state, row, &errs);
            if let Some(l) = &live {
                live_gm::report(name, l);
            }
            en_audit.report(name);
            tree_audit.report(name);
            return Err((msg, fix));
        }
        prev_paused = row.paused;
        prev_shrunk = check::plane_shrunk(&meta, &state);
        prev_pbox = row.p_box;
        prev_meter = row.super_meter.or(prev_meter);
        if blimp_sync {
            // Golpe de Steam durante la cuenta del super (despues del motor de esta fila).
            super_gm::super_hit(&mut state, &rows, i);
        }
    }
    for n in &ev_notes {
        std::println!("  {name}: eventos: {n}");
    }
    for f in &restarts {
        std::println!("  {name}: reinicio del nivel en la fila {f}; el resto se reproduce como intento nuevo");
    }
    if let Some(l) = &live {
        live_gm::report(name, l);
        let bad = sfx_tally.report(name, &trace_path);
        if !bad.is_empty() {
            return Err((format!("{name}: paridad de audio de armas: {}", bad.join(", ")), None));
        }
    }
    if poses.total >= 60 {
        std::println!(
            "  {name}: Animator del jugador {} de {} cuadros ({} al mismo tiempo del clip, {} empates)",
            poses.same, poses.total, poses.in_time, poses.ties
        );
        poses.dump(name);
        // 95 % en total; la peor traza, 89 %. Lo que falta es un cuadro de mas o de menos en los cambios, porque Steam
        // mueve el Animator al ritmo de dibujo, y los tiros del Peashooter que caen al otro lado de ese cuadro.
        if (poses.same as f32) < poses.total as f32 * 0.75 {
            return Err((format!("{name}: Animator del jugador {} de {} cuadros", poses.same, poses.total), None));
        }
    }
    mountain.report(name);
    en_audit.report(name);
    tree_audit.report(name);
    tree_audit.verdict(name).map_err(|e| (e, None))?;
    for n in &maker_notes {
        std::println!("  {name}: {n}");
    }
    Ok(rows.len())
}
