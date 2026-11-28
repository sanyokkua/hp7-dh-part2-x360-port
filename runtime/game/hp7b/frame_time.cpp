// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Harry Potter and the Deathly Hallows - Part 2: Settings > Display >
// Gameplay Frame Rate (30, the game's own, or 60) and the [perf] line's world
// stats (game/frame_time.h). DH1's hook (hp7-dh-part1-x360-port,
// game/hp7/frame_time.cpp) on DH2's addresses, found by fingerprint
// (docs/PORTING.md section 4). The rule (frame_time_rule.h) is DH1's.
//
// How the game paces itself (EA Bright Light's engine, XDK 20500 D3D):
//   - At device creation (sub_8213FD90, 0x8213FF54) the game sets D3D's
//     present interval to TWO (SetRenderState_PresentInterval sub_82382F20:
//     stw r4,13872(r3); XDK 11775 had it at +13808).
//   - Each frame its present (sub_8213DD48) calls
//     SynchronizeToPresentationInterval (sub_82387C08: sub_823877E0 with no
//     front buffer) before Swap (sub_82387C10). sub_823877E0 packs the
//     interval (device +13872: 0/1 -> 1, 2 -> 2, 4 -> 3) into bits 8-11 of
//     the interrupt the command processor raises; two vblanks a frame is the
//     30 fps lock.
//   - Game time is measured: the main loop (sub_82370C08) updates the game
//     clock (0x82721258) once a frame with sub_821CC870, whose dt (+72,
//     seconds) is the gap since the last update, clamped to 100 ms (new in
//     DH2). Total ms at +48 (sub_821CC558).
//   - Movies are WMVs through the XDK's XMV player; its render call
//     (sub_823C2BD8, vtable slot 19) waits for the frame's time itself
//     (Sleep(ms - 5) at 0x823C360C, from the player's audio clock). The
//     movie keeps the game's own interval anyway, as in DH1: frames on the
//     cadence the console showed.
//
// So 60 needs one value changed: interval ONE for the interval packet while
// the setting is 60 and no movie is playing (the game's own TWO is put back
// after it). At Frame Rate 30 (guest vblank every other refresh) ONE always.
#include <stdafx.h>
#include <game/frame_time.h>
#include <game/movie_pacing.h>
#include <user/settings.h>
#include <video/frame_rate.h>

#include <atomic>
#include <chrono>
#include <cstring>

#include "frame_time_rule.h"

namespace
{
    constexpr uint32_t kDevicePresentInterval = 13872;  // D3D device: D3DRS_PRESENTINTERVAL
    constexpr uint32_t kGameClock = 0x82721258;         // sub_821CC870's clock object the game's world reads
    constexpr uint32_t kClockDt = 72;                   // float: the last update's seconds
    constexpr uint32_t kClockTotalMs = 48;              // u64: ms since the clock started


    std::atomic<uint64_t> s_frames{ 0 }, s_noStep{ 0 }, s_multiStep{ 0 };
    std::atomic<uint64_t> s_clockMs{ 0 };
    std::atomic<int64_t> s_lastMovieFrameNs{ 0 };

    int64_t NowNs()
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    uint32_t WantedInterval(uint32_t game)
    {
        const bool movie = hp7b::MoviePlaying(s_lastMovieFrameNs.load(std::memory_order_relaxed), NowNs());
        return hp7b::IntervalFor(game, settings::GetInt(settings::Id::GameplayFrameRate), video::FrameRate(), movie);
    }
}

// The XMV player renders a movie frame (it has waited for the frame's time).
PPC_FUNC_IMPL(__imp__sub_823C2BD8);
PPC_FUNC(sub_823C2BD8)
{
    __imp__sub_823C2BD8(ctx, base);
    const int64_t now = NowNs();
    const int64_t last = s_lastMovieFrameNs.exchange(now, std::memory_order_relaxed);
    if (!hp7b::MoviePlaying(last, now))
        fprintf(stderr, "[frame time] movie playing: the game's own interval while it plays\n");
}

PPC_FUNC_IMPL(__imp__sub_823877E0);
PPC_FUNC(sub_823877E0)
{
    const uint32_t device = ctx.r3.u32;
    const uint32_t game = PPC_LOAD_U32(device + kDevicePresentInterval);
    const uint32_t wanted = WantedInterval(game);
    if (wanted != game)
        PPC_STORE_U32(device + kDevicePresentInterval, wanted);
    __imp__sub_823877E0(ctx, base);
    if (wanted != game && PPC_LOAD_U32(device + kDevicePresentInterval) == wanted)
        PPC_STORE_U32(device + kDevicePresentInterval, game);
}

// A clock's update (once a frame each for the real-time and the game clock):
// the game clock's counted for the [perf] line.
PPC_FUNC_IMPL(__imp__sub_821CC870);
PPC_FUNC(sub_821CC870)
{
    const uint32_t clock = ctx.r3.u32;
    __imp__sub_821CC870(ctx, base);
    if (clock != kGameClock)
        return;
    const uint32_t bits = PPC_LOAD_U32(clock + kClockDt);
    float dt;
    std::memcpy(&dt, &bits, 4);
    s_frames.fetch_add(1, std::memory_order_relaxed);
    switch (hp7b::ClassifyStep(dt))
    {
    case hp7b::Step::None:
        s_noStep.fetch_add(1, std::memory_order_relaxed);
        break;
    case hp7b::Step::Multi:
        s_multiStep.fetch_add(1, std::memory_order_relaxed);
        break;
    case hp7b::Step::One:
        break;
    }
    s_clockMs.store(PPC_LOAD_U64(clock + kClockTotalMs), std::memory_order_relaxed);
}

namespace game
{
    // frames: game-clock updates (one a main-loop iteration); noStep: those
    // with no time (the game paused: menus, loading); multiStep: those that
    // covered two vblanks or more (all of them at 30 fps, few at 60);
    // snapped: none (the game clamps nothing that was seen).
    FrameTimeStats GetFrameTimeStats()
    {
        return { s_frames.load(std::memory_order_relaxed), s_noStep.load(std::memory_order_relaxed),
            s_multiStep.load(std::memory_order_relaxed), 0 };
    }

    double FrameClockMs()
    {
        return double(s_clockMs.load(std::memory_order_relaxed));
    }

    // game/movie_pacing.h: the VP6 player's last decoded frame.
    int64_t LastMovieFrameNs()
    {
        return s_lastMovieFrameNs.load(std::memory_order_relaxed);
    }
}
