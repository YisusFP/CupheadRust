// Generado por tools/pack_palace_audio.py a partir de tools/palace_sounds.json.
#pragma once

namespace palace_sfx
{
// `loop`: su AudioSource va en bucle, asi que un Play suena hasta que algo lo corte.
struct Take { unsigned short clip; float volume, pitch; bool loop; };
struct Group { unsigned short first, count; };
struct Bank { const char *name; int clips, keys; const Group *groups; const Take *takes; };

namespace rey
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    KingDiceAttack, // king_dice_attack, 4
    KingDiceDeath, // king_dice_death, 4
    KingDiceEatScreen, // king_dice_eat_screen, 1
    KingDiceIntro, // king_dice_intro, 1
    KingDiceReveal, // king_dice_reveal, 4
    KingDiceTrans, // king_dice_trans, 1
    KingDiceMarchLoop, // king_dice_march_loop, 3
    KingDiceAttackVox, // king_dice_attack_vox, 3
    CounterMove, // counter_move, 1
    PopUp, // pop_up, 1
    VoxIntro, // vox_intro, 1
    VoxDeath, // vox_death, 1
    VoxStartover, // vox_startover, 1
    VoxLaugh, // vox_laugh, 4
    VoxCurious, // vox_curious, 2
};
constexpr Take takes[] = {
    {0, 0.400f, 1.000f, true},
    {0, 0.400f, 1.000f, true},
    {0, 0.400f, 1.000f, true},
    {0, 0.400f, 1.000f, true},
    {1, 0.450f, 1.000f, false},
    {2, 0.450f, 1.000f, false},
    {3, 0.450f, 1.000f, false},
    {4, 0.450f, 1.000f, false},
    {5, 1.000f, 1.000f, false},
    {6, 0.750f, 1.000f, false},
    {7, 0.650f, 1.000f, false},
    {8, 0.650f, 1.000f, false},
    {9, 0.650f, 1.000f, false},
    {7, 0.650f, 1.000f, false},
    {10, 0.850f, 1.000f, false},
    {11, 0.550f, 1.000f, false},
    {12, 0.550f, 1.000f, false},
    {13, 0.550f, 1.000f, false},
    {14, 0.650f, 1.000f, false},
    {15, 0.650f, 1.000f, false},
    {16, 0.650f, 1.000f, false},
    {17, 0.650f, 1.000f, false},
    {18, 0.950f, 0.800f, false},
    {19, 0.650f, 1.000f, false},
    {20, 0.650f, 1.000f, false},
    {21, 0.650f, 1.000f, false},
    {22, 0.650f, 1.000f, false},
    {23, 0.650f, 1.000f, false},
    {24, 0.650f, 1.000f, false},
    {25, 0.650f, 1.000f, false},
    {26, 0.650f, 1.000f, false},
    {27, 0.650f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // king_dice_attack
    {4, 4}, // king_dice_death
    {8, 1}, // king_dice_eat_screen
    {9, 1}, // king_dice_intro
    {10, 4}, // king_dice_reveal
    {14, 1}, // king_dice_trans
    {15, 3}, // king_dice_march_loop
    {18, 3}, // king_dice_attack_vox
    {21, 1}, // counter_move
    {22, 1}, // pop_up
    {23, 1}, // vox_intro
    {24, 1}, // vox_death
    {25, 1}, // vox_startover
    {26, 4}, // vox_laugh
    {30, 2}, // vox_curious
};
}

namespace booze
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    BoozeDecanterAttack, // booze_decanter_attack, 4
    BoozeDecanterIntro, // booze_decanter_intro, 1
    BoozeDecanterSprayDown, // booze_decanter_spray_down, 4
    BoozeMartiniAttack, // booze_martini_attack, 4
    BoozeMartiniIntro, // booze_martini_intro, 1
    BoozeOliveAttack, // booze_olive_attack, 4
    BoozeOliveDeath, // booze_olive_death, 4
    BoozeOlivePimentoDeath, // booze_olive_pimento_death, 4
    BoozeTumblerAttack, // booze_tumbler_attack, 4
    BoozeTumblerAttackSpray, // booze_tumbler_attack_spray, 4
    BoozeTumblerIntro, // booze_tumbler_intro, 1
    MartiniDeathVox, // martini_death_vox, 1
    TumblerDeathVox, // tumbler_death_vox, 1
};
constexpr Take takes[] = {
    {0, 0.550f, 1.000f, false},
    {1, 0.550f, 1.000f, false},
    {2, 0.550f, 1.000f, false},
    {3, 0.550f, 1.000f, false},
    {4, 1.000f, 1.000f, false},
    {5, 0.400f, 1.000f, false},
    {6, 0.400f, 1.000f, false},
    {7, 0.400f, 1.000f, false},
    {8, 0.400f, 1.000f, false},
    {9, 0.650f, 1.000f, false},
    {10, 0.650f, 1.000f, false},
    {11, 0.650f, 1.000f, false},
    {12, 0.650f, 1.000f, false},
    {13, 0.150f, 1.000f, false},
    {14, 0.750f, 1.000f, false},
    {15, 0.750f, 1.000f, false},
    {16, 0.750f, 1.000f, false},
    {17, 0.750f, 1.000f, false},
    {18, 0.350f, 1.000f, false},
    {19, 0.350f, 1.000f, false},
    {20, 0.350f, 1.000f, false},
    {21, 0.350f, 1.000f, false},
    {22, 0.350f, 1.000f, false},
    {23, 0.350f, 1.000f, false},
    {24, 0.350f, 1.000f, false},
    {25, 0.350f, 1.000f, false},
    {26, 0.250f, 1.000f, false},
    {27, 0.250f, 1.000f, false},
    {28, 0.250f, 1.000f, false},
    {29, 0.250f, 1.000f, false},
    {30, 0.100f, 1.000f, false},
    {31, 0.100f, 1.000f, false},
    {32, 0.100f, 1.000f, false},
    {33, 0.100f, 1.000f, false},
    {34, 1.000f, 1.000f, false},
    {35, 0.900f, 1.000f, false},
    {36, 0.650f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // booze_decanter_attack
    {4, 1}, // booze_decanter_intro
    {5, 4}, // booze_decanter_spray_down
    {9, 4}, // booze_martini_attack
    {13, 1}, // booze_martini_intro
    {14, 4}, // booze_olive_attack
    {18, 4}, // booze_olive_death
    {22, 4}, // booze_olive_pimento_death
    {26, 4}, // booze_tumbler_attack
    {30, 4}, // booze_tumbler_attack_spray
    {34, 1}, // booze_tumbler_intro
    {35, 1}, // martini_death_vox
    {36, 1}, // tumbler_death_vox
};
}

namespace chips
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    ChipsIntro, // chips_intro, 1
    ChipsDeath, // chips_death, 1
    ChipsExpand, // chips_expand, 3
    ChipsRetract, // chips_retract, 3
    ChipsShoot, // chips_shoot, 4
    ChipsSpinLoop, // chips_spin_loop, 1
    ChipsBounce, // chips_bounce, 8
    VoxIntro, // vox_intro, 3
    VoxIdle, // vox_idle, 14
    VoxDie, // vox_die, 1
};
constexpr Take takes[] = {
    {0, 0.450f, 1.000f, false},
    {1, 0.000f, 1.000f, false},
    {2, 0.400f, 1.000f, false},
    {3, 0.400f, 1.000f, false},
    {4, 0.400f, 1.000f, false},
    {5, 0.400f, 1.000f, false},
    {6, 0.400f, 1.000f, false},
    {7, 0.400f, 1.000f, false},
    {8, 0.200f, 1.000f, false},
    {9, 0.200f, 1.000f, false},
    {10, 0.200f, 1.000f, false},
    {11, 0.200f, 1.000f, false},
    {12, 0.150f, 1.000f, true},
    {13, 0.250f, 1.500f, false},
    {14, 0.250f, 1.500f, false},
    {15, 0.250f, 1.500f, false},
    {16, 0.250f, 1.500f, false},
    {17, 0.250f, 1.500f, false},
    {18, 0.250f, 1.500f, false},
    {19, 0.250f, 1.500f, false},
    {20, 0.250f, 1.500f, false},
    {21, 0.400f, 0.950f, false},
    {22, 0.400f, 0.950f, false},
    {23, 0.400f, 0.950f, false},
    {24, 0.150f, 0.950f, false},
    {25, 0.150f, 0.950f, false},
    {26, 0.150f, 0.950f, false},
    {27, 0.150f, 0.950f, false},
    {28, 0.150f, 0.950f, false},
    {24, 0.150f, 0.950f, false},
    {29, 0.150f, 0.950f, false},
    {30, 0.150f, 0.950f, false},
    {31, 0.150f, 0.950f, false},
    {32, 0.150f, 0.950f, false},
    {33, 0.150f, 0.950f, false},
    {34, 0.150f, 0.950f, false},
    {35, 0.150f, 0.950f, false},
    {36, 0.150f, 0.950f, false},
    {37, 0.250f, 0.950f, false},
};
constexpr Group groups[] = {
    {0, 1}, // chips_intro
    {1, 1}, // chips_death
    {2, 3}, // chips_expand
    {5, 3}, // chips_retract
    {8, 4}, // chips_shoot
    {12, 1}, // chips_spin_loop
    {13, 8}, // chips_bounce
    {21, 3}, // vox_intro
    {24, 14}, // vox_idle
    {38, 1}, // vox_die
};
}

namespace cigar
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    CigarAttack, // dice_palace_cigar_attack, 4
    CigarDeath, // dice_palace_cigar_death, 1
    CigarDeathEnd, // dice_palace_cigar_death_end, 6
    CigarIntroEnd, // dice_palace_cigar_intro_end, 1
    CigarIntroStartLoop, // dice_palace_cigar_intro_start_loop, 1
    CigarTeleport, // dice_palace_cigar_teleport, 4
    CigarTeleportEnd, // dice_palace_cigar_teleport_end, 4
    CigarTeleportWarningLoop, // dice_palace_cigar_teleport_warning_loop, 1
    CigarVoxIntro, // cigar_vox_intro, 1
    CigarVoxPreTeleport, // cigar_vox_pre_teleport, 2
    CigarVoxDeath, // cigar_vox_death, 1
    CigarVoxWarning, // cigar_vox_warning, 3
};
constexpr Take takes[] = {
    {0, 1.000f, 1.000f, false},
    {1, 1.000f, 1.000f, false},
    {2, 1.000f, 1.000f, false},
    {3, 1.000f, 1.000f, false},
    {4, 1.000f, 1.000f, false},
    {5, 0.550f, 1.000f, false},
    {6, 0.550f, 1.000f, false},
    {7, 0.550f, 1.000f, false},
    {8, 0.550f, 1.000f, false},
    {9, 0.550f, 1.000f, false},
    {10, 0.550f, 1.000f, false},
    {11, 1.000f, 1.000f, false},
    {12, 0.000f, 1.000f, false},
    {13, 1.000f, 1.000f, false},
    {14, 1.000f, 1.000f, false},
    {15, 1.000f, 1.000f, false},
    {16, 1.000f, 1.000f, false},
    {17, 1.000f, 1.000f, false},
    {18, 1.000f, 1.000f, false},
    {19, 1.000f, 1.000f, false},
    {20, 1.000f, 1.000f, false},
    {21, 1.000f, 1.000f, false},
    {22, 0.500f, 1.000f, false},
    {23, 0.250f, 1.000f, false},
    {24, 0.250f, 1.000f, false},
    {25, 0.450f, 1.000f, false},
    {26, 0.250f, 1.000f, false},
    {27, 0.250f, 1.000f, false},
    {28, 0.350f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // dice_palace_cigar_attack
    {4, 1}, // dice_palace_cigar_death
    {5, 6}, // dice_palace_cigar_death_end
    {11, 1}, // dice_palace_cigar_intro_end
    {12, 1}, // dice_palace_cigar_intro_start_loop
    {13, 4}, // dice_palace_cigar_teleport
    {17, 4}, // dice_palace_cigar_teleport_end
    {21, 1}, // dice_palace_cigar_teleport_warning_loop
    {22, 1}, // cigar_vox_intro
    {23, 2}, // cigar_vox_pre_teleport
    {25, 1}, // cigar_vox_death
    {26, 3}, // cigar_vox_warning
};
}

namespace domino
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    DominoBirdAttack, // dice_palace_domino_bird_attack, 4
    DominoBoomerangDeath, // dice_palace_domino_boomerang_death, 5
    DominoDeath, // dice_palace_domino_death, 4
    DominoDeathStartLoop, // dice_palace_domino_death_start_loop, 1
    DominoIntro, // dice_palace_domino_intro, 1
    DominoIntroStartLoop, // dice_palace_domino_intro_start_loop, 1
    DominoProjectileAttack, // dice_palace_domino_projectile_attack, 4
    DominoBirdDive, // dice_palace_domino_bird_dive, 4
    SwingForward, // swing_forward, 1
    SwingBack, // swing_back, 1
    DiceProjectileBounce, // dice_projectile_bounce, 3
    DiceBirdDie, // dice_bird_die, 4
    BirdBirdFlap, // bird_bird_flap, 2
};
constexpr Take takes[] = {
    {0, 1.000f, 1.000f, false},
    {1, 1.000f, 1.000f, false},
    {2, 1.000f, 1.000f, false},
    {3, 1.000f, 1.000f, false},
    {4, 1.000f, 1.000f, false},
    {5, 1.000f, 1.000f, false},
    {6, 1.000f, 1.000f, false},
    {7, 1.000f, 1.000f, false},
    {8, 1.000f, 1.000f, false},
    {9, 1.000f, 1.000f, false},
    {10, 1.000f, 1.000f, false},
    {11, 1.000f, 1.000f, false},
    {12, 1.000f, 1.000f, false},
    {13, 1.000f, 1.000f, false},
    {14, 0.750f, 1.000f, false},
    {15, 0.350f, 1.000f, false},
    {16, 1.000f, 1.000f, false},
    {17, 1.000f, 1.000f, false},
    {18, 1.000f, 1.000f, false},
    {19, 1.000f, 1.000f, false},
    {20, 0.550f, 1.000f, false},
    {21, 0.550f, 1.000f, false},
    {22, 0.550f, 1.000f, false},
    {23, 0.550f, 1.000f, false},
    {24, 0.100f, 1.750f, false},
    {25, 0.100f, 1.750f, false},
    {26, 0.350f, 1.000f, false},
    {27, 0.350f, 1.000f, false},
    {28, 0.350f, 1.000f, false},
    {29, 0.700f, 0.700f, false},
    {30, 0.700f, 0.700f, false},
    {31, 0.700f, 0.700f, false},
    {29, 0.700f, 0.700f, false},
    {32, 0.150f, 1.350f, false},
    {33, 0.150f, 1.350f, false},
};
constexpr Group groups[] = {
    {0, 4}, // dice_palace_domino_bird_attack
    {4, 5}, // dice_palace_domino_boomerang_death
    {9, 4}, // dice_palace_domino_death
    {13, 1}, // dice_palace_domino_death_start_loop
    {14, 1}, // dice_palace_domino_intro
    {15, 1}, // dice_palace_domino_intro_start_loop
    {16, 4}, // dice_palace_domino_projectile_attack
    {20, 4}, // dice_palace_domino_bird_dive
    {24, 1}, // swing_forward
    {25, 1}, // swing_back
    {26, 3}, // dice_projectile_bounce
    {29, 4}, // dice_bird_die
    {33, 2}, // bird_bird_flap
};
}

namespace eightball
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    EightBallAttackDeathLoop, // dice_palace_eight_ball_attack_death_loop, 1
    EightBallAttackEnd, // dice_palace_eight_ball_attack_end, 4
    EightBallEightAttackFire, // dice_palace_eight_ball_eight_attack_fire, 4
    EightBallEightIntro, // dice_palace_eight_ball_eight_intro, 1
    EightBallAttackStart, // dice_palace_eight_ball_attack_start, 4
};
constexpr Take takes[] = {
    {0, 1.000f, 1.000f, false},
    {1, 0.750f, 1.000f, false},
    {2, 0.750f, 1.000f, false},
    {3, 0.750f, 1.000f, false},
    {4, 0.750f, 1.000f, false},
    {5, 0.550f, 1.000f, false},
    {6, 0.550f, 1.000f, false},
    {7, 0.550f, 1.000f, false},
    {8, 0.550f, 1.000f, false},
    {9, 1.000f, 1.000f, false},
    {10, 0.750f, 1.000f, false},
    {11, 0.750f, 1.000f, false},
    {12, 0.750f, 1.000f, false},
    {13, 0.750f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 1}, // dice_palace_eight_ball_attack_death_loop
    {1, 4}, // dice_palace_eight_ball_attack_end
    {5, 4}, // dice_palace_eight_ball_eight_attack_fire
    {9, 1}, // dice_palace_eight_ball_eight_intro
    {10, 4}, // dice_palace_eight_ball_attack_start
};
}

namespace horse
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    FlyingHorseAttack, // dice_palace_flying_horse_attack, 4
    FlyingHorseDeathLoop, // dice_palace_flying_horse_death_loop, 1
    FlyingHorseIntro, // dice_palace_flying_horse_intro, 1
    HorseVox, // dice_palace_horse_vox, 10
    DiceHorseTrot, // dice_horse_trot, 12
    DiceHorseDeath, // dice_horse_death, 1
    ProjectileExplo, // projectile_explo, 4
};
constexpr Take takes[] = {
    {0, 0.850f, 1.000f, false},
    {1, 0.850f, 1.000f, false},
    {2, 0.850f, 1.000f, false},
    {3, 0.850f, 1.000f, false},
    {4, 0.750f, 1.000f, false},
    {5, 0.700f, 1.000f, false},
    {6, 1.000f, 1.000f, false},
    {7, 1.000f, 1.000f, false},
    {8, 1.000f, 1.000f, false},
    {9, 1.000f, 1.000f, false},
    {10, 1.000f, 1.000f, false},
    {11, 1.000f, 1.000f, false},
    {12, 1.000f, 1.000f, false},
    {13, 1.000f, 1.000f, false},
    {14, 1.000f, 1.000f, false},
    {15, 1.000f, 1.000f, false},
    {16, 0.100f, 1.000f, false},
    {17, 0.100f, 1.000f, false},
    {18, 0.100f, 1.000f, false},
    {19, 0.100f, 1.000f, false},
    {20, 0.100f, 1.000f, false},
    {21, 0.100f, 1.000f, false},
    {22, 0.100f, 1.000f, false},
    {23, 0.100f, 1.000f, false},
    {24, 0.100f, 1.000f, false},
    {25, 0.100f, 1.000f, false},
    {26, 0.100f, 1.000f, false},
    {27, 0.100f, 1.000f, false},
    {28, 0.550f, 1.000f, false},
    {29, 0.550f, 1.000f, false},
    {30, 0.550f, 1.000f, false},
    {31, 0.550f, 1.000f, false},
    {32, 0.550f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // dice_palace_flying_horse_attack
    {4, 1}, // dice_palace_flying_horse_death_loop
    {5, 1}, // dice_palace_flying_horse_intro
    {6, 10}, // dice_palace_horse_vox
    {16, 12}, // dice_horse_trot
    {28, 1}, // dice_horse_death
    {29, 4}, // projectile_explo
};
}

namespace memory
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    MemoryMonkeyAttackEnd, // dice_palace_memory_monkey_attack_end, 4
    MemoryMonkeyDeath, // dice_palace_memory_monkey_death, 3
    MemoryMonkeyIntro, // dice_palace_memory_monkey_intro, 1
    MemoryMonkeyCraneMovement, // dice_palace_memory_monkey_crane_movement, 1
    MemoryMonkeyOpenToClose, // dice_palace_memory_monkey_open_to_close, 4
    ShakeSound, // shake_sound, 1
    VoxAngry, // vox_angry, 8
    VoxAnticipation, // vox_anticipation, 3
    MemoryMonkeyShake, // dice_palace_memory_monkey_shake, 3
    MemoryMonkeyOpenAttack, // dice_palace_memory_monkey_open_attack, 4
};
constexpr Take takes[] = {
    {0, 0.700f, 1.000f, false},
    {1, 0.700f, 1.000f, false},
    {2, 0.700f, 1.000f, false},
    {3, 0.700f, 1.000f, false},
    {4, 0.350f, 1.000f, false},
    {5, 0.350f, 1.000f, false},
    {6, 0.350f, 1.000f, false},
    {7, 1.000f, 1.000f, false},
    {8, 0.050f, 1.000f, false},
    {9, 0.750f, 1.000f, false},
    {10, 0.750f, 1.000f, false},
    {11, 0.750f, 1.000f, false},
    {12, 0.750f, 1.000f, false},
    {13, 0.100f, 1.000f, false},
    {14, 0.300f, 1.000f, false},
    {15, 0.300f, 1.000f, false},
    {16, 0.300f, 1.000f, false},
    {17, 0.300f, 1.000f, false},
    {18, 0.300f, 1.000f, false},
    {19, 0.300f, 1.000f, false},
    {20, 0.300f, 1.000f, false},
    {21, 0.300f, 1.000f, false},
    {22, 0.500f, 1.000f, false},
    {23, 0.500f, 1.000f, false},
    {24, 0.500f, 1.000f, false},
    {25, 0.400f, 1.000f, false},
    {26, 0.400f, 1.000f, false},
    {27, 0.400f, 1.000f, false},
    {28, 0.700f, 1.000f, false},
    {29, 0.700f, 1.000f, false},
    {30, 0.700f, 1.000f, false},
    {31, 0.700f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // dice_palace_memory_monkey_attack_end
    {4, 3}, // dice_palace_memory_monkey_death
    {7, 1}, // dice_palace_memory_monkey_intro
    {8, 1}, // dice_palace_memory_monkey_crane_movement
    {9, 4}, // dice_palace_memory_monkey_open_to_close
    {13, 1}, // shake_sound
    {14, 8}, // vox_angry
    {22, 3}, // vox_anticipation
    {25, 3}, // dice_palace_memory_monkey_shake
    {28, 4}, // dice_palace_memory_monkey_open_attack
};
}

namespace rabbit
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    RabbitAttackEnd, // dice_palace_rabbit_attack_end, 4
    RabbitAttackLoop, // dice_palace_rabbit_attack_loop, 1
    RabbitAttackStart, // dice_palace_rabbit_attack_start, 4
    RabbitIdleVox, // dice_palace_rabbit_idle_vox, 7
    RabbitIdleLoop, // dice_palace_rabbit_idle_loop, 1
    IntroContinue, // intro_continue, 1
    RabbitDeath, // dice_palace_rabbit_death, 4
    ProjectileExplo, // projectile_explo, 3
    ProjectileMagicStart, // projectile_magic_start, 3
    ProjectileLaser, // projectile_laser, 1
    StickTwirl, // stick_twirl, 3
    IdleRock, // idle_rock, 6
};
constexpr Take takes[] = {
    {0, 1.000f, 1.000f, false},
    {1, 1.000f, 1.000f, false},
    {2, 1.000f, 1.000f, false},
    {3, 1.000f, 1.000f, false},
    {4, 0.250f, 1.000f, false},
    {5, 1.000f, 1.000f, false},
    {6, 1.000f, 1.000f, false},
    {7, 1.000f, 1.000f, false},
    {8, 1.000f, 1.000f, false},
    {9, 0.350f, 0.750f, false},
    {10, 0.350f, 0.750f, false},
    {11, 0.350f, 0.750f, false},
    {12, 0.350f, 0.750f, false},
    {13, 0.350f, 0.750f, false},
    {14, 0.350f, 0.750f, false},
    {15, 0.350f, 0.750f, false},
    {4, 0.250f, 1.000f, false},
    {16, 1.000f, 1.000f, false},
    {17, 1.000f, 1.000f, false},
    {18, 1.000f, 1.000f, false},
    {19, 1.000f, 1.000f, false},
    {20, 1.000f, 1.000f, false},
    {21, 0.900f, 0.900f, false},
    {22, 0.900f, 0.900f, false},
    {23, 0.900f, 0.900f, false},
    {24, 0.100f, 0.900f, false},
    {25, 0.100f, 0.900f, false},
    {26, 0.100f, 0.900f, false},
    {27, 0.300f, 0.900f, false},
    {28, 0.100f, 1.000f, true},
    {29, 0.100f, 1.000f, true},
    {30, 0.100f, 1.000f, true},
    {31, 0.050f, 1.000f, false},
    {32, 0.050f, 1.000f, false},
    {33, 0.050f, 1.000f, false},
    {34, 0.050f, 1.000f, false},
    {35, 0.050f, 1.000f, false},
    {36, 0.050f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // dice_palace_rabbit_attack_end
    {4, 1}, // dice_palace_rabbit_attack_loop
    {5, 4}, // dice_palace_rabbit_attack_start
    {9, 7}, // dice_palace_rabbit_idle_vox
    {16, 1}, // dice_palace_rabbit_idle_loop
    {17, 1}, // intro_continue
    {18, 4}, // dice_palace_rabbit_death
    {22, 3}, // projectile_explo
    {25, 3}, // projectile_magic_start
    {28, 1}, // projectile_laser
    {29, 3}, // stick_twirl
    {32, 6}, // idle_rock
};
}

namespace roulette
{
// Clave del AudioManager y cuantas tomas tiene.
enum Key
{
    RouletteAttackEnd, // dice_palace_roulette_attack_end, 4
    RouletteAttackLoop, // dice_palace_roulette_attack_loop, 2
    RouletteAttackStart, // dice_palace_roulette_attack_start, 4
    RouletteDeath, // dice_palace_roulette_death, 4
    RouletteIntro, // dice_palace_roulette_intro, 1
    RouletteTravel, // dice_palace_roulette_travel, 4
    RouletteBallsEnd, // dice_palace_roulette_balls_end, 1
    RouletteBallsStart, // dice_palace_roulette_balls_start, 1
    RouletteBallsShootLoop, // dice_palace_roulette_balls_shoot_loop, 1
    RouletteBallsSplat, // dice_palace_roulette_balls_splat, 4
};
constexpr Take takes[] = {
    {0, 0.650f, 1.000f, false},
    {1, 0.650f, 1.000f, false},
    {2, 0.650f, 1.000f, false},
    {3, 0.650f, 1.000f, false},
    {4, 0.650f, 1.000f, false},
    {5, 0.650f, 1.000f, false},
    {6, 0.650f, 1.000f, false},
    {7, 0.650f, 1.000f, false},
    {8, 0.650f, 1.000f, false},
    {9, 0.650f, 1.000f, false},
    {10, 0.350f, 1.000f, false},
    {11, 0.350f, 1.000f, false},
    {12, 0.350f, 1.000f, false},
    {13, 0.350f, 1.000f, false},
    {14, 1.000f, 1.000f, false},
    {15, 0.250f, 1.000f, false},
    {16, 0.250f, 1.000f, false},
    {17, 0.250f, 1.000f, false},
    {18, 0.250f, 1.000f, false},
    {19, 0.650f, 1.000f, false},
    {20, 0.650f, 1.000f, false},
    {21, 0.650f, 1.000f, false},
    {22, 0.350f, 1.000f, false},
    {23, 0.350f, 1.000f, false},
    {24, 0.350f, 1.000f, false},
    {25, 0.350f, 1.000f, false},
};
constexpr Group groups[] = {
    {0, 4}, // dice_palace_roulette_attack_end
    {4, 2}, // dice_palace_roulette_attack_loop
    {6, 4}, // dice_palace_roulette_attack_start
    {10, 4}, // dice_palace_roulette_death
    {14, 1}, // dice_palace_roulette_intro
    {15, 4}, // dice_palace_roulette_travel
    {19, 1}, // dice_palace_roulette_balls_end
    {20, 1}, // dice_palace_roulette_balls_start
    {21, 1}, // dice_palace_roulette_balls_shoot_loop
    {22, 4}, // dice_palace_roulette_balls_splat
};
}

// En el orden de LEVEL_KING_DICE a LEVEL_DICE_ROULETTE.
constexpr Bank BANKS[] = {
    {"rey", 28, 15, rey::groups, rey::takes},
    {"booze", 37, 13, booze::groups, booze::takes},
    {"chips", 38, 10, chips::groups, chips::takes},
    {"cigar", 29, 12, cigar::groups, cigar::takes},
    {"domino", 34, 13, domino::groups, domino::takes},
    {"eightball", 14, 5, eightball::groups, eightball::takes},
    {"horse", 33, 7, horse::groups, horse::takes},
    {"memory", 32, 10, memory::groups, memory::takes},
    {"rabbit", 37, 12, rabbit::groups, rabbit::takes},
    {"roulette", 26, 10, roulette::groups, roulette::takes},
};
}
