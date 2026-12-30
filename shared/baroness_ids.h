// Los identificadores de `BaronessView`, en el orden de los enums de core/src/levels/baroness/.
#pragma once
#include "ffi_core.h"

namespace bonbon
{
// Un cuadro de clip.
constexpr float FRAME = 1.f / 24;
// `BaronessView::boss_id`.
enum BossId { B_NONE, B_GUMBALL, B_WAFFLE, B_CANDY, B_CUPCAKE, B_JAW };
// `PieceKind` (view.rs).
enum PieceKind { P_NONE, P_PLATFORM, P_BARONESS, P_CHASE_BARONESS, P_CASTLE_WALL, P_HUSK, P_MINI, P_MINI_JAW,
                 P_CORN, P_BEAN, P_BUNCH, P_GUMBALL, P_SPLASH, P_HEAD, P_MINT, P_FX, P_DYING_JAW };
// `FxKind` (fx.rs).
enum FxKind { FX_NONE, FX_BEAN, FX_PINK_BEAN, FX_CORN, FX_GUM, FX_GHOST, FX_POOF };
// `CastleClip`, `LadyClip` y `MouthClip` (anim.rs).
enum CastleClip { C_IDLE, C_OPEN, C_OPEN_LOOP, C_CLOSE, C_TR4, C_TR10 = 10, C_TR11, C_CHASE, C_TOSS, C_DEATH, C_EASY };
enum LadyClip { L_HIDDEN, L_INTRO_START, L_INTRO, L_POP_UP, L_IDLE, L_SHOOT, L_LEAVE, L_MAD_START, L_MAD_LOOP,
                L_MAD_END, L_TO_IDLE_1, L_TO_IDLE_2, L_GRAB, L_PULL, L_BREAK, L_DEAD };
enum MouthClip { M_NONE, M_OPEN, M_CLOSE };

inline int pieces_of(const BaronessView &v)
{
    return v.n_pieces < BARONESS_MAX_PIECES ? v.n_pieces : int(BARONESS_MAX_PIECES);
}
}
