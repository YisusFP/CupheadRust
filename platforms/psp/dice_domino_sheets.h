#pragma once
// platforms/psp/pack_dice_domino.py. Include atlas_types.h first.
namespace dice_domino_art {
constexpr int pages = 16;
enum Clip { IntroStart, Intro, Idle, BirdAttack, BallAttack, DeathStart, Death, BirdLeft, BirdDropStart, BirdDrop, BirdDropEnd, BirdRight, BirdDeath, GemBlue, GemOrange, GemPink, GemLines, HitA, HitB, HitC, Blast, Poof, Top1, Top2, Mid1, Mid2, Btm1, Btm2, MeltStart, Melt, Dots, Portrait };
inline constexpr SpriteAnimDef clips[] = {
{0,6,24.00000f,true}, // IntroStart
{6,24,24.00000f,true}, // Intro
{30,55,24.00000f,true}, // Idle
{85,51,24.00000f,true}, // BirdAttack
{136,50,24.00000f,true}, // BallAttack
{186,14,24.00000f,true}, // DeathStart
{200,45,24.00000f,true}, // Death
{245,7,24.00000f,true}, // BirdLeft
{252,1,24.00000f,true}, // BirdDropStart
{253,12,24.00000f,true}, // BirdDrop
{265,1,24.00000f,true}, // BirdDropEnd
{266,7,24.00000f,true}, // BirdRight
{273,5,24.00000f,true}, // BirdDeath
{278,8,30.00000f,true}, // GemBlue
{286,8,30.00000f,true}, // GemOrange
{294,8,30.00000f,true}, // GemPink
{302,8,30.00000f,true}, // GemLines
{310,8,24.00000f,false}, // HitA
{318,6,24.00000f,false}, // HitB
{324,7,24.00000f,false}, // HitC
{331,15,24.00000f,false}, // Blast
{346,11,24.00000f,false}, // Poof
{357,3,12.00000f,true}, // Top1
{360,3,12.00000f,true}, // Top2
{363,3,12.00000f,true}, // Mid1
{366,3,12.00000f,true}, // Mid2
{369,3,12.00000f,true}, // Btm1
{372,3,12.00000f,true}, // Btm2
{375,6,24.00000f,false}, // MeltStart
{381,4,12.00000f,true}, // Melt
{385,6,12.00000f,true}, // Dots
{391,1,12.00000f,true}, // Portrait
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
}
namespace dice_domino_bg {
struct Key { float t, v, in, out; };
struct Track { uint8_t first, count; };
enum Curve { MidX, WallX, WallShadowX, HydraulicX, Tube1X, Back1X, Top1X, Tube2X, Tile1X, Tile2Y, Tile3Y, Tile4X, Tile5Y, TurnLeft, TurnRight };
inline constexpr Key keys[] = {
    {0.0000f, -425.0000f, 0.0000f, -15.0000f},
    {2.0000f, -455.0000f, -0.0000f, -0.0000f},
    {2.6667f, -445.0000f, -0.0000f, -0.0000f},
    {3.0000f, -450.0000f, -3.1000f, -3.1000f},
    {5.5000f, -428.0000f, 5.4000f, 5.4000f},
    {7.0000f, -425.0000f, 2.0000f, 0.0000f},
    {0.0000f, -130.8605f, 0.0000f, 17.4302f},
    {2.0000f, -96.0000f, 5.2291f, 5.2291f},
    {7.0000f, -130.8605f, -6.9721f, 0.0000f},
    {0.0000f, -417.0000f, 0.0000f, 30.5000f},
    {2.0000f, -356.0000f, 16.2500f, 16.2500f},
    {3.0000f, -354.0000f, -6.8750f, -6.8750f},
    {7.0000f, -417.0000f, -15.7500f, 0.0000f},
    {0.0000f, -2.5525f, 0.0000f, 10.2763f},
    {2.0000f, 18.0000f, 3.9953f, 3.9953f},
    {5.5000f, 10.0000f, -5.3270f, -5.3270f},
    {7.0000f, -2.5525f, -8.3683f, 0.0000f},
    {0.0000f, -442.0000f, 0.0000f, 23.5000f},
    {2.0000f, -395.0000f, 7.0500f, 7.0500f},
    {7.0000f, -442.0000f, -9.4000f, 0.0000f},
    {0.0000f, -205.6000f, 0.0000f, 4.3000f},
    {2.0000f, -197.0000f, -6.8500f, -6.8500f},
    {2.5000f, -206.0000f, 0.0000f, 0.0000f},
    {3.0000f, -197.0000f, 7.9250f, 7.9250f},
    {7.0000f, -205.6000f, -2.1500f, 0.0000f},
    {0.0000f, -264.0000f, 0.0000f, 4.5000f},
    {2.0000f, -255.0000f, -6.7500f, -6.7500f},
    {2.5000f, -264.0000f, 0.0000f, 0.0000f},
    {3.0000f, -255.0000f, 7.8750f, 7.8750f},
    {7.0000f, -264.0000f, -2.2500f, 0.0000f},
    {0.0000f, -404.0000f, 0.0000f, 23.5000f},
    {2.0000f, -357.0000f, 11.7500f, 11.7500f},
    {3.0000f, -357.0000f, -5.8750f, -5.8750f},
    {7.0000f, -404.0000f, -11.7500f, 0.0000f},
    {0.0000f, -509.0000f, 0.0000f, 14.6667f},
    {1.5000f, -487.0000f, 0.0000f, 0.0000f},
    {3.0000f, -509.0000f, -14.6667f, 0.0000f},
    {0.0000f, -365.0000f, 0.0000f, 30.6667f},
    {1.5000f, -319.0000f, -0.0000f, 0.0000f},
    {3.0000f, -365.0000f, -30.6667f, 0.0000f},
    {0.0000f, -274.0000f, 0.0000f, -12.6667f},
    {1.5000f, -293.0000f, -0.0000f, 0.0000f},
    {3.0000f, -274.0000f, 12.6667f, 0.0000f},
    {0.0000f, -322.0000f, 0.0000f, -3.3333f},
    {1.5000f, -327.0000f, 0.0000f, 0.0000f},
    {3.0000f, -322.0000f, 3.3333f, 0.0000f},
    {0.0000f, -319.0000f, 0.0000f, 4.9333f},
    {1.5000f, -311.6000f, -0.0000f, 0.0000f},
    {3.0000f, -319.0000f, -4.9333f, 0.0000f},
    {0.0000f, 0.0000f, 0.0000f, 120.0000f},
    {1.5000f, 180.0000f, 119.6667f, 119.6667f},
    {3.0000f, 359.0001f, 119.3334f, 0.0000f},
    {0.0000f, 359.0001f, 0.0000f, -119.3333f},
    {1.5000f, 180.0000f, -119.6667f, -119.6667f},
    {3.0000f, 0.0000f, -120.0001f, 0.0000f},
};
inline constexpr Track curves[] = {{0, 6}, {6, 3}, {9, 4}, {13, 4}, {17, 3}, {20, 5}, {25, 5}, {30, 4}, {34, 3}, {37, 3}, {40, 3}, {43, 3}, {46, 3}, {49, 3}, {52, 3}};
}
namespace dice_domino_art {
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_domino_bg {
constexpr int pages = 5;
constexpr int half_pages = 4; // Desde esta, a la mitad.
enum Clip { White, Far, Mid, Close, Cog4, Cog3, Casing, Cog2, Cog1, Under, Teeth, Floor, WallShadow, FloorShadow, Back1, Tube1, Top1, Back2, Tube2, Top2, Wall, BackWall, Tile4, Tile5, GearSmall, GearMid, GearBig, Wheel, Tile1, Tile2, Tile3, Vignette };
inline constexpr SpriteAnimDef clips[] = {
{0,1,12.00000f,true}, // White
{1,1,12.00000f,true}, // Far
{2,1,12.00000f,true}, // Mid
{3,1,12.00000f,true}, // Close
{4,1,12.00000f,true}, // Cog4
{5,1,12.00000f,true}, // Cog3
{6,1,12.00000f,true}, // Casing
{7,1,12.00000f,true}, // Cog2
{8,1,12.00000f,true}, // Cog1
{9,1,12.00000f,true}, // Under
{10,1,12.00000f,true}, // Teeth
{11,1,12.00000f,true}, // Floor
{12,1,12.00000f,true}, // WallShadow
{13,1,12.00000f,true}, // FloorShadow
{14,1,12.00000f,true}, // Back1
{15,1,12.00000f,true}, // Tube1
{16,1,12.00000f,true}, // Top1
{17,1,12.00000f,true}, // Back2
{18,1,12.00000f,true}, // Tube2
{19,1,12.00000f,true}, // Top2
{20,1,12.00000f,true}, // Wall
{21,3,12.00000f,true}, // BackWall
{24,1,12.00000f,true}, // Tile4
{25,1,12.00000f,true}, // Tile5
{26,1,12.00000f,true}, // GearSmall
{27,1,12.00000f,true}, // GearMid
{28,1,12.00000f,true}, // GearBig
{29,1,12.00000f,true}, // Wheel
{30,1,12.00000f,true}, // Tile1
{31,1,12.00000f,true}, // Tile2
{32,1,12.00000f,true}, // Tile3
{33,1,12.00000f,true}, // Vignette
};
inline constexpr float clip_scale[] = {
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
1.f,1.f,1.f,1.f,1.f,1.f,1.f,1.f,
};
inline const SpriteFrame* frames;
inline const SpritePart* parts;
inline const uint16_t* first;
}
namespace dice_domino_tab {
constexpr unsigned bytes = 15188;
// Reparte la memoria donde se leyo assets/dice_domino.tab.
inline void use(const unsigned char* at) {
    dice_domino_art::frames = reinterpret_cast<const SpriteFrame*>(at + 0);
    dice_domino_art::parts = reinterpret_cast<const SpritePart*>(at + 5488);
    dice_domino_art::first = reinterpret_cast<const uint16_t*>(at + 13104);
    dice_domino_bg::frames = reinterpret_cast<const SpriteFrame*>(at + 13888);
    dice_domino_bg::parts = reinterpret_cast<const SpritePart*>(at + 14364);
    dice_domino_bg::first = reinterpret_cast<const uint16_t*>(at + 15120);
}
}
