// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Deathly Hallows - Part 2's Gameplay Frame Rate (game/hp7b/frame_time.cpp; DH1's rule, unchanged):
// the decisions, header only, so tests/hp7_frame_time_test.cpp checks them
// without the game.
#pragma once
#include <cstdint>

namespace hp7b
{
    // D3D present intervals as the device keeps them (device +13808).
    inline constexpr uint32_t kIntervalDefault = 0;  // D3DPRESENT_INTERVAL_DEFAULT: one vblank
    inline constexpr uint32_t kIntervalOne = 1;
    inline constexpr uint32_t kIntervalTwo = 2;      // the game's own, set once at device creation

    // The interval the next interval packet gets: the game's TWO becomes ONE
    // when the player asked for 60 (`gameplayFps`, the setting) with the guest
    // vblank at 60 Hz (`frameRate` 60) and no movie is playing (`movie`:
    // the player decodes one movie frame a game frame, so a movie keeps 30),
    // or when Frame Rate is 30 (the guest vblank comes every other refresh:
    // ONE is already 30, TWO would be 15). Any other interval the game asks
    // for is left as it is.
    inline uint32_t IntervalFor(uint32_t game, int gameplayFps, int frameRate, bool movie)
    {
        if (game != kIntervalTwo)
            return game;
        if (frameRate == 30)
            return kIntervalOne;
        if (gameplayFps == 60 && !movie)
            return kIntervalOne;
        return game;
    }

    // A movie is playing while its frames keep coming: the last one at most
    // this long ago (they come every 33 ms at 30 fps; a few late ones and a
    // load's hitch stay inside it).
    inline constexpr int64_t kMovieQuietNs = 250'000'000;
    inline bool MoviePlaying(int64_t lastMovieFrameNs, int64_t nowNs)
    {
        return lastMovieFrameNs != 0 && nowNs - lastMovieFrameNs <= kMovieQuietNs;
    }

    // A game-clock update's dt (seconds) for the [perf] line: no time (the
    // game clock paused: menus, loading screens), one vblank's worth, or two
    // and more (every frame at 30 fps; a late frame at 60). The bound sits
    // halfway between one 60 Hz vblank (16.7 ms) and two (33.3 ms).
    enum class Step
    {
        None,
        One,
        Multi
    };
    inline Step ClassifyStep(float dt)
    {
        if (!(dt > 0.0f))
            return Step::None;
        return dt < 0.025f ? Step::One : Step::Multi;
    }
}
