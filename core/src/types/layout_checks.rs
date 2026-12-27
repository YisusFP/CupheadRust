// Extraido de types/mod.rs (sin cambios de logica).
use super::*;

const _: () = {
    assert!(core::mem::size_of::<Bullet>() == 20);
    assert!(core::mem::size_of::<ExBullet>() == 40);
    assert!(core::mem::size_of::<Enemy>() == 60);
    assert!(core::mem::size_of::<EnemyBullet>() == 36);
    assert!(core::mem::size_of::<Radish>() == 40);
    assert!(core::mem::size_of::<BgCarrot>() == 12);
    assert!(core::mem::size_of::<Vfx>() == 36);
    assert!(core::mem::size_of::<VeggiesState>() == 164);
    assert!(core::mem::size_of::<DevilImp>() == 40);
    assert!(core::mem::size_of::<DevilFlame>() == 52);
    assert!(core::mem::size_of::<DevilPlatform>() == 16);
    assert!(core::mem::size_of::<DevilP3Hazard>() == 36);
    assert!(core::mem::size_of::<DevilHand>() == 32);
    assert!(core::mem::size_of::<DevilSwooper>() == 32);
    assert!(core::mem::size_of::<DevilState>() == 1472);
    assert!(core::mem::size_of::<SlimeState>() == 284);
    assert!(core::mem::size_of::<InputState>() == 9);
    assert!(core::mem::size_of::<GameState>() == 5288 + (crate::levels::LEVEL_WORDS + WEAPON_WORDS) * 8);
    // Mismos offsets que verifica shared/ffi_core.h del lado C++
    assert!(core::mem::offset_of!(GameState, bullets) == 48);
    assert!(core::mem::offset_of!(GameState, enemy) == 688);
    assert!(core::mem::offset_of!(GameState, enemy_bullets) == 772);
    assert!(core::mem::offset_of!(GameState, rng) == 1944);
    assert!(core::mem::offset_of!(GameState, veggies) == 1968);
    assert!(core::mem::offset_of!(GameState, vfx_rng) == 3512);
    assert!(core::mem::offset_of!(GameState, devil) == 3524);
    assert!(core::mem::offset_of!(GameState, slime) == 4996);
    assert!(core::mem::offset_of!(GameState, level_data) == 5280);
    assert!(core::mem::offset_of!(GameState, weapon_primary) == 5280 + crate::levels::LEVEL_WORDS * 8);
    assert!(core::mem::offset_of!(GameState, weapons) == 5288 + crate::levels::LEVEL_WORDS * 8);
};
