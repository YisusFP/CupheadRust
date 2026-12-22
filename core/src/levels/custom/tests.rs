//! Pruebas de punta a punta del nivel de datos: linea de tiempo, fases, parry, plataformas y K.O.
use super::super::boss::test_state;
use super::super::platform::LAND_REACH;
use super::*;
use crate::math::{cosf, sqrtf};
use crate::types::*;

const DT: f32 = 1.0 / 60.0;

mod attacks;
mod boxes;
mod codec;
mod codec_full;
mod difficulty;
mod engine;
mod groups;
mod hazard;
mod minions;
mod moves;
mod phases;
mod switches;
mod train;
mod view;

fn setup() -> std::boxed::Box<GameState> {
    setup_with(&SAMPLE_SPEC)
}

/// Lo que hace un editor en cada partida de prueba: el nivel vive tanto como el proceso.
fn leak(spec: LevelSpec) -> &'static LevelSpec {
    std::boxed::Box::leak(std::boxed::Box::new(spec))
}

/// Nivel iniciado con `spec` y el jugador quieto en el suelo, a la izquierda.
fn setup_with(spec: &LevelSpec) -> std::boxed::Box<GameState> {
    let mut s = test_state(11);
    init(&mut s, leak(*spec));
    s.x = -500.0;
    s.y = GROUND_Y;
    s.ground_y = GROUND_Y;
    s.grounded = true;
    s
}

/// Un cuadro en el orden del juego: plataformas, (jugador quieto) y la simulacion del nivel.
fn frame(s: &mut GameState) {
    platforms_before_player(s);
    step(s, DT);
}

fn run(s: &mut GameState, frames: usize) {
    for _ in 0..frames {
        frame(s);
    }
}

fn live(s: &GameState) -> usize {
    game_ref(s).projs.active().iter().filter(|p| p.kind != 0).count()
}

/// Cruza el siguiente umbral de fase y deja correr la pausa de transicion.
fn force_phase(s: &mut GameState, dmg: f32) {
    apply_damage(s, dmg);
    assert!(game_ref(s).transition > 0.0);
    while game_ref(s).transition > 0.0 {
        frame(s);
    }
    assert!(vulnerable(s));
}

#[test]
fn layout_fits_the_level_buffer_and_zeroed_state_is_inert() {
    assert!(core::mem::size_of::<CustomState>() <= LEVEL_WORDS * 8);
    assert_eq!(LEVEL_WORDS * 8, 4224);
    // sin init el buffer del nivel esta en ceros: simular no rompe ni dispara nada
    let mut s = test_state(1);
    run(&mut s, 120);
    assert_eq!((live(&s), game_ref(&s).fired), (0, 0));
    assert_eq!(death_progress(&s), 0.0);
    assert!(!circle_hits(&mut s, 0.0, 0.0, 10.0));
}

#[test]
fn spec_builder_clamps_and_sanitizes() {
    let many = [TriggerSpec::NONE; 40];
    let s = LevelSpec::new(SAMPLE_SPEC.arena, SAMPLE_SPEC.boss, &many, &[PlatSpec::NONE; 9], 7);
    assert_eq!((s.n_triggers as usize, s.n_plats as usize), (MAX_TRIGGERS, MAX_CUSTOM_PLATS));
    let mut bad = SAMPLE_SPEC;
    bad.n_triggers = 200;
    bad.boss.n_phases = 0;
    bad.arena.min_x = 10.0;
    bad.arena.max_x = -10.0;
    bad.triggers[0].repeat_every = 0.0001;
    bad.triggers[0].count = 0;
    let g = CustomState::new(leak(bad.sanitized()));
    assert_eq!(g.spec().n_triggers as usize, MAX_TRIGGERS);
    assert_eq!((g.spec().arena.min_x, g.spec().arena.max_x, g.life.n_phases), (-10.0, 10.0, 1));
    assert_eq!((g.spec().triggers[0].repeat_every, g.spec().triggers[0].count), (MIN_REPEAT, 1));
}

#[test]
fn timeline_fires_on_phase_local_time_and_repeats() {
    let mut s = setup();
    run(&mut s, 59);
    assert_eq!(game_ref(&s).fired, 0, "antes de 1.0 s no dispara");
    run(&mut s, 3);
    assert_eq!(game_ref(&s).fired, 1, "tiro dirigido a 1.0 s");
    // el tiro va hacia el jugador (a la izquierda del jefe) y es normal, no rosa
    let p = game_ref(&s).projs[0];
    assert!(p.vx < -300.0 && p.kind == 1, "{p:?}");
    run(&mut s, 120);
    // a ~3.05 s: segundo tiro dirigido (3.0) + abanico de 5 (3.0)
    assert_eq!(game_ref(&s).fired, 1 + 1 + 5);
    // los disparadores de otras fases no se tocan
    assert!(game_ref(&s).projs.active().iter().all(|p| p.kind != 2));
    assert_eq!(game_ref(&s).life.phase, 0);
}

#[test]
fn fan_is_symmetric_around_the_player_and_spiral_spins() {
    let mut s = setup();
    run(&mut s, 185);
    // el abanico es de 5 tiros: el central apunta al jugador y los extremos abren 30 grados a cada lado
    let g = game_ref(&s);
    let fan: [CustomProj; 5] = core::array::from_fn(|k| g.projs[g.projs.used() - 5 + k]);
    let speed = |p: &CustomProj| sqrtf(p.vx * p.vx + p.vy * p.vy);
    assert!(fan.iter().all(|p| (speed(p) - 350.0).abs() < 0.5), "{fan:?}");
    let dot = |a: &CustomProj, b: &CustomProj| (a.vx * b.vx + a.vy * b.vy) / (speed(a) * speed(b));
    let cos30 = cosf(30.0 * core::f32::consts::PI / 180.0);
    assert!((dot(&fan[0], &fan[2]) - cos30).abs() < 1e-3);
    assert!((dot(&fan[4], &fan[2]) - cos30).abs() < 1e-3);
    // fase 1: la espiral avanza 17 grados por descarga
    force_phase(&mut s, 110.0);
    assert_eq!(game_ref(&s).life.phase, 1);
    let base0 = game_ref(&s).spiral[2];
    run(&mut s, 33); // 0.5 s: primera descarga
    assert_eq!(game_ref(&s).fired - 7, 6);
    run(&mut s, 30); // 1.0 s: segunda descarga
    let g = game_ref(&s);
    assert_eq!(g.fired - 7, 12);
    assert!((g.spiral[2] - (base0 + 34.0)).abs() < 1e-3, "{}", g.spiral[2]);
}

#[test]
fn phase_change_clears_projectiles_pauses_and_restarts_the_clock() {
    let mut s = setup();
    run(&mut s, 62);
    assert!(live(&s) >= 1);
    // 300 de vida, umbral de la fase 1 en 0.66: 110 de dano -> 0.63
    apply_damage(&mut s, 110.0);
    assert_eq!(game_ref(&s).life.phase, 1);
    assert_eq!(live(&s), 0, "los proyectiles desaparecen al cambiar de fase");
    assert!(!vulnerable(&s) && s.enemy.hit_flash > 0.0);
    let hp = game_ref(&s).life.hp;
    apply_damage(&mut s, 50.0);
    assert_eq!(game_ref(&s).life.hp, hp, "invulnerable durante la transicion");
    // durante la pausa no dispara nada, aunque pasen mas de 3 s de reloj de pelea
    let fired = game_ref(&s).fired;
    run(&mut s, 80);
    assert_eq!(game_ref(&s).fired, fired);
    assert!(game_ref(&s).transition > 0.0);
    run(&mut s, 15);
    assert!(vulnerable(&s) && game_ref(&s).phase_t < 0.1);
    // la espiral de la fase 1 (0.5 s) no dispara antes, y el tiro de la fase 0 ya no existe
    run(&mut s, 22);
    assert_eq!(game_ref(&s).fired, fired);
    run(&mut s, 8);
    assert_eq!(game_ref(&s).fired, fired + 6);
    // segunda transicion y fase 2: la lluvia cae del techo en carriles distintos
    force_phase(&mut s, 100.0);
    assert_eq!(game_ref(&s).life.phase, 2);
    run(&mut s, 33);
    let g = game_ref(&s);
    let rain: [CustomProj; 3] = core::array::from_fn(|k| g.projs[g.projs.used() - 3 + k]);
    assert!(rain.iter().all(|p| p.vx == 0.0 && p.vy == -380.0 && p.y <= 360.0 && p.y > 250.0), "{rain:?}");
    assert!(rain[0].x != rain[1].x && rain[1].x != rain[2].x && rain[0].x != rain[2].x);
    assert!(rain.iter().all(|p| (-615.0..=615.0).contains(&p.x)));
}

#[test]
fn parry_takes_the_nearest_pink_shot_only_inside_the_radius() {
    let mut s = setup();
    s.parry_timer = 0.1;
    let (px, cy) = (s.x, 40.0);
    let proj =
        |kind, dx: f32, dy: f32| CustomProj { kind, x: px + dx, y: cy + dy, r: 18.0, ttl: 5.0, ..Default::default() };
    game(&mut s).projs.add(proj(1, 5.0, 0.0)); // normal: no se parrea
    game(&mut s).projs.add(proj(2, 120.0, 0.0)); // rosa pero fuera de 70 + 18
    assert!(!try_parry(&mut s, cy));
    assert_eq!(s.parries_count, 0);
    game(&mut s).projs.add(proj(2, 80.0, 0.0)); // rosa dentro
    game(&mut s).projs.add(proj(2, 30.0, 0.0)); // rosa mas cercana
    assert!(try_parry(&mut s, cy));
    assert_eq!(s.parries_count, 1);
    assert!(s.sfx_flags & SFX_PARRY != 0 && s.hitstop_timer > 0.0);
    let g = game_ref(&s);
    assert_eq!(g.projs[3].kind, 0, "se consume la mas cercana");
    assert_eq!(g.projs[2].kind, 2);
    // sin ventana de parry (parry_timer = 0) no hace nada
    s.parry_timer = 0.0;
    assert!(!try_parry(&mut s, cy));
    assert_eq!(s.parries_count, 1);
}

#[test]
fn hits_player_consumes_the_shot_and_circle_hits_uses_the_body_box() {
    let mut s = setup();
    let px = s.x;
    let shot = |dx: f32| CustomProj { kind: 1, x: px + dx, y: 60.0, r: 16.0, ttl: 5.0, ..Default::default() };
    game(&mut s).projs.add(shot(10.0));
    game(&mut s).projs.add(shot(400.0));
    assert!(hits_player(&mut s, px, 60.0, 25.0, 52.5));
    assert_eq!(live(&s), 1);
    assert!(!hits_player(&mut s, px, 60.0, 25.0, 52.5));
    // el cuerpo mide 110 x 170 de semiejes centrado en (330, -60)
    assert!(circle_hits(&mut s, 330.0, -60.0, 5.0));
    assert!(circle_hits(&mut s, 330.0 + 110.0 + 9.0, -60.0, 10.0));
    assert!(!circle_hits(&mut s, 330.0 + 110.0 + 11.0, -60.0, 10.0));
    assert!(!circle_hits(&mut s, 0.0, 0.0, 10.0));
    assert_eq!(game_ref(&s).spec().boss.half_w, s.enemy.half_w);
}

#[test]
fn platforms_land_one_way_carry_the_rider_sag_and_drop_him_at_the_edge() {
    let mut s = setup();
    // la plataforma 0 vaiven en y = -130 (tapa); el jugador cae sobre ella desde arriba
    s.x = game_ref(&s).plats[0].x;
    s.y = -100.0;
    s.grounded = false;
    platforms_before_player(&mut s);
    assert_eq!(s.ground_y, game_ref(&s).plats[0].top_y());
    // desde abajo (pies 60 px bajo la tapa) la atraviesa: el suelo sigue siendo el del nivel
    s.y = -190.0;
    platforms_before_player(&mut s);
    assert_eq!(s.ground_y, GROUND_Y);
    // cae sobre ella (el motor del jugador frena en `ground_y`) y el nivel anota que va montado
    s.y = -100.0;
    platforms_before_player(&mut s);
    s.y = s.ground_y;
    s.grounded = true;
    step(&mut s, DT);
    assert_eq!(game_ref(&s).rider.ride, 0);
    let off = s.x - game_ref(&s).plats[0].x;
    for _ in 0..75 {
        platforms_before_player(&mut s);
        let p = &game_ref(&s).plats[0];
        assert!((s.x - p.x - off).abs() < 0.05, "x={} plat={}", s.x, p.x);
        assert_eq!((s.y, s.ground_y), (p.top_y(), p.top_y()));
        step(&mut s, DT);
    }
    // 75 cuadros = 1.25 s: ya recorrio la mitad del trayecto y la plataforma se hundio 8 px
    let p = game_ref(&s).plats[0];
    assert!(p.x > -300.0 && (p.sag - 8.0).abs() < 0.01, "x={} sag={}", p.x, p.sag);
    assert!((p.top_y() - (-138.0)).abs() < 0.01);
    // camina fuera del borde: deja de estar apoyado
    s.x = p.x + p.half_w + LAND_REACH + 40.0;
    frame(&mut s);
    assert!(!s.grounded && s.ground_y == GROUND_Y);
    assert_eq!(game_ref(&s).rider.ride, -1);
}

#[test]
fn knockout_wins_clears_shots_and_plays_nine_explosions() {
    let mut s = setup();
    run(&mut s, 200);
    assert!(live(&s) > 0);
    s.is_shooting = true;
    apply_damage(&mut s, 10_000.0);
    assert!(s.level_won && !s.is_shooting && s.sfx_flags & SFX_KNOCKOUT != 0);
    assert_eq!(live(&s), 0);
    assert!(!vulnerable(&s) && death_progress(&s) == 1.0);
    assert!(!circle_hits(&mut s, 330.0, -60.0, 20.0));
    let fired = game_ref(&s).fired;
    let mut boom_sfx = 0;
    for _ in 0..240 {
        s.sfx_flags = 0;
        frame(&mut s);
        boom_sfx += (s.sfx_flags & SFX_BOSS_EXPLO != 0) as u32;
    }
    assert_eq!(game_ref(&s).fired, fired, "caido no dispara");
    assert_eq!(boom_sfx, 1);
    assert!(game_ref(&s).life.ko_finished());
    assert_eq!(s.vfx.iter().filter(|v| v.active && v.kind == VFX_BOSS_EXPLO).count(), 9);
    assert!(!s.enemy.alive);
}

/// Huella de lo importante del estado del nivel (los bytes de relleno del buffer no cuentan).
fn digest(s: &GameState) -> u64 {
    let g = game_ref(s);
    let mut h = 0xcbf2_9ce4_8422_2325u64;
    let mut mix = |v: u32| {
        h ^= v as u64;
        h = h.wrapping_mul(0x0100_0000_01b3);
    };
    for v in [g.fired, g.time.to_bits(), g.phase_t.to_bits(), g.life.hp.to_bits(), g.rng, g.life.ko_burst as u32] {
        mix(v);
    }
    for p in g.projs.active() {
        for v in [p.kind as u32, p.x.to_bits(), p.y.to_bits()] {
            mix(v);
        }
    }
    for p in g.plats.iter() {
        mix(p.x.to_bits());
        mix(p.top_y().to_bits());
    }
    for v in [g.body.x, g.body.y] {
        mix(v.to_bits());
    }
    h
}

/// Pelea guionada de principio a fin: un golpe cada 6 cuadros, un parry cuando se puede.
fn scripted_fight() -> (std::boxed::Box<GameState>, [u8; 3], u32) {
    let mut s = setup();
    let mut seen = [0u8; 3];
    let mut parries = 0;
    for f in 0..4000 {
        if f % 6 == 0 && vulnerable(&s) {
            apply_damage(&mut s, 1.0);
        }
        s.parry_timer = 0.1;
        let (px, cy) = (s.x, GROUND_Y + 62.0);
        parries += try_parry(&mut s, cy) as u32;
        // el jugador no se mueve ni recibe dano: solo se consumen los tiros que lo tocan
        hits_player(&mut s, px, cy, 25.0, 52.5);
        frame(&mut s);
        assert!(live(&s) <= MAX_PROJS);
        seen[game_ref(&s).life.phase as usize] = 1;
        if s.level_won && game_ref(&s).life.ko_finished() {
            break;
        }
    }
    (s, seen, parries)
}

#[test]
fn whole_fight_goes_through_every_phase_to_knockout_and_is_deterministic() {
    let (a, seen, parries) = scripted_fight();
    assert_eq!(seen, [1, 1, 1], "paso por las tres fases");
    assert!(parries > 0, "alguna bala rosa se parreo");
    assert!(a.level_won && game_ref(&a).life.ko_finished());
    assert_eq!(death_progress(&a), 1.0);
    let (b, _, _) = scripted_fight();
    assert_eq!(digest(&a), digest(&b), "mismo nivel, misma pelea");
    assert_eq!(a.sfx_flags, b.sfx_flags);
}
