// Tests for DH2's Internal Resolution Auto (runtime/video/scale_budget.cpp:
// Hp7bScaleBudget): at the Gameplay Frame Rate 60 an M1 Pro-class integrated
// GPU gets 1x (2x is 20.7-21.9 ms of GPU a frame, 1.5x 17.4-18.3 ms: both
// under 60 fps; 1x 12-12.7 ms holds it; docs/PORTING.md §8), an M3-or-later
// Max or Ultra at most 2x; at 30 the budget is the runtime's own.
#include <video/picture_fit.h>
#include <video/scale_budget.h>

#include <cstdio>

static int g_failures = 0;
#define CHECK(cond, ...) do { if (!(cond)) { g_failures++; printf("  FAIL %s:%d: %s: ", __FILE__, __LINE__, #cond); printf(__VA_ARGS__); printf("\n"); } } while (0)

int main()
{
    using video::Hp7bScaleBudget;
    // 30 fps: unchanged for every class.
    for (unsigned b : { 1u, 4u, 6u, 9u })
        CHECK(Hp7bScaleBudget(b, 30) == b, "budget %u at 30: %u", b, Hp7bScaleBudget(b, 30));
    // 60 fps.
    CHECK(Hp7bScaleBudget(1, 60) == 1, "mobile");
    CHECK(Hp7bScaleBudget(4, 60) == 1, "integrated: %u", Hp7bScaleBudget(4, 60));
    CHECK(Hp7bScaleBudget(6, 60) == 4, "discrete: %u", Hp7bScaleBudget(6, 60));
    CHECK(Hp7bScaleBudget(9, 60) == 4, "Max/Ultra: %u", Hp7bScaleBudget(9, 60));
    // What Auto then picks on a 1440p screen filled with the 16:9 picture.
    unsigned sx = 0, sy = 0;
    video::AutoRenderScale(2560, 1440, Hp7bScaleBudget(4, 60), sx, sy);
    CHECK(sx == 1 && sy == 1, "M1 Pro at 60, 1440p: %ux%u", sx, sy);
    video::AutoRenderScale(2560, 1440, Hp7bScaleBudget(4, 30), sx, sy);
    CHECK(sx == 2 && sy == 2, "M1 Pro at 30, 1440p: %ux%u", sx, sy);
    printf(g_failures ? "%d failure(s)\n" : "all passed\n", g_failures);
    return g_failures ? 1 : 0;
}
