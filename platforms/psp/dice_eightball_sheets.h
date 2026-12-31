#pragma once
// platforms/psp/pack_dice_eightball.py. Include atlas_types.h first.
namespace dice_eightball_art {
constexpr int pages = 14;
enum Clip { IntroStart, Intro, RightIdle, RightToMiddle, MiddleIdle, MiddleToLeft, LeftIdle, LeftToMiddle, MiddleToRight, AttackStart, Attack, AttackEnd, Death, ASmashStart, ASmashLoop, ASmashEnd, AIdle, AJump, AJumpBoil, ATurn, AFlipBoil, AFlipSmash, AFlipIdle, AFlipJump, AFlipJumpBoil, BSmashStart, BSmashLoop, BSmashEnd, BIdle, BJump, BJumpBoil, BTurn, BFlipBoil, BFlipSmash, BFlipIdle, BFlipJump, BFlipJumpBoil, CSmashStart, CSmashLoop, CSmashEnd, CIdle, CJump, CJumpBoil, CTurn, CFlipBoil, CFlipSmash, CFlipIdle, CFlipJump, CFlipJumpBoil, Portal, SplashBack, SplashFront, Shadow, DustBack, DustFront, Shot, Charge, ChargeBack, Flash, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,3,12.00000f,true}, // IntroStart
{3,13,24.00000f,true}, // Intro
{16,20,24.00000f,true}, // RightIdle
{36,7,24.00000f,true}, // RightToMiddle
{43,8,24.00000f,true}, // MiddleIdle
{51,7,24.00000f,true}, // MiddleToLeft
{58,20,24.00000f,true}, // LeftIdle
{78,7,24.00000f,true}, // LeftToMiddle
{85,7,24.00000f,true}, // MiddleToRight
{92,7,24.00000f,true}, // AttackStart
{99,3,24.00000f,true}, // Attack
{102,6,24.00000f,true}, // AttackEnd
{108,8,24.00000f,true}, // Death
{116,8,24.00000f,false}, // ASmashStart
{124,1,24.00000f,false}, // ASmashLoop
{125,7,24.00000f,false}, // ASmashEnd
{132,3,12.00000f,true}, // AIdle
{135,5,24.00000f,false}, // AJump
{140,3,12.00000f,true}, // AJumpBoil
{143,7,24.00000f,false}, // ATurn
{150,3,12.00000f,true}, // AFlipBoil
{153,6,24.00000f,false}, // AFlipSmash
{159,3,12.00000f,true}, // AFlipIdle
{162,5,24.00000f,false}, // AFlipJump
{167,4,12.00000f,true}, // AFlipJumpBoil
{171,8,24.00000f,false}, // BSmashStart
{179,1,24.00000f,false}, // BSmashLoop
{180,7,24.00000f,false}, // BSmashEnd
{187,3,12.00000f,true}, // BIdle
{190,5,24.00000f,false}, // BJump
{195,3,12.00000f,true}, // BJumpBoil
{198,7,24.00000f,false}, // BTurn
{205,3,12.00000f,true}, // BFlipBoil
{208,6,24.00000f,false}, // BFlipSmash
{214,3,12.00000f,true}, // BFlipIdle
{217,5,24.00000f,false}, // BFlipJump
{222,4,12.00000f,true}, // BFlipJumpBoil
{226,8,24.00000f,false}, // CSmashStart
{234,1,24.00000f,false}, // CSmashLoop
{235,7,24.00000f,false}, // CSmashEnd
{242,3,12.00000f,true}, // CIdle
{245,5,24.00000f,false}, // CJump
{250,3,12.00000f,true}, // CJumpBoil
{253,7,24.00000f,false}, // CTurn
{260,3,12.00000f,true}, // CFlipBoil
{263,6,24.00000f,false}, // CFlipSmash
{269,3,12.00000f,true}, // CFlipIdle
{272,5,24.00000f,false}, // CFlipJump
{277,4,12.00000f,true}, // CFlipJumpBoil
{281,3,24.00000f,true}, // Portal
{284,10,24.00000f,true}, // SplashBack
{294,10,24.00000f,true}, // SplashFront
{304,4,24.00000f,false}, // Shadow
{308,17,24.00000f,false}, // DustBack
{325,17,24.00000f,false}, // DustFront
{342,16,24.00000f,true}, // Shot
{358,14,24.00000f,false}, // Charge
{372,14,24.00000f,false}, // ChargeBack
{386,9,24.00000f,true}, // Flash
{395,1,12.00000f,true}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
struct Hole { int16_t x, y, w, h; };
inline constexpr Hole holes[] = {
    {-52, 39, 105, 77}, // 8ball_shoot_mask_0001
    {-65, 18, 126, 92}, // 8ball_shoot_mask_0002
    {-73, 26, 149, 86}, // 8ball_shoot_mask_0003
    {-90, -30, 175, 132}, // 8ball_shoot_mask_0004
    {-100, -77, 188, 176}, // 8ball_shoot_mask_0005
    {-97, -93, 190, 190}, // 8ball_shoot_mask_0006
    {-101, -105, 195, 189}, // 8ball_shoot_mask_0007
    {-107, -113, 205, 186}, // 8ball_shoot_mask_0008
    {-97, -111, 195, 173}, // 8ball_shoot_mask_0009
    {-109, -125, 217, 198}, // 8ball_shoot_mask_00010
    {-101, -105, 195, 189}, // 8ball_shoot_mask_0007
    {-97, -93, 190, 190}, // 8ball_shoot_mask_0006
    {-100, -77, 188, 176}, // 8ball_shoot_mask_0005
    {-90, -30, 175, 132}, // 8ball_shoot_mask_0004
    {-73, 26, 149, 86}, // 8ball_shoot_mask_0003
    {-73, 26, 149, 86}, // 8ball_shoot_mask_0003
};
}
namespace dice_eightball_bg {
struct Key { float t, v, in, out; };
struct Track { uint8_t first, count; };
inline constexpr Key keys[] = {
    {0.f, 1.f, 0.f, -0.00448f},
    {5.f, 0.9776f, 2.61934e-10f, 0.f},
    {10.f, 1.f, 0.00448f, 0.f},
    {0.f, 1.f, 0.f, -0.00448f},
    {5.f, 0.9776f, 2.61934e-10f, 0.f},
    {10.f, 1.f, 0.00448f, 0.f},
    {0.f, 382.f, 0.f, 0.f},
    {1.f, 382.f, 0.f, 0.f},
    {2.f, 382.f, 0.f, 0.f},
    {0.f, -133.f, 0.f, 9.f},
    {1.f, -124.f, 0.f, 0.f},
    {2.f, -133.f, -9.f, 0.f},
    {0.f, 0.f, 0.f, 0.411168f},
    {2.f, 0.822337f, -1.19209e-07f, 0.f},
    {4.f, 0.f, -0.411168f, 0.f},
    {0.f, -209.f, 0.f, 0.f},
    {1.5f, -209.f, 0.f, 0.f},
    {5.f, -209.f, 0.f, 0.f},
    {6.f, -209.f, 0.f, 0.f},
    {0.f, 157.f, 0.f, -1.33333f},
    {1.5f, 155.f, 0.904762f, 0.904762f},
    {5.f, 166.f, -2.92857f, -2.92857f},
    {6.f, 157.f, -9.f, 0.f},
    {0.f, 1.f, 0.f, -0.0166667f},
    {3.f, 0.95f, 1.04774e-09f, 0.f},
    {6.f, 1.f, 0.0166667f, 0.f},
    {0.f, 1.f, 0.f, -0.0166667f},
    {3.f, 0.95f, 1.04774e-09f, 0.f},
    {6.f, 1.f, 0.0166667f, 0.f},
    {0.f, -614.673f, 0.f, 0.f},
    {1.f, -614.673f, 0.f, 0.f},
    {2.f, -614.673f, 0.f, 0.f},
    {0.f, 122.028f, 0.f, 17.9724f},
    {1.f, 140.f, 0.f, 0.f},
    {2.f, 122.028f, -17.9724f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {1.f, 1.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, -0.02f},
    {1.f, 0.98f, -0.02f, 0.f},
    {0.f, -130.f, 0.f, 0.f},
    {2.f, -130.f, 0.f, 0.f},
    {4.f, -130.f, 0.f, 0.f},
    {0.f, 338.f, 0.f, 13.f},
    {2.f, 364.f, 0.f, 0.f},
    {4.f, 338.f, -13.f, 0.f},
    {0.f, 542.f, 0.f, 0.f},
    {1.f, 542.f, 0.f, 0.f},
    {2.f, 542.f, 0.f, 0.f},
    {0.f, 309.839f, 0.f, -5.83908f},
    {1.f, 304.f, 0.f, 0.f},
    {2.f, 309.839f, 5.83908f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.416667f, 1.f, 0.f, 0.f},
    {1.f, 1.f, -0.02f, -0.02f},
    {1.5f, 0.98f, 0.f, 0.f},
    {2.f, 1.f, 0.04f, 0.f},
    {0.f, 1.f, 0.f, -0.048f},
    {0.416667f, 0.98f, -0.00685714f, -0.00685714f},
    {1.f, 1.f, 0.0171429f, 0.0171428f},
    {1.5f, 1.f, 0.f, 0.f},
    {2.f, 1.f, 0.f, 0.f},
    {0.f, 586.f, 0.f, -5.5f},
    {2.f, 575.f, 0.f, 0.f},
    {4.f, 586.f, 5.5f, 0.f},
    {0.f, 198.839f, 0.f, 0.0804596f},
    {2.f, 199.f, 0.f, 0.f},
    {4.f, 198.839f, -0.0804596f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {2.f, 1.f, 0.f, 0.f},
    {4.f, 1.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, -0.00999999f},
    {2.f, 0.98f, 0.f, 0.f},
    {4.f, 1.f, 0.00999999f, 0.f},
    {0.f, -596.944f, 0.f, 0.f},
    {2.f, -596.944f, 0.f, 0.f},
    {4.00042f, -596.944f, 0.f, 0.f},
    {6.f, -596.944f, 0.f, 0.f},
    {0.f, 13.8391f, 0.f, -5.41954f},
    {2.f, 3.f, 8.03799f, 8.03799f},
    {4.00042f, 46.f, 2.70587f, 2.70585f},
    {6.f, 13.8391f, -16.0838f, 0.f},
    {0.f, -484.696f, 0.f, 0.f},
    {1.f, -484.696f, 0.f, 0.f},
    {2.f, -484.696f, 0.f, 0.f},
    {0.f, 261.839f, 0.f, -4.83908f},
    {1.f, 257.f, 0.f, 0.f},
    {2.f, 261.839f, 4.83908f, 0.f},
    {0.f, 1.f, 0.f, -0.0834972f},
    {1.f, 0.916503f, 0.f, 0.f},
    {2.f, 1.f, 0.0834972f, 0.f},
    {0.f, 1.f, 0.f, -0.0834972f},
    {1.f, 0.916503f, 0.f, 0.f},
    {2.f, 1.f, 0.0834972f, 0.f},
};
inline constexpr Track tracks[][5] = {
    {{0, 0}, {0, 0}, {0, 3}, {3, 3}, {6, 0}},
    {{6, 3}, {9, 3}, {12, 0}, {12, 0}, {12, 0}},
    {{12, 0}, {12, 0}, {12, 0}, {12, 0}, {12, 3}},
    {{15, 4}, {19, 4}, {23, 3}, {26, 3}, {29, 0}},
    {{29, 3}, {32, 3}, {35, 2}, {37, 2}, {39, 0}},
    {{39, 3}, {42, 3}, {45, 0}, {45, 0}, {45, 0}},
    {{45, 3}, {48, 3}, {51, 5}, {56, 5}, {61, 0}},
    {{61, 3}, {64, 3}, {67, 3}, {70, 3}, {73, 0}},
    {{73, 4}, {77, 4}, {81, 0}, {81, 0}, {81, 0}},
    {{81, 3}, {84, 3}, {87, 3}, {90, 3}, {93, 0}},
};
inline constexpr float lengths[] = {10.f, 2.f, 4.f, 6.f, 2.f, 4.f, 2.f, 4.f, 6.f, 2.f};
}
namespace dice_eightball_art {
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_eightball_bg {
constexpr int pages = 5;
enum Clip { Back, Red, Cue, Rack, Blue, Green, Purple, Stripe, Orange, Yolk, Table, FrontCue, FrontRed, FrontStripe };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // Back
{1,1,12.00000f,true}, // Red
{2,1,12.00000f,true}, // Cue
{3,1,12.00000f,true}, // Rack
{4,1,12.00000f,true}, // Blue
{5,1,12.00000f,true}, // Green
{6,1,12.00000f,true}, // Purple
{7,1,12.00000f,true}, // Stripe
{8,1,12.00000f,true}, // Orange
{9,1,12.00000f,true}, // Yolk
{10,1,12.00000f,true}, // Table
{11,1,12.00000f,true}, // FrontCue
{12,1,12.00000f,true}, // FrontRed
{13,1,12.00000f,true}, // FrontStripe
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_eightball_tab {
constexpr unsigned bytes = 13896;
// Reparte la memoria donde se leyo assets/dice_eightball.tab.
inline void use(const unsigned char* at) {
    dice_eightball_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_eightball_art::parts = reinterpret_cast<const SpritePart*>(at + 5544);
    dice_eightball_art::first = reinterpret_cast<const uint16_t*>(at + 12544);
    dice_eightball_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 13336);
    dice_eightball_bg::parts = reinterpret_cast<const SpritePart*>(at + 13532);
    dice_eightball_bg::first = reinterpret_cast<const uint16_t*>(at + 13868);
}
}
