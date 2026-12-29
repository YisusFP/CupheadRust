// Efectos de la lapida de Goopy contra Steam: que polvo sale en cada pasada, cuando suena la burla y cuanto dura cada uno.
use super::*;
use crate::levels::slime::*;
use std::path::Path;

/// 'G' golpe (splat_start), 'A' arrastre (cada pasada) y 'B' burla, en el orden en que suenan, con su cuadro.
type Events = Vec<(char, u32)>;

fn steam_events(text: &str) -> Events {
    const KEYS: [(char, &str); 3] = [
        ('G', "\"+slime_tombstone_splat_start\""),
        ('A', "\"+slime_tombstone_slide\""),
        ('B', "\"+slime_tombstone_taunts\""),
    ];
    let mut out = Events::new();
    for line in text.lines().filter(|l| l.contains("slime_tombstone_")) {
        let frame = line.trim_start_matches("{\"f\":").split(',').next().unwrap().parse().unwrap();
        out.extend(KEYS.iter().filter(|(_, k)| line.contains(k)).map(|&(c, _)| (c, frame)));
    }
    out
}

/// move_cr: `justStarted` es verdadero en la primera pasada de cada StartMove(), o sea al caer y tras cada golpe. Solo
/// esa usa Dust_Start, cuyo evento a los 0,0833 s es la burla. Devuelve cuantas burlas hubo.
fn check(name: &str, ev: &Events) -> usize {
    let mut taunts = 0;
    for (i, &(kind, frame)) in ev.iter().enumerate() {
        if kind != 'A' || i + 1 == ev.len() {
            continue; // La ultima pasada puede quedar cortada por el K.O. o por el final de la grabacion
        }
        let first = i == 0 || ev[i - 1].0 == 'G';
        let (next, at) = ev[i + 1];
        assert_eq!(next == 'B', first, "{name} cuadro {frame}: {ev:?}");
        if first {
            assert!((5..=6).contains(&(at - frame)), "{name} cuadro {frame}: burla a los {} cuadros", at - frame);
            taunts += 1;
        }
    }
    taunts
}

fn tombstone(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.enemy.hp = 300.0;
    s.slime.mode = MODE_BIG;
    crate::levels::slime::body::begin_big_death(&mut s.slime);
    s
}

#[test]
fn slime_tombstone_taunts_after_every_smash_like_steam() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let mut taunts = 0;
    for path in std::fs::read_dir(dir).into_iter().flatten().filter_map(|e| Some(e.ok()?.path())) {
        let name = path.file_name().unwrap().to_string_lossy().into_owned();
        if name.starts_with("trace_slime_") && name.ends_with("_av.jsonl") {
            taunts += check(&name, &steam_events(&std::fs::read_to_string(&path).unwrap()));
        }
    }
    assert!(taunts == 0 || taunts > 20, "{taunts}");

    for seed in [3, 8, 21] {
        let mut s = tombstone(seed);
        let mut ev = Events::new();
        for frame in 0..60 * 40 {
            s.hp = 3;
            s.invuln_timer = 1.0;
            game_update(&mut s, &empty_input(), 1.0 / 60.0);
            let bits = [('G', SLIME_SFX_TOMB_SPLAT), ('A', SLIME_SFX_TOMB_SLIDE), ('B', SLIME_SFX_TOMB_TAUNT)];
            ev.extend(bits.iter().filter(|(_, b)| s.slime.sfx_flags & b != 0).map(|&(c, _)| (c, frame)));
        }
        assert!(check("port", &ev) >= 4, "{ev:?}");
    }
}

#[test]
fn slime_ground_dust_advances_and_turns_with_its_event() {
    let mut s = tombstone(3);
    let mut turned = false;
    for _ in 0..60 * 20 {
        s.hp = 3;
        s.invuln_timer = 1.0;
        let before = s.slime;
        game_update(&mut s, &empty_input(), 1.0 / 60.0);
        let now = s.slime;
        if now.mode != MODE_TOMB || now.tomb_dust == 0 || now.tomb_dust != before.tomb_dust {
            continue;
        }
        // Con fx_dust_t en 0 el polvo se quedaba en su primer cuadro.
        assert!(now.fx_dust_t > before.fx_dust_t || now.fx_dust_t < 0.02, "{} {}", before.fx_dust_t, now.fx_dust_t);
        // DustDirection() llega en Dust_Start @0 y en Dust_Start_End @0,25: mientras gira en el borde, el polvo mira
        // todavia hacia donde iba.
        if now.tomb_turning {
            assert_eq!(now.dust_dir, -now.tomb_dir);
            turned = true;
        } else if now.tomb_dust == 1 || now.tomb_dust == 2 {
            assert_eq!(now.dust_dir, now.tomb_dir);
        }
    }
    assert!(turned);
}

#[test]
fn slime_tombstone_effects_last_as_long_as_their_clips() {
    // Cuadros / fps de shared/slime_atlas.h, que tools/slime_fx.py corta en el OnEffectComplete de cada clip.
    let header = include_str!("../../../shared/slime_atlas.h");
    let length = |clip: &str| -> f32 {
        let row = header.lines().find(|l| l.ends_with(&format!("// {clip}"))).unwrap_or_else(|| panic!("{clip}"));
        let v: Vec<f32> = row.split([',', '{']).filter_map(|x| x.trim().trim_end_matches('f').parse().ok()).collect();
        v[1] / v[2]
    };
    let mut s = tombstone(5);
    let mut seen = [0u32; 3];
    for _ in 0..60 * 12 {
        s.hp = 3;
        s.invuln_timer = 1.0;
        game_update(&mut s, &empty_input(), 1.0 / 60.0);
        let t = [s.slime.fx_explode_t, s.slime.land_puff_t, s.slime.fx_slam_t];
        for (n, t) in seen.iter_mut().zip(t) {
            *n += (t > 0.0) as u32;
        }
        if s.slime.fx_slam_t == 0.0 && seen[2] > 0 {
            break; // Un solo golpe
        }
    }
    for (n, clip) in seen.iter().zip(["BIG_EXPLODE", "TOMB_LAND_DUST_FRONT", "TOMB_SLAM_FRONT"]) {
        let frames = length(clip) * 60.0;
        assert!((*n as f32 - frames).abs() <= 1.5, "{clip}: {n} cuadros y el clip dura {frames}");
    }
}
