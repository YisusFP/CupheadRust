// Contrato FFI con shared/ffi_core.h.
use super::*;

// El header C++ duplica las constantes SFX_*/VFX_*; este test evita que se desincronicen.
#[test]
fn ffi_header_matches_rust_constants() {
    let header = include_str!("../../../shared/ffi_core.h");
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
        ("VFX_SLIME_DUST", VFX_SLIME_DUST),
        ("VFX_BLIMP_PIECE", VFX_BLIMP_PIECE),
    ];
    for (name, value) in vfx {
        let line = header
            .lines()
            .find(|l| l.contains(&format!("const uint8_t {} ", name)))
            .unwrap_or_else(|| panic!("{} falta en ffi_core.h", name));
        let v: u8 = line.split("= ").nth(1).unwrap().split(';').next().unwrap().trim().parse().unwrap();
        assert_eq!(v, *value, "{} no coincide", name);
    }
    assert!(header.contains(&format!("const float SLIME_BOSS_Y = {:.1}f;", SLIME_BOSS_Y)));
}

// Las vistas planas de los niveles: el static_assert(sizeof(...)) de ffi_core.h debe coincidir con Rust.
#[test]
fn ffi_header_view_sizes_match_rust() {
    let header = include_str!("../../../shared/ffi_core.h");
    let size_in_header = |name: &str| -> usize {
        let key = format!("static_assert(sizeof({name}) == ");
        let line = header.lines().find(|l| l.contains(&key)).unwrap_or_else(|| panic!("{name} sin static_assert"));
        line.split(&key).nth(1).unwrap().split(',').next().unwrap().trim().parse().unwrap()
    };
    assert_eq!(size_in_header("BlimpView"), core::mem::size_of::<crate::levels::blimp::view::BlimpView>());
    assert_eq!(size_in_header("BlimpObj"), core::mem::size_of::<crate::levels::blimp::view::BlimpObj>());
    assert_eq!(size_in_header("ForestView"), core::mem::size_of::<crate::levels::forest::view::ForestView>());
    use crate::levels::forest::enemies::view as fev;
    assert_eq!(size_in_header("ForestEnemySprite"), core::mem::size_of::<fev::ForestEnemySprite>());
    assert_eq!(size_in_header("ForestEnemyView"), core::mem::size_of::<fev::ForestEnemyView>());
    use crate::levels::tree::view as tv;
    assert_eq!(size_in_header("TreeView"), core::mem::size_of::<tv::TreeView>());
    assert_eq!(size_in_header("TreeEnemyView"), core::mem::size_of::<tv::TreeEnemyView>());
}

// Enemigos del arbol: TREE_EK_* / bits de anim / TREE_EN_MAX de ffi_core.h contra levels/tree/view.rs.
#[test]
fn ffi_header_matches_tree_constants() {
    use crate::levels::tree::view::*;
    let header = include_str!("../../../shared/ffi_core.h");
    let value = |decl: &str| -> String {
        let line = header.lines().find(|l| l.contains(decl)).unwrap_or_else(|| panic!("{decl} falta en ffi_core.h"));
        let rest = &line[line.find(decl).unwrap() + decl.len()..];
        rest.trim_start_matches(|c: char| c == ' ' || c == '=').split([';', ',']).next().unwrap().trim().to_string()
    };
    let kinds: &[(&str, u8)] = &[
        ("WOODPECKER", TK_WOODPECKER),
        ("BEETLE", TK_BEETLE),
        ("LOG", TK_LOG),
        ("LOG_SHOT", TK_LOG_SHOT),
        ("LADYBUG", TK_LADYBUG),
        ("MOSQUITO", TK_MOSQUITO),
        ("DRAGONFLY", TK_DRAGONFLY),
        ("DF_SHOT", TK_DF_SHOT),
        ("BUTTERFLY", TK_BUTTERFLY),
    ];
    for (name, v) in kinds {
        let got: u8 = value(&format!("const uint8_t TREE_EK_{name} ")).parse().unwrap();
        assert_eq!(got, *v, "TREE_EK_{name}");
    }
    assert_eq!(value("TREE_MQ_STRUGGLING").parse::<u8>().unwrap(), MQ_STRUGGLING);
    assert_eq!(value("TREE_MQ_DYING").parse::<u8>().unwrap(), MQ_DYING);
    assert_eq!(value("TREE_MQ_LETTERS").parse::<u8>().unwrap(), MQ_LETTERS);
    assert_eq!(value("TREE_WP_ATTACKING").parse::<u8>().unwrap(), WP_ATTACKING);
    assert_eq!(value("TREE_LB_GROUNDED").parse::<u8>().unwrap(), LB_GROUNDED);
    assert_eq!(value("const int TREE_EN_MAX").parse::<usize>().unwrap(), TREE_EN_MAX);
    assert_eq!(value("const int TREE_MOVERS").parse::<usize>().unwrap(), TREE_MOVERS);
    assert_eq!(value("const uint8_t LEVEL_TREE").parse::<u8>().unwrap(), LEVEL_TREE);
    assert_eq!(
        1u32 << value("TREE_SFX_BIT_WOODPECKER_ATTACK = 1u <<").parse::<u32>().unwrap(),
        crate::levels::tree::enemies::SFX_WOODPECKER_ATTACK
    );
    assert_eq!(
        1u32 << value("TREE_SFX_BIT_BEETLE_DEATH = 1u <<").parse::<u32>().unwrap(),
        crate::levels::tree::enemies::SFX_BEETLE_DEATH
    );
}

// Enemigos del bosque: FOREST_EK_* / FOREST_SFX_* / FOREST_EN_MAX de ffi_core.h contra enemies/view.rs.
#[test]
fn ffi_header_matches_forest_enemy_constants() {
    use crate::levels::forest::enemies::view::*;
    let header = include_str!("../../../shared/ffi_core.h");
    let value = |decl: &str| -> &str {
        let line = header.lines().find(|l| l.contains(decl)).unwrap_or_else(|| panic!("{decl} falta en ffi_core.h"));
        line.split("= ").nth(1).unwrap().trim_end_matches(';').trim()
    };
    let kinds: &[(&str, u8)] = &[
        ("BLOB", EK_BLOB),
        ("GRUNT", EK_GRUNT),
        ("CHOMPER", EK_CHOMPER),
        ("LOBBER", EK_LOBBER),
        ("MUSHROOM", EK_MUSHROOM),
        ("ACORN", EK_ACORN),
        ("PROPELLER", EK_PROPELLER),
        ("MAKER", EK_MAKER),
        ("MAKER_GRUNT", EK_MAKER_GRUNT),
        ("SPIKER", EK_SPIKER),
        ("LOBBER_SEED", EK_LOBBER_SEED),
        ("MUSH_CLOUD", EK_MUSH_CLOUD),
        ("LOBBER_EXPLOSION", EK_LOBBER_EXPLOSION),
        ("BUTTERFLY", EK_BUTTERFLY),
    ];
    for (name, v) in kinds {
        let got: u8 = value(&format!("const uint8_t FOREST_EK_{name} ")).parse().unwrap();
        assert_eq!(got, *v, "FOREST_EK_{name}");
    }
    let sfx: &[(&str, u32)] = &[
        ("MAKER_IDLE", SFX_MAKER_IDLE),
        ("MAKER_GRUNT", SFX_MAKER_GRUNT),
        ("MAKER_DEATH", SFX_MAKER_DEATH),
        ("ACORN_FLY", SFX_ACORN_FLY),
        ("ACORN_FLY_STOP", SFX_ACORN_FLY_STOP),
        ("ACORN_DROP", SFX_ACORN_DROP),
        ("ACORN_DROP_STOP", SFX_ACORN_DROP_STOP),
        ("DIE_ACORN", SFX_DIE_ACORN),
        ("DIE_GRUNT", SFX_DIE_GRUNT),
        ("DIE_LOBBER", SFX_DIE_LOBBER),
        ("DIE_MUSH", SFX_DIE_MUSH),
        ("BLOB_MELT", SFX_BLOB_MELT),
        ("BLOB_DEATH", SFX_BLOB_DEATH),
        ("BLOB_REFORM", SFX_BLOB_REFORM),
        ("GRUNT_FLOAT", SFX_GRUNT_FLOAT),
        ("GRUNT_LAND", SFX_GRUNT_LAND),
        ("CHOMPER_UP", SFX_CHOMPER_UP),
        ("CHOMPER_BITE", SFX_CHOMPER_BITE),
        ("MUSH_SHOOT", SFX_MUSH_SHOOT),
        ("LOBBER_SHOOT", SFX_LOBBER_SHOOT),
        ("LOBBER_EXPLODE", SFX_LOBBER_EXPLODE),
    ];
    for (name, v) in sfx {
        let bit: u32 =
            value(&format!("const uint32_t FOREST_SFX_{name} ")).trim_start_matches("1u << ").parse().unwrap();
        assert_eq!(1u32 << bit, *v, "FOREST_SFX_{name}");
    }
    let max: usize = value("const int FOREST_EN_MAX ").parse().unwrap();
    assert_eq!(max, FOREST_EN_MAX);
}
