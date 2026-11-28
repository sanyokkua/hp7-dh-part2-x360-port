// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Harry Potter and the Deathly Hallows - Part 1: Settings > Display >
// Gameplay Frame Rate (30, the game's own, or 60) and the [perf] line's world
// stats (game/frame_time.h). docs/PORTING.md section "60 fps" has the evidence.
//
// How the game paces itself (EA Bright Light's engine, XDK 11775 D3D):
//   - At device creation (sub_820DE618, 0x820DE7D4) the game sets D3D's
//     present interval to TWO (SetRenderState_PresentInterval sub_82280BD0:
//     stw r4,13808(r3)) and never changes it on that device.
//   - Each frame its present (sub_820DBE88) calls
//     SynchronizeToPresentationInterval (sub_822857D8: sub_822853B0 with no
//     front buffer) before Swap (sub_822857E0). sub_822853B0 packs the
//     interval (device +13808: 0/1 -> 1, 2 -> 2, 4 -> 3) into bits 8-11 of
//     an interrupt the command processor raises; D3D's handler
//     (sub_82285158) holds that frame until the vblank count (+16760) reaches
//     the last flip's (+16768) plus the interval. Two vblanks a frame: the
//     30 fps lock, in the menus, the levels, the cutscenes and the movies.
//   - Game time is measured, not stepped: the main loop (sub_8226F7F8)
//     updates a real-time clock (0x824A9A10) and the game clock (0x824A9A60,
//     from sub_82268C50) once a frame with sub_821504A8, whose dt (+72,
//     seconds) is the timebase's gap since the last update (sub_820FE538).
//     The world, animation and audio take that dt; nothing counts frames.
//
//   - Except the VP6 movies (logos, menu backgrounds, story cutscenes): the
//     player (sub_8225D190) decodes one movie frame a game frame.
//
// So 60 needs one value changed: interval ONE for the interval packet while
// the setting is 60 and no movie is playing (the game's own TWO is put back
// after it, so the device state stays the game's). At Frame Rate 30 the guest
// vblank comes every other refresh (video/frame_rate.h), so the packet gets
// ONE too, or the game would show 15.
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
    constexpr uint32_t kDevicePresentInterval = 13808;  // D3D device: D3DRS_PRESENTINTERVAL
    constexpr uint32_t kGameClock = 0x824A9A60;         // sub_821504A8's clock object the game's world reads
    constexpr uint32_t kClockDt = 72;                   // float: the last update's seconds
    constexpr uint32_t kClockTotalMs = 48;              // u64: ms since the clock started

    constexpr uint32_t kMovieOpen = 496;                // VP6 player: its open stream (0: none)
    constexpr uint32_t kMovieFrames = 644;              // VP6 player: frames decoded

    std::atomic<uint64_t> s_frames{ 0 }, s_noStep{ 0 }, s_multiStep{ 0 };
    std::atomic<uint64_t> s_clockMs{ 0 };
    std::atomic<int64_t> s_lastMovieFrameNs{ 0 };

    int64_t NowNs()
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    uint32_t WantedInterval(uint32_t game)
    {
        const bool movie = hp7::MoviePlaying(s_lastMovieFrameNs.load(std::memory_order_relaxed), NowNs());
        return hp7::IntervalFor(game, settings::GetInt(settings::Id::GameplayFrameRate), video::FrameRate(), movie);
    }
}

// The VP6 movie player's frame (sub_8225D190, once a game frame from the main
// loop's sub_8226ADD8 and the front end): it decodes the stream's next frame
// for each game frame, with no clock of its own, so a movie at 60 fps plays
// twice as fast (DLA1_0.vp6: 77.6 s at 30, 40.2 s at 60). Its decoded frames
// mark a movie as playing, which keeps the game's 30.
PPC_FUNC_IMPL(__imp__sub_8225D190);
PPC_FUNC(sub_8225D190)
{
    const uint32_t player = ctx.r3.u32;
    const uint32_t before = PPC_LOAD_U32(player + kMovieFrames);
    __imp__sub_8225D190(ctx, base);
    if (PPC_LOAD_U32(player + kMovieOpen) != 0 && PPC_LOAD_U32(player + kMovieFrames) != before)
    {
        const int64_t now = NowNs();
        const int64_t last = s_lastMovieFrameNs.exchange(now, std::memory_order_relaxed);
        if (!hp7::MoviePlaying(last, now))
            fprintf(stderr, "[frame time] movie playing: 30 fps while it plays\n");
    }
}

// The interval packet (SynchronizeToPresentationInterval's, and Swap's when
// the device asks for it there): the interval wanted for this one packet.
PPC_FUNC_IMPL(__imp__sub_822853B0);
PPC_FUNC(sub_822853B0)
{
    const uint32_t device = ctx.r3.u32;
    const uint32_t game = PPC_LOAD_U32(device + kDevicePresentInterval);
    const uint32_t wanted = WantedInterval(game);
    if (wanted != game)
        PPC_STORE_U32(device + kDevicePresentInterval, wanted);
    __imp__sub_822853B0(ctx, base);
    if (wanted != game && PPC_LOAD_U32(device + kDevicePresentInterval) == wanted)
        PPC_STORE_U32(device + kDevicePresentInterval, game);
}

// A clock's update (once a frame each for the real-time and the game clock):
// the game clock's counted for the [perf] line.
PPC_FUNC_IMPL(__imp__sub_821504A8);
PPC_FUNC(sub_821504A8)
{
    const uint32_t clock = ctx.r3.u32;
    __imp__sub_821504A8(ctx, base);
    if (clock != kGameClock)
        return;
    const uint32_t bits = PPC_LOAD_U32(clock + kClockDt);
    float dt;
    std::memcpy(&dt, &bits, 4);
    s_frames.fetch_add(1, std::memory_order_relaxed);
    switch (hp7::ClassifyStep(dt))
    {
    case hp7::Step::None:
        s_noStep.fetch_add(1, std::memory_order_relaxed);
        break;
    case hp7::Step::Multi:
        s_multiStep.fetch_add(1, std::memory_order_relaxed);
        break;
    case hp7::Step::One:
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
