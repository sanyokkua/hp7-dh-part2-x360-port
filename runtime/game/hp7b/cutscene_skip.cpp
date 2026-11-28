// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Harry Potter and the Deathly Hallows - Part 2: the game's own cutscene skip
// on every story cutscene, first viewings included.
//
// The game skips a WMV cutscene with B (frontend screen ScreenSkipMovie,
// "(B) To skip movie"), and the skip stops the movie, its Wwise audio and the
// level script's timeline the game's own way. It offers it only for a movie
// this save has seen: sub_822DE628 (once per movie, from sub_82327928; the
// logos are left out before this) asks sub_8236F438 (save, hash) for the
// movie in a 32-slot seen list at save+308, which adds it and answers 0 the
// first time, 1 after. Only on 1 does it push the prompt and arm the skip
// ([0x8273AAB0] = 1, read by sub_822DE700 each movie frame: action 172 = B,
// pressed edge). sub_8236F438 has that one caller.
//
// So the seen list still records the movie, and the answer is always 1.
// A first skip of the port's own (an end of file to the XMV player on Start or
// Back) ended only the picture: the cutscene's sound played on, and where the
// level waits for the cutscene's timeline the screen stayed black for the rest
// of it (CS02: 140 s). docs/PORTING.md, "Cutscene skip".
#include <stdafx.h>
#include <cpu/ppc_context.h>
#include <kernel/function.h>

PPC_FUNC_IMPL(__imp__sub_8236F438);
PPC_FUNC(sub_8236F438)
{
    __imp__sub_8236F438(ctx, base);
    ctx.r3.u64 = 1;
}
