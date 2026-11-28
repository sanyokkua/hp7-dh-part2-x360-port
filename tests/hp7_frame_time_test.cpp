// SpeedBreaker. GPL-3.0-or-later (see COPYING).
//
// game/hp7/frame_time_rule.h: Deathly Hallows - Part 1's Gameplay Frame Rate.
// The game's present interval TWO becomes ONE for 60 fps unless a VP6 movie
// plays (and always at Frame Rate 30, where TWO would show 15); every other
// interval stays the game's; a game-clock dt is counted as no step, one
// vblank, or two and more.
// frame_time.cpp (the first argument) is read to check it hooks the packet
// and the clock update at the addresses the rule was measured at.
#include <game/hp7/frame_time_rule.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

namespace
{
    int s_failures = 0;
    void Check(bool ok, const char* what)
    {
        if (!ok)
        {
            fprintf(stderr, "FAIL: %s\n", what);
            s_failures++;
        }
    }
}

int main(int argc, char** argv)
{
    using namespace hp7;

    // The setting at 30 with the guest vblank at 60: the game's own TWO.
    Check(IntervalFor(kIntervalTwo, 30, 60, false) == kIntervalTwo, "30 fps keeps TWO");
    // 60: ONE.
    Check(IntervalFor(kIntervalTwo, 60, 60, false) == kIntervalOne, "60 fps gives ONE");
    // A VP6 movie (one movie frame a game frame) keeps the game's 30.
    Check(IntervalFor(kIntervalTwo, 60, 60, true) == kIntervalTwo, "a movie keeps TWO at 60");
    Check(IntervalFor(kIntervalTwo, 30, 60, true) == kIntervalTwo, "a movie keeps TWO at 30");
    // Frame Rate 30 (a guest vblank every other refresh): ONE is 30 already.
    for (bool movie : { false, true })
    {
        Check(IntervalFor(kIntervalTwo, 30, 30, movie) == kIntervalOne, "Frame Rate 30 gives ONE (not 15 fps)");
        Check(IntervalFor(kIntervalTwo, 60, 30, movie) == kIntervalOne, "Frame Rate 30 with 60 set gives ONE");
    }
    // Intervals the game didn't set to TWO are never touched.
    for (uint32_t game : { kIntervalDefault, kIntervalOne, 4u, 0x80000000u })
        for (int fps : { 30, 60 })
            for (int rate : { 30, 60 })
                for (bool movie : { false, true })
                    Check(IntervalFor(game, fps, rate, movie) == game, "other intervals stay the game's");

    // A movie plays while its frames keep coming.
    constexpr int64_t ms = 1'000'000;
    Check(!MoviePlaying(0, 5000 * ms), "no movie frame yet");
    Check(MoviePlaying(5000 * ms, 5033 * ms), "the next 30 fps frame");
    Check(MoviePlaying(5000 * ms, 5000 * ms + kMovieQuietNs), "at the bound");
    Check(!MoviePlaying(5000 * ms, 5000 * ms + kMovieQuietNs + 1), "past the bound: over");
    Check(!MoviePlaying(5000 * ms, 9000 * ms), "seconds later: over");

    // Game-clock steps.
    Check(ClassifyStep(0.0f) == Step::None, "paused clock: no step");
    Check(ClassifyStep(-0.001f) == Step::None, "negative dt: no step");
    Check(ClassifyStep(1.0f / 60.0f) == Step::One, "one vblank");
    Check(ClassifyStep(0.020f) == Step::One, "a little late: still one");
    Check(ClassifyStep(1.0f / 30.0f) == Step::Multi, "30 fps: two vblanks");
    Check(ClassifyStep(0.1f) == Step::Multi, "a hitch: several");

    // The hook file uses the addresses the rule belongs to.
    if (argc > 1)
    {
        std::ifstream in(argv[1]);
        std::stringstream ss;
        ss << in.rdbuf();
        const std::string src = ss.str();
        Check(!src.empty(), "frame_time.cpp read");
        Check(src.find("PPC_FUNC(sub_822853B0)") != std::string::npos, "hooks the interval packet sub_822853B0");
        Check(src.find("PPC_FUNC(sub_821504A8)") != std::string::npos, "hooks the clock update sub_821504A8");
        Check(src.find("PPC_FUNC(sub_8225D190)") != std::string::npos, "hooks the VP6 player's frame sub_8225D190");
        Check(src.find("hp7::MoviePlaying") != std::string::npos, "the packet asks whether a movie plays");
        Check(src.find("13808") != std::string::npos, "the device's interval at +13808");
        Check(src.find("hp7::IntervalFor") != std::string::npos, "the packet uses IntervalFor");
        Check(src.find("hp7::ClassifyStep") != std::string::npos, "the clock uses ClassifyStep");
    }

    if (s_failures == 0)
        printf("hp7_frame_time_test: all passed\n");
    return s_failures == 0 ? 0 : 1;
}
