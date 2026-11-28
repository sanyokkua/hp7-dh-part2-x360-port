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
    CHECK(Skippable("GAME:\\HD\\CS01.wmv"));
    CHECK(Skippable("GAME:\\HD\\CS03_A.wmv"));
    CHECK(Skippable("game:\\hd\\cs21.WMV"));
    CHECK(Skippable("GAME:\\HD\\CharacterHistory.wmv"));
    CHECK(Skippable("GAME:\\PAL\\CS10.wmv"));
    // the boot logos and the title's loop: the title handles the buttons itself
    CHECK(!Skippable("GAME:\\HD\\Logopt1.wmv"));
    CHECK(!Skippable("GAME:\\HD\\LogosLoop.wmv"));
    CHECK(!Skippable("game:\\hd\\logosloop.wmv"));
    // not movies
    CHECK(!Skippable("GAME:\\DH2_CS01.pck"));
    CHECK(!Skippable("GAME:\\HD\\DLA1_0.vp6"));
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
