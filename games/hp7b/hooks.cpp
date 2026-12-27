// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Places where this game needs the port's help. Addresses: default.xex, USA (docs/games/hp7b.md).
#include "ppc_recomp_shared.h"
#include "host/host.h"
#include "x360.h"

#include <atomic>
#include <cmath>
#include <cstdlib>
#include <time.h>

PPC_FUNC_IMPL(__imp__sub_82152428);
PPC_FUNC_IMPL(__imp__sub_82188E08);
PPC_FUNC_IMPL(__imp__sub_82198660);
PPC_FUNC_IMPL(__imp__sub_821CC558);
PPC_FUNC_IMPL(__imp__sub_823877E0);
PPC_FUNC_IMPL(__imp__sub_823C2BD8);
PPC_FUNC_IMPL(__imp__sub_8236F438);

// ---- the frame rate ------------------------------------------------------------------------------------------------------------
// The game asks Direct3D once, when it makes the device, to show each picture for two refreshes: 30 a second. Its world follows the measured
// time, so one refresh gives 60 at the same speed. While a film plays (also behind the title and the main menu) it keeps two, the film's own rate.
static uint64_t now_ms() { return clock_gettime_nsec_np(CLOCK_UPTIME_RAW) / 1000000; }
extern std::atomic<int> play_vblanks;            // the Frame Rate row (game.cpp)
static std::atomic<uint64_t> film_at{0};        // when a film last drew a picture; 0: never
static std::atomic<bool> world_drawn{false};    // since the last picture

PPC_FUNC(sub_823C2BD8)                          // the film player draws a picture
{
    film_at = now_ms();
    __imp__sub_823C2BD8(ctx, base);
}

PPC_FUNC(sub_823877E0)                          // tells the GPU how long the next picture stays. r3: the device
{
    constexpr uint32_t INTERVAL = 13872, TWO = 2, ONE = 1;
    constexpr uint64_t FILM_ENDS = 250;         // milliseconds without a new picture of the film
    const uint32_t place = ctx.r3.u32 + INTERVAL;
    const uint64_t film = film_at;
    const bool plays = film && now_ms() - film <= FILM_ENDS;
    const bool fast = play_vblanks == 1 && PPC_LOAD_U32(place) == TWO && !plays;
    // Aspect Ratio: a film and the main menu in front of one keep 16:9, until the world is drawn again. The menu's backdrop has nothing beyond it.
    if (const bool world = world_drawn.exchange(false); plays) host_settings.own_shape = true;
    else if (world) host_settings.own_shape = false;
    host_settings.picture_vblanks = fast ? 1 : 2;       // the window shows at the same pace
    if (fast) PPC_STORE_U32(place, ONE);
    __imp__sub_823877E0(ctx, base);
    if (fast && PPC_LOAD_U32(place) == ONE) PPC_STORE_U32(place, TWO);
}

// The time that the game's timers and many movements read (clock +40, +56) grows by whole milliseconds: at 30 a second by 33 of 33.3, at 60 it
// would be 16 of 16.7, so they would run 3 % slower than at 30. At 60 a picture adds half of what the game adds for twice the time.
PPC_FUNC(sub_821CC558)                          // the clock goes on. r3: the clock (+16 ticks now, +32 ticks at the last picture), r4: microseconds
{
    constexpr uint64_t LONGEST = 100000;        // the game's own limit for one picture
    static const char *const old = getenv("HP7B_TEST_OLD_CLOCK");
    const bool pictures = ctx.lr == 0x821CC91C && host_settings.picture_vblanks == 1 && !(old && *old == '1');    // the time of a picture, at 60 now
    const uint64_t ticks = PPC_LOAD_U64(ctx.r3.u32 + 16) - PPC_LOAD_U64(ctx.r3.u32 + 32), us = ticks * 1000000 / X360_TIMEBASE_HZ;
    if (pictures && us < LONGEST && ctx.r4.u64 == us / 1000 * 1000) ctx.r4.u64 = us * 2 / 1000 * 500;
    __imp__sub_821CC558(ctx, base);
}

// ---- skipping films ------------------------------------------------------------------------------------------------------------
// The game lets the player skip a film with B, but only one this save has seen. This function notes a film in the save's list and answers whether
// it was there. It still notes; the answer is always yes, so B works the first time too. The game's own skip also ends the film's sound and
// lets the level go on.
PPC_FUNC(sub_8236F438)
{
    __imp__sub_8236F438(ctx, base);
    ctx.r3.u64 = 1;
}

// ---- the picture's shape -------------------------------------------------------------------------------------------------------
// Aspect Ratio (engine/x360/host/picture_look.h): the finished picture is stretched to its shape, so what is drawn gets narrower or lower first.
// The world then shows more; the status display, which has a camera of its own, stays in the middle. Films and the main menu: sub_823877E0.
// A projection is made from f1, the angle from side to side (1 / tan of its half scales x), and f2, the shape (f2 / tan scales y).
static void fit_view(PPCRegister &angle, PPCRegister &aspect)
{
    const PictureShape s = host_picture_shape();
    if (s.original()) return;
    angle.f64 = (float)(2 * std::atan(std::tan(angle.f64 / 2) / s.x));
    aspect.f64 = (float)(aspect.f64 * s.y / s.x);
}

PPC_FUNC(sub_82188E08)                          // a camera of the world gets its projection; it keeps both numbers, also for what lies in view
{
    world_drawn = true;
    fit_view(ctx.f1, ctx.f2);
    __imp__sub_82188E08(ctx, base);
}

PPC_FUNC(sub_82198660)                          // what the shadows must cover. r4: gets nearest, farthest, the camera's angle and the renderer's own shape
{
    const uint32_t shape = ctx.r4.u32 + 12;
    __imp__sub_82198660(ctx, base);
    PPCRegister angle{}, aspect;                // the angle is the camera's and fits already
    aspect.f64 = *guest<bef32>(shape);
    fit_view(angle, aspect);
    *guest<bef32>(shape) = (float)aspect.f64;
}

PPC_FUNC(sub_82152428)                          // makes a projection
{
    if (ctx.lr == 0x822CD050) fit_view(ctx.f1, ctx.f2);     // for the status display and menus
    __imp__sub_82152428(ctx, base);
}
