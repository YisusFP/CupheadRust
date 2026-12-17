//! Pruebas de los enemigos contra lo medido en las trazas de Steam (platforming_level_1_1, `_av.jsonl`).
use super::chomper::{self, Chomper};
use super::data::*;
use super::ground::*;
use super::ground_co::*;
use super::shooter::*;
use super::spiker::{self, Spiker};
use super::util::*;

/// BlobRunner de 134605: el giro lo deja quieto 19 cuadros (llega a 7010.66 en f96 y vuelve a moverse en f116).
#[test]
fn blob_turn_keeps_it_still_19_frames() {
    let mut e = Ground::new(types_gk_blob(), 0.0, 0.0, -1, false);
    e.grounded = true;
    start_turn(&mut e); // cuadro F (FixedUpdate): Move() ya no avanza
    let mut still = 1;
    loop {
        step_co(&mut e, &mut 1, DT);
        super::ground_co::step_anim(&mut e, DT);
        if !e.turning {
            break;
        }
        still += 1;
    }
    // el cuadro en que turn_cr termina (Update) el Move() de ese FixedUpdate ya corrio: quieto tambien
    assert_eq!(still, 19);
    assert_eq!(e.dir, 1);
}

fn types_gk_blob() -> u8 {
    super::types::GK_BLOB
}

/// pingpong_cr del Spiker: tween de 0.8 s (t += deltaTime en f32 queda en 0.79999995 tras 48 pasos: 49 cuadros) + 4
/// quieto (fin del tween, WaitForSeconds(0) y Turn), igual que PlatformingLevelMovingPlatform (movers.rs).
#[test]
fn spiker_segment_lasts_53_frames() {
    let mut s: Spiker = spiker::init(0);
    s.started = true;
    let mut seg_change = Vec::new();
    let mut last = s.seg;
    for f in 0..400 {
        spiker::step(&mut s, 0, DT);
        if s.seg != last {
            seg_change.push(f);
            last = s.seg;
        }
    }
    assert!(seg_change.len() >= 3);
    assert_eq!(seg_change[2] - seg_change[1], 53);
}

/// move_cr del Chomper: sube speed^2 / (2 gravityUp) y baja con gravityDown durante el mismo tiempo.
#[test]
fn chomper_jump_apex_and_end() {
    let i = 2; // Chomper (12): speed 1850, gravityUp 2000, gravityDown 2300
    let mut c: Chomper = chomper::init(i);
    chomper::on_start(&mut c);
    let mut rng = 7u32;
    chomper::start_attacking(&mut c, i, &mut rng, DT);
    let mut apex = f32::MIN;
    for _ in 0..400 {
        chomper::step_main(&mut c, i, &mut rng, DT);
        if c.mv != 0 {
            chomper::step_move(&mut c, i, DT);
        }
        apex = apex.max(c.y);
    }
    let d = &CHOMPERS[i];
    let rise = d.speed * d.speed / (2.0 * d.g_up);
    assert!((apex - (d.y + rise)).abs() < 20.0, "apex {} vs {}", apex, d.y + rise);
}

/// Lobber (1) de 134605: dispara con el jugador casi encima (x 5431 en f625) y la semilla sale a ~80 grados (Steam f654:
/// 16.17 px en x cada 6 cuadros a 900 px/s).
#[test]
fn lobber_arc_aim_close_target_is_steep() {
    let d = &LOBBERS[0];
    let s = init(SH_LOBBER, &mut 1);
    let r = root(&s, SH_LOBBER, d);
    let (a, sp) = arc_aim(SH_LOBBER, &s, d, r, (5431.84, 108.26 + 57.0));
    let vx = angle_dir(a).0 * sp;
    assert!((vx - 16.17 * 10.0).abs() < 20.0, "vx = {vx} (angulo {a})");
}

/// La seta solo recibe dano mientras asoma (curva m_Enabled del DamageReceiver en el clip Shoot: 0.125 - 3.0833).
#[test]
fn mushroom_only_damageable_while_out() {
    let mut s = init(SH_MUSHROOM, &mut 1);
    assert!(!damageable(&s, SH_MUSHROOM));
    s.anim = SA_SHOOT;
    s.anim_t = 0.1;
    assert!(!damageable(&s, SH_MUSHROOM));
    s.anim_t = 1.0;
    assert!(damageable(&s, SH_MUSHROOM));
    s.anim_t = 3.2;
    assert!(!damageable(&s, SH_MUSHROOM));
}

/// Wait: WaitForSeconds(0) cuesta un cuadro; WaitForSeconds(dt) dos.
#[test]
fn wait_for_seconds_frames() {
    let mut w = Wait::start(0.0, DT);
    assert!(w.poll(DT));
    let mut w = Wait::start(DT, DT);
    assert!(!w.poll(DT));
    assert!(w.poll(DT));
}

/// Vista para el render y sonidos del tick: con la camara sobre el Lobber (3) dispara (evento PlayLobberSound al
/// entrar en Shoot), su semilla aparece en la vista y cada objeto se lista una sola vez.
#[test]
fn enemy_view_lists_lobber_shot_and_its_sound() {
    use super::view::*;
    use crate::types::*;
    let mut s: Box<core::mem::MaybeUninit<GameState>> = Box::new_uninit();
    crate::game_init_forest(s.as_mut_ptr(), 7);
    let mut s = unsafe { s.assume_init() };
    let d = &LOBBERS[0];
    let g = {
        let g = super::super::game::game(&mut s);
        g.cam.x = d.x - 200.0;
        g.cam.y = d.y + 200.0;
        *g
    };
    let mut en = g.en;
    let pc = (d.x - 500.0, d.y);
    let (mut sounds, mut saw_seed) = (0u32, false);
    let mut v = ForestEnemyView { count: 0, sfx: 0, items: [ForestEnemySprite::default(); FOREST_EN_MAX] };
    for _ in 0..600 {
        en.sfx = 0;
        super::step(&mut en, &g, pc, pc.0, pc.1, true, true, DT);
        sounds |= en.sfx;
        fill(&en, g.cam.x, &mut v);
        let items = &v.items[..v.count as usize];
        saw_seed |= items.iter().any(|it| it.kind == EK_LOBBER_SEED);
        for (k, a) in items.iter().enumerate() {
            assert!(items[k + 1..].iter().all(|b| b.id != a.id), "id repetido {:#x}", a.id);
        }
    }
    assert!(sounds & SFX_LOBBER_SHOOT != 0);
    assert!(saw_seed);
}
