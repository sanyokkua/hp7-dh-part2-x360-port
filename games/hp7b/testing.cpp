// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Switches for tests, never a player's setting: each is an environment variable, and without them this file does nothing.
//   HP7B_TEST_CLOCK=1            logs every 5 s how far the game's clock and its steps went against the real time
//   HP7B_TEST_FINISH="90,150"    ends the running mission at these seconds of play after the first picture (a film: ends the film), as the developers' ForceMissionComplete does
//   HP7B_TEST_GOD=1              the developers' DeGodMode: the player cannot die
#include "ppc_recomp_shared.h"
#include "x360.h"

#include <cstdlib>
#include <string>
#include <time.h>

PPC_FUNC_IMPL(__imp__sub_821CC870);
PPC_FUNC_IMPL(__imp__sub_82222A90);
PPC_EXTERN_FUNC(sub_822D8BC0);

static std::string setting(const char *name) { const char *v = getenv(name); return v ? v : ""; }
static const bool test_clock = setting("HP7B_TEST_CLOCK") == "1", test_god = setting("HP7B_TEST_GOD") == "1";
static std::string finish_at = setting("HP7B_TEST_FINISH").find_first_not_of("0123456789.,") == std::string::npos ? setting("HP7B_TEST_FINISH") : "";
static uint32_t player_switches;                // the object with the player's developer variables

PPC_FUNC(sub_82222A90)                          // registers the player's developer variables. r3: their object
{
    player_switches = ctx.r3.u32;
    __imp__sub_82222A90(ctx, base);
}

PPC_FUNC(sub_821CC870)                          // the game's clock goes on, once a picture. r3: the clock (+40 the microseconds behind the timers, +48 total ms, +72 seconds of this step)
{
    constexpr uint32_t GAME_CLOCK = 0x82721258, MISSIONS = 0x8262CEB8, GOD = 0x30;
    const uint32_t clock = ctx.r3.u32;
    __imp__sub_821CC870(ctx, base);
    if (clock != GAME_CLOCK || (!test_clock && !test_god && finish_at.empty())) return;

    static uint64_t start, said, last;           // without the time in which the program stood still (loading, paused from outside)
    static double steps;
    static uint64_t total, timers, pictures;
    const uint64_t now = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    if (!start) start = said = now, total = PPC_LOAD_U64(clock + 48), timers = PPC_LOAD_U64(clock + 40), steps = 0;
    if (last && now - last > 1000000000ull) start += now - last, said = now, total = PPC_LOAD_U64(clock + 48), timers = PPC_LOAD_U64(clock + 40), steps = 0, pictures = 0;
    last = now;
    PPCRegister step;
    step.u32 = PPC_LOAD_U32(clock + 72);
    steps += step.f32, pictures++;
    if (test_clock && now - said >= 5000000000ull)
    {
        const double real = double(now - said) / 1e9;
        x360_log("clock", "%6.1f s: total %+.2f %%, timers %+.2f %%, steps %+.2f %%, %.1f pictures a second", double(now - start) / 1e9,
                 (double(PPC_LOAD_U64(clock + 48) - total) / 1000 / real - 1) * 100, (double(PPC_LOAD_U64(clock + 40) - timers) / 1e6 / real - 1) * 100, (steps / real - 1) * 100, double(pictures) / real);
        said = now, total = PPC_LOAD_U64(clock + 48), timers = PPC_LOAD_U64(clock + 40), steps = 0, pictures = 0;
    }
    if (test_god && player_switches) PPC_STORE_U8(player_switches + GOD, 1);
    if (!finish_at.empty() && double(now - start) / 1e9 >= atof(finish_at.c_str()))
    {
        const size_t comma = finish_at.find(',');
        finish_at = comma == std::string::npos ? "" : finish_at.substr(comma + 1);
        if (const uint32_t missions = PPC_LOAD_U32(MISSIONS))
        {
            x360_log("test", "the running mission is ended");
            PPCContext call = ctx;
            call.r3.u64 = missions;
            sub_822D8BC0(call, base);
        }
    }
}
