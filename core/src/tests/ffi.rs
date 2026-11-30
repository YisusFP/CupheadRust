// Contrato FFI con plataform_pc/ffi_core.h.
use super::*;

// El header C++ duplica las constantes SFX_*/VFX_*; este test evita que se desincronicen.
#[test]
fn ffi_header_matches_rust_constants() {
    let header = include_str!("../../../plataform_pc/ffi_core.h");
    let sfx: &[(&str, u32)] = &[
        ("SFX_JUMP", SFX_JUMP),
        ("SFX_DASH", SFX_DASH),
        ("SFX_SHOOT", SFX_SHOOT),
        ("SFX_PARRY", SFX_PARRY),
        ("SFX_HIT", SFX_HIT),
        ("SFX_POTATO_SPIT", SFX_POTATO_SPIT),
        ("SFX_CARROT_BEAM", SFX_CARROT_BEAM),
        ("SFX_KNOCKOUT", SFX_KNOCKOUT),
        ("SFX_EX_FIRE", SFX_EX_FIRE),
        ("SFX_EX_HIT", SFX_EX_HIT),
        ("SFX_PARRY_FULL", SFX_PARRY_FULL),
        ("SFX_LAND", SFX_LAND),
        ("SFX_PARRY_POWER", SFX_PARRY_POWER),
        ("SFX_DAMAGE_CRACK", SFX_DAMAGE_CRACK),
        ("SFX_POTATO_GROUND", SFX_POTATO_GROUND),
        ("SFX_POTATO_WORM", SFX_POTATO_WORM),
        ("SFX_ONION_RISE", SFX_ONION_RISE),
        ("SFX_ONION_CRY", SFX_ONION_CRY),
        ("SFX_ONION_DROP", SFX_ONION_DROP),
        ("SFX_ONION_DIE", SFX_ONION_DIE),
        ("SFX_ONION_BASHFUL", SFX_ONION_BASHFUL),
        ("SFX_RADISH_START", SFX_RADISH_START),
        ("SFX_RADISH_DIE", SFX_RADISH_DIE),
        ("SFX_CARROT_RISE", SFX_CARROT_RISE),
        ("SFX_CARROT_MIND", SFX_CARROT_MIND),
        ("SFX_CARROT_DIE", SFX_CARROT_DIE),
        ("SFX_BOSS_EXPLO", SFX_BOSS_EXPLO),
        ("SFX_WORM_EXPLODE", SFX_WORM_EXPLODE),
        ("SFX_CARROT_BOMB", SFX_CARROT_BOMB),
        ("SFX_RADISH_END", SFX_RADISH_END),
        ("SFX_RADISH_VOICE_DIE", SFX_RADISH_VOICE_DIE),
        ("SFX_PLAYER_DEATH", SFX_PLAYER_DEATH),
    ];
    for (name, value) in sfx {
        let line = header
            .lines()
            .find(|l| l.contains(&format!("const uint32_t {} ", name)))
            .unwrap_or_else(|| panic!("{} falta en ffi_core.h", name));
        let bit: u32 = line.split("1u << ").nth(1).unwrap().trim_end_matches(';').trim().parse().unwrap();
        assert_eq!(1u32 << bit, *value, "{} no coincide", name);
    }
    let vfx: &[(&str, u8)] = &[
        ("VFX_PARRY", VFX_PARRY),
        ("VFX_POTATO_SPIT", VFX_POTATO_SPIT),
        ("VFX_RADISH_POOF", VFX_RADISH_POOF),
        ("VFX_RADISH_BIT", VFX_RADISH_BIT),
        ("VFX_EX_HIT", VFX_EX_HIT),
        ("VFX_GROUND_DUST", VFX_GROUND_DUST),
        ("VFX_DASH_DUST", VFX_DASH_DUST),
        ("VFX_RUN_DUST", VFX_RUN_DUST),
        ("VFX_PEASHOT_MUZZLE", VFX_PEASHOT_MUZZLE),
        ("VFX_PEASHOT_DIE", VFX_PEASHOT_DIE),
        ("VFX_BOSS_EXPLO", VFX_BOSS_EXPLO),
        ("VFX_POTATO_SHOT_DIE", VFX_POTATO_SHOT_DIE),
        ("VFX_POTATO_PINK_DIE", VFX_POTATO_PINK_DIE),
        ("VFX_ONION_TEAR_DIE", VFX_ONION_TEAR_DIE),
        ("VFX_ONION_PINK_DIE", VFX_ONION_PINK_DIE),
        ("VFX_EX_CHARGE", VFX_EX_CHARGE),
        ("VFX_EX_DUST", VFX_EX_DUST),
        ("VFX_CARROT_RING_DIE", VFX_CARROT_RING_DIE),
        ("VFX_DEVIL_BOUNCE", VFX_DEVIL_BOUNCE),
        ("VFX_DEVIL_BOUNCE_PINK", VFX_DEVIL_BOUNCE_PINK),
        ("VFX_DEVIL_SPARKLE", VFX_DEVIL_SPARKLE),
        ("VFX_DEVIL_SPARKLE_PINK", VFX_DEVIL_SPARKLE_PINK),
    ];
    for (name, value) in vfx {
        let line = header
            .lines()
            .find(|l| l.contains(&format!("const uint8_t {} ", name)))
            .unwrap_or_else(|| panic!("{} falta en ffi_core.h", name));
        let v: u8 = line.split("= ").nth(1).unwrap().trim_end_matches(';').trim().parse().unwrap();
        assert_eq!(v, *value, "{} no coincide", name);
    }
}

// Las vistas planas de los niveles: el static_assert(sizeof(...)) de ffi_core.h debe coincidir con Rust.
#[test]
fn ffi_header_view_sizes_match_rust() {
    let header = include_str!("../../../plataform_pc/ffi_core.h");
    let size_in_header = |name: &str| -> usize {
        let key = format!("static_assert(sizeof({name}) == ");
        let line = header.lines().find(|l| l.contains(&key)).unwrap_or_else(|| panic!("{name} sin static_assert"));
        line.split(&key).nth(1).unwrap().split(',').next().unwrap().trim().parse().unwrap()
    };
    assert_eq!(size_in_header("BlimpView"), core::mem::size_of::<crate::levels::blimp::view::BlimpView>());
    assert_eq!(size_in_header("BlimpObj"), core::mem::size_of::<crate::levels::blimp::view::BlimpObj>());
}
