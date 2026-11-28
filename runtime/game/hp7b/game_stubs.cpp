// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Harry Potter and the Deathly Hallows - Part 2: the game interface the engine
// calls (game/*.h) that has no hook in this port. Every NFS implementation of
// it hooked recompiled functions or read guest data by the NFS games' own
// addresses, which mean nothing in this binary; each one here is the "off"
// answer the engine already handles (the NFS ports' stubs did the same while
// a game's hook wasn't found). The DH1 frame-time hook (game time, movie
// pacing) and the Half-Blood Prince hooks that were removed at the fork are
// described in README.md next to this file.
#include <stdafx.h>
#include <game/cover_callers.h>
#include <game/frame_time.h>
#include <game/hfr.h>
#include <game/language.h>
#include <game/movie_pacing.h>
#include <game/split_screen.h>
#include <game/ultrawide.h>

#include <algorithm>
#include <atomic>

// Game time and movie pacing (DH1's hook was removed at the fork): no world
// steps counted, no frame clock, no movie frame seen (the presenter then
// paces by its own clock).
namespace game
{
    FrameTimeStats GetFrameTimeStats() { return { 0, 0, 0, 0 }; }
    double FrameClockMs() { return 0.0; }
    int64_t LastMovieFrameNs() { return 0; }
}

// NFSMW_LOG_COVERS caller log: it hooked the game's vertex writer.
namespace game::covers
{
    bool Enabled() { return false; }
    uint64_t QuadKey(const uint32_t*) { return 0; }
    void Note(uint64_t, const Chain&) {}
    uint64_t Noted() { return 0; }
    bool CallerOf(uint64_t, Chain&) { return false; }
    std::string Describe(const Chain&) { return std::string(); }
}

// Smooth Motion (in-between pictures): it hooked the game's frame, render
// entry and world stepper. Off, so every caller takes its 60-pictures path
// and Settings doesn't show the row (user/settings.cpp).
namespace hfr
{
    void Init() {}
    bool Enabled() { return false; }
    bool Render2() { return false; }
    bool InBetween() { return false; }
    float InBetweenFraction() { return 0.0f; }
    float OwnFraction() { return 0.0f; }
    int64_t PictureTarget() { return 0; }
    void NoteSwap(float) {}
    void NoteFrameCost(double, double, bool) {}
    void NoteLatePicture() {}
    void NoteHoldChange() {}
    void NotePictureCost(bool, double, uint64_t, uint64_t) {}
}

// Settings > Game > Language: it set the game's language table entry and
// patched its boot call. The row is hidden (user/settings.cpp).
namespace game::language
{
    std::string MenuNote(int32_t) { return std::string(); }
    void SetLaunchLanguage(int32_t) {}
}

// Split screen: it read the NFS front end's player count by address.
namespace game::split_screen
{
    bool Enabled() { return false; }
    bool GameSaysSplit() { return false; }
}

// Hor+ / Vert+ (Fill Screen): it scaled the game's projection and front-end
// matrix in mid-asm hooks. Without hooks HooksActive() is false, so the
// presenter keeps the 16:9 picture (pillarboxed or letterboxed).
namespace
{
    std::atomic<float> s_scaleX{ 1.0f }, s_scaleY{ 1.0f };
}

namespace game
{
    void SetAspectScale(float scaleX, float scaleY)
    {
        s_scaleX.store(std::clamp(scaleX, 0.1f, 1.0f), std::memory_order_relaxed);
        s_scaleY.store(std::clamp(scaleY, 0.5f, 1.0f), std::memory_order_relaxed);
    }
    float AspectScaleX() { return s_scaleX.load(std::memory_order_relaxed); }
    float AspectScaleY() { return s_scaleY.load(std::memory_order_relaxed); }
    bool HooksActive() { return false; }
    bool TallHooksActive() { return false; }
    float FrontEndScaleX() { return 0.0f; }
    float FrontEndScaleY() { return 0.0f; }
    bool FrontEndParksByCentre() { return false; }
}
