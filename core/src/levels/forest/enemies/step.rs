//! Paso de todos los enemigos del bosque en un Update (corrutinas, balas, dano y contacto con el jugador).
use super::*;

#[allow(clippy::too_many_arguments)]
pub(crate) fn step(
    en: &mut Enemies,
    g: &ForestGame,
    pc: (f32, f32),
    px: f32,
    py: f32,
    alive: bool,
    fight: bool,
    dt: f32,
) {
    let cam = g.cam;
    let before = sfx_snapshot(en);

    // --- FixedUpdate y WaitForFixedUpdate ---
    for e in en.ground.iter_mut().filter(|e| e.active) {
        fixed(e, g, dt, pc.0, &en.mover_prev);
    }
    for e in en.ground.iter_mut().filter(|e| e.active && !e.melted) {
        jump_triggers(e); // OnTriggerEnter2D tras el paso de fisica
    }
    acorns_fixed(&mut en.acorns, &mut en.propellers, pc, dt);
    for k in 0..MAX_SHOTS {
        let p = &mut en.shots[k];
        if !p.active {
            continue;
        }
        shot_fixed(p, dt);
        if p.kind == SH_LOBBER && lobber_hits_ground(p, g) {
            let (x, y) = (p.x, p.y);
            p.active = false;
            if let Some(e) = en.explosions.iter_mut().find(|e| !e.active) {
                *e = Explosion { active: true, x, y, t: 0.0 };
                en.sfx |= view::SFX_LOBBER_EXPLODE;
            }
        }
    }
    for (i, c) in en.chompers.iter_mut().enumerate() {
        if c.alive && c.mv != 0 && c.mv != 2 {
            step_move(c, i, dt);
        }
    }

    // --- Update ---
    if fight && !en.level_started {
        // Level.OnLevelStartEvent: StartWithCondition(LevelStart) -> startWithCondition_cr (WaitForSeconds(_startDelay))
        en.level_started = true;
        en.level_t = 0.0;
    }
    if en.level_started {
        let t0 = en.level_t;
        en.level_t += dt;
        let t1 = en.level_t;
        // WaitForSeconds(delay) de startWithCondition_cr: ceil(delay / dt) cuadros + 1
        let due = |delay: f32| -> bool {
            let n = if delay > 0.0 { crate::math::ceilf(delay / dt) } else { 0.0 } + 1.0;
            let at = n * dt;
            t0 < at - 1e-4 && t1 >= at - 1e-4
        };
        if due(0.0) {
            maker_start(&mut en.maker, &mut en.rng);
            for l in en.lobbers.iter_mut() {
                shooter::on_start(l, SH_LOBBER, &mut en.rng);
            }
            for m in en.mushrooms.iter_mut() {
                shooter::on_start(m, SH_MUSHROOM, &mut en.rng);
            }
            for s in en.spikers.iter_mut() {
                s.started = true;
            }
        }
        for (c, d) in en.chompers.iter_mut().zip(CHOMPERS.iter()) {
            if !c.started && due(d.start_delay) {
                chomper::on_start(c);
            }
        }
    }
    maker_step(&mut en.maker, &mut en.acorns, pc, px, alive, &cam, &mut en.rng, dt);
    if en.acorn_sp.step(&ACORN_SPAWNER, pc, &mut en.rng, dt) {
        let (mut lr, mut yi) = (en.acorn_sp.idx, en.acorn_sp.idx2);
        spawner_spawn(&mut lr, &mut yi, &mut en.acorns, &cam, pc, dt);
        en.acorn_sp.idx = lr;
        en.acorn_sp.idx2 = yi;
    }
    acorns_update(&mut en.acorns, &mut en.propellers, &cam, pc, dt);

    for e in en.ground.iter_mut().filter(|e| e.active) {
        if e.kill_in > 0 {
            e.active = false; // FrameDelayedCallback(Kill, 1)
            continue;
        }
        render_checks(e, &cam);
        step_co(e, &mut en.rng, dt);
    }
    for k in 0..GRUNT_SPAWNERS.len() {
        if en.grunt_sp[k].step(&GRUNT_SPAWNERS[k].sp, pc, &mut en.rng, dt)
            && let Some(e) = spawn_grunt(&GRUNT_SPAWNERS[k], &mut en.grunt_sp[k], &cam, g, &mut en.rng, pc.0)
        {
            add_ground(en, e);
        }
    }
    for k in 0..FLOAT_SPAWNERS.len() {
        let rng = &mut en.rng;
        if let Some(e) = step_float(&FLOAT_SPAWNERS[k], &mut en.float_sp[k], &cam, rng, dt) {
            add_ground(en, e);
        }
    }
    let rng = &mut en.rng;
    chomper::spawners(&mut en.chomper_sp, pc, &mut en.chompers, rng, dt);
    for (i, c) in en.chompers.iter_mut().enumerate() {
        if c.alive {
            let (mv0, bite0) = (c.mv, c.bite_req);
            step_main(c, i, rng, dt);
            // main_cr: Play("level_chomper_up") / ("level_chomper_bite") si la camara contiene al Chomper
            if cam_contains(&cam, (c.x, c.y), (100.0, 1000.0)) {
                if mv0 == 0 && c.mv != 0 {
                    en.sfx |= view::SFX_CHOMPER_UP;
                }
                if !bite0 && c.bite_req {
                    en.sfx |= view::SFX_CHOMPER_BITE;
                }
            }
            if c.mv == 2 {
                step_move(c, i, dt); // WaitForSeconds(1/24) del congelado corre en Update
            }
            chomper::step_anim(c, dt);
        }
    }
    for (l, d) in en.lobbers.iter_mut().zip(LOBBERS.iter()) {
        if l.kill_in > 0 {
            l.alive = false;
        }
        shooter::step(l, d, &cam, rng, dt);
    }
    for (m, d) in en.mushrooms.iter_mut().zip(MUSHROOMS.iter()) {
        shooter::step(m, d, &cam, rng, dt);
    }
    for p in en.shots.iter_mut().filter(|p| p.active) {
        shot_update(p, &cam, dt);
    }
    for e in en.explosions.iter_mut().filter(|e| e.active) {
        e.t += dt;
        if e.t >= props::LOBBER_EXP_LIFE {
            e.active = false;
        }
    }
    for (i, s) in en.spikers.iter_mut().enumerate() {
        spiker::step(s, i, dt);
        s.anim_t += dt;
    }
    step_spawner(&mut en.butterfly_sp, &mut en.butterflies, px, py, &cam, rng, dt);
    for b in en.butterflies.iter_mut() {
        butterfly::step(b, &cam, rng, dt);
    }

    for (p, m) in en.mover_prev.iter_mut().zip(g.movers.iter()) {
        *p = (m.x, m.y);
    }

    // --- Animator (eventos de animacion) ---
    for e in en.ground.iter_mut().filter(|e| e.active) {
        ground_co::step_anim(e, dt);
    }
    maker_anim(&mut en.maker, dt);
    maker_events(en, &cam, dt);
    for k in 0..LOBBERS.len() {
        let a0 = en.lobbers[k].anim;
        let ev = shooter::step_anim(&mut en.lobbers[k], SH_LOBBER, dt);
        if a0 != SA_SHOOT && en.lobbers[k].anim == SA_SHOOT && en.lobbers[k].alive {
            en.sfx |= view::SFX_LOBBER_SHOOT; // evento PlayLobberSound (t = 0 del clip Shoot)
        }
        if ev & EVT_SHOOT != 0 && en.lobbers[k].alive {
            let d = &LOBBERS[k];
            let r = shooter::root(&en.lobbers[k], SH_LOBBER, d);
            let (a, sp) = arc_aim(SH_LOBBER, &en.lobbers[k], d, r, pc);
            add_shot(en, new_shot(SH_LOBBER, r, a, sp, false));
        }
    }
    for k in 0..MUSHROOMS.len() {
        let a0 = en.mushrooms[k].anim;
        let ev = shooter::step_anim(&mut en.mushrooms[k], SH_MUSHROOM, dt);
        if a0 != SA_SHOOT && en.mushrooms[k].anim == SA_SHOOT && en.mushrooms[k].alive {
            en.sfx |= view::SFX_MUSH_SHOOT; // evento PlayMushroomSound (t = 0 del clip Shoot)
        }
        let d = &MUSHROOMS[k];
        if ev & EVT_EMERGE != 0 {
            // EmergeFromGround: setDirection hacia el objetivo
            en.mushrooms[k].dir = if pc.0 > d.x { 1 } else { -1 };
        }
        if ev & EVT_SHOOT != 0 && en.mushrooms[k].alive {
            let r = shooter::root(&en.mushrooms[k], SH_MUSHROOM, d);
            let (a, sp) = arc_aim(SH_MUSHROOM, &en.mushrooms[k], d, r, pc);
            // Start(): numUntilPink-- y rosa al llegar a 0
            en.num_until_pink -= 1;
            let pink = en.num_until_pink == 0;
            if pink {
                en.num_until_pink = rnd_int(&mut en.rng, props::MUSH_PINK.0, props::MUSH_PINK.1);
            }
            add_shot(en, new_shot(SH_MUSHROOM, r, a, sp, pink));
        }
    }
    sfx_changes(en, &before);
}
