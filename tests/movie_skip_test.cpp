// Cutscene skip (game/movie_skip.h): which movies can be skipped and when a Start or Back press ends one. The
// movie is ended through the player's own end of file (kernel/imports_file.cpp), never by forcing the game's state.
// From the repo root:
//   clang++ -std=c++20 -O2 -I runtime tests/movie_skip_test.cpp -o build/movie_skip_test && build/movie_skip_test
#include <game/movie_skip.h>

#include <cstdio>
#include <limits>

namespace
{
    int s_failures = 0;
#define CHECK(cond)                                                    \
    do                                                                 \
    {                                                                  \
        if (!(cond))                                                   \
        {                                                              \
            s_failures++;                                              \
            std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                              \
    } while (0)
}

int main()
{
    using namespace game::movieskip;

    // Story cutscenes: skippable.
    CHECK(Skippable("GAME:\\HD\\DLA1_0.vp6"));
    CHECK(Skippable("GAME:\\HD\\TSP1_0.vp6"));
    CHECK(Skippable("GAME:\\HD\\XL2_0_Combined.vp6"));
    CHECK(Skippable("game:\\hd\\mim_1_11_pt1.VP6"));
    // The boot logo and the title's loops and transitions answer the buttons themselves.
    CHECK(!Skippable("GAME:\\HD\\E3_logo.vp6"));
    CHECK(!Skippable("GAME:\\HD\\01_TO_SKULL.vp6"));
    CHECK(!Skippable("GAME:\\HD\\02_SKULL_LOOP.vp6"));
    CHECK(!Skippable("GAME:\\HD\\04_CLOUD_LOOP.vp6"));
    CHECK(!Skippable("GAME:\\HD\\06_FROM_SKULL_TO_DEATHEATER.vp6"));
    // Not a movie.
    CHECK(!Skippable("GAME:\\DH1_English.pck"));
    CHECK(!Skippable("save:\\auto.sav"));
    CHECK(!Skippable(""));

    const double never = std::numeric_limits<double>::infinity();
    // Pressed while it plays (the press is younger than the movie): ends it.
    CHECK(ShouldEnd(true, 12.0, 3.0));
    // Not skippable, no press, a press from before the movie opened (the A that chose New Game), or the first second.
    CHECK(!ShouldEnd(false, 12.0, 3.0));
    CHECK(!ShouldEnd(true, 12.0, never));
    CHECK(!ShouldEnd(true, 12.0, 20.0));
    CHECK(!ShouldEnd(true, 0.5, 0.2));
    CHECK(ShouldEnd(true, 1.0, 0.5));
    // A press younger than 250 ms may still become the Back + Start settings chord (opening the menu clears it).
    CHECK(!ShouldEnd(true, 12.0, 0.1));
    CHECK(ShouldEnd(true, 12.0, 0.25));

    if (s_failures)
        return 1;
    std::printf("movie_skip_test: ok\n");
    return 0;
}
