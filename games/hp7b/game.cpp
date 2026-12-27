// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Harry Potter and the Deathly Hallows - Part 2: what the shared host and settings menu (engine/x360/host/host.h, overlay/overlay_options.h) ask of the game.
// Each settings row and its proof: docs/settings-audit-hp7b.md.
#include <atomic>
#include <cstring>
#include "host/host.h"
#include "overlay.h"
#include "x360.h"

// The size the scene is shown in; the game draws it 1152 wide and lets the console stretch it. Measured on an M1 Pro: 60 pictures a second at 2x, 55 at 3x.
static constexpr int WIDTH = 1280, HEIGHT = 720, SMOOTH_SCALE = 2;

// The game draws its scene without multisampling, 1200 wide in memory: the Anti-Aliasing row adds samples there.
static const bool scene_named = [] {
    gpu_options.scene_pitch = 1200, gpu_options.only_chosen_samples = true;
    gpu_options.shadow_pitch = 1040;            // the shadow maps, 1040 wide in memory: at most 2x, their edges are soft anyway
    gpu_options.large_copies_unread = true;     // no program code was seen to read its full-size pictures: frames are the same bit for bit without the copies
    return true;
}();

const HostGame host_game = {"Harry Potter and the Deathly Hallows - Part 2", nullptr};

// The keys are those of version 0.1.
static const OverlayControl CONTROLS[] = {
    {ov::X3_A, "A: accept", "F", nullptr},
    {ov::X3_B, "B: back", "Backspace", nullptr},
    {ov::X3_X, "X", "R", nullptr},
    {ov::X3_Y, "Y", "Q", nullptr},
    {ov::X3_LB, "Left bumper", "Tab", nullptr},
    {ov::X3_RB, "Right bumper", "E", nullptr},
    {ov::X3_LT, "Left trigger: lock on", "Left Shift", nullptr},
    {ov::X3_RT, "Right trigger: cast", "Space", nullptr},
    {ov::X3_START, "Start: pause", "Return", nullptr},
    {ov::X3_BACK, "Back", "Escape", nullptr},
    {ov::X3_LCLICK, "Left stick click", "Z", nullptr},
    {ov::X3_RCLICK, "Right stick click", "C", nullptr},
    {ov::X3_UP, "D-pad up", "Up", nullptr},
    {ov::X3_DOWN, "D-pad down", "Down", nullptr},
    {ov::X3_LEFT, "D-pad left", "Left", nullptr},
    {ov::X3_RIGHT, "D-pad right", "Right", nullptr},
    {ov::X3_LSTICK_X, "Left stick: move", "D", "A"},
    {ov::X3_LSTICK_Y, "Left stick: move", "W", "S"},
    {ov::X3_RSTICK_X, "Right stick: look", "L", "J"},
    {ov::X3_RSTICK_Y, "Right stick: look", "I", "K"},
};

static void paths(OverlayPaths *out)
{
    out->game = player().game.c_str(), out->saves = player().saves.c_str(), out->logs = player().logs.c_str();
}
static const OverlayGameInfo INFO = {"Harry Potter and the Deathly Hallows - Part 2", "Xbox 360", OV_PAD_X360, paths, 0};

static const char *const ABOUT[] = {
    "Translated with XenonRecomp (hedge-dev, MIT). Full credits: the README.",
    "Not affiliated with the game's developers or publishers or with Microsoft.",
    nullptr,
};

static const char *const RATES[] = {"30 (Original)", "60"}, *const RATE_VALUES[] = {"30", "60"};
std::atomic<int> play_vblanks{2};                // how many refreshes a picture stays in play (hooks.cpp)
static void set_rate(int choice, int) { play_vblanks = choice ? 1 : 2; }
static const OverlayRow FRAME_RATE = {
    OV_GRAPHICS, "Frame rate", "Frame Rate", "Sets how many pictures the game draws each second. The game runs at the same speed.",
    "60: twice as many pictures, smoother moving and aiming. Films, the title and the main menu always have their own 30.", "60 needs about twice the graphics power.", RATES, 2, 0, 0, 0,
    OVERLAY_PREFIX "_FRAME_RATE", RATE_VALUES, set_rate, 0, 0, 0, 0, 0};

extern "C" {
const OverlayRow *overlay_game_rows(int *count)
{
    static const std::vector<OverlayRow> rows = [] {
        std::vector<OverlayRow> r = host_rows(WIDTH, HEIGHT, SMOOTH_SCALE, ROW_ASPECT);
        for (OverlayRow &row : r)               // the shared help speaks of other games
            if (!strcmp(row.label, "Anti-Aliasing"))
                row.what = "Smooths the stair steps on edges. The console drew the game without it.",
                row.see = "Calmer edges of rocks, roofs, fences and clothes. Original: none, as on the console.",
                row.risk = "Costs graphics power and memory, the more the higher the Resolution Scale. Needs a restart.";
            else if (!strcmp(row.label, "Anisotropic Filtering"))
                row.what = "Keeps floors and walls sharp when you see them at a slant.", row.see = "Clearer paths, floors and roofs far ahead. Original: as the game asks.";
            else if (!strcmp(row.label, "Resolution Scale")) row.def = SMOOTH_SCALE - 1;       // a new player starts with the finest that keeps 60
            else if (!strcmp(row.label, "Master Volume")) row.see = "Music, voices and spells all change together.";
            else if (!strcmp(row.label, "Stick Dead Zone")) row.risk = "Too high makes walking and aiming feel slow.";
        for (size_t i = 0; i < r.size(); i++)
            if (r[i].group && !strcmp(r[i].group, "Frame rate"))
            {
                r[i].group = nullptr;
                r.insert(r.begin() + (long)i, FRAME_RATE);
                break;
            }
        return r;
    }();
    *count = (int)rows.size();
    return rows.data();
}
const OverlayGameInfo *overlay_game_info(void) { return &INFO; }
const OverlayControl *overlay_game_controls(int *count) { *count = sizeof CONTROLS / sizeof CONTROLS[0]; return CONTROLS; }
const char *const *overlay_game_about(void) { return ABOUT; }
}
