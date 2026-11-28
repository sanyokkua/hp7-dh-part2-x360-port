// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// The UI's accent colour: the one place the settings menu, the toasts, the
// notices, the installer and every other screen of ours take it from
// (ui/ui.cpp's ApplyStyle and PushAccentText). Header only.
//
// Harry Potter and the Deathly Hallows - Part 2 (DH1's colours, kept for now): silver #C4C9CE for the strokes
// (check marks, slider grabs, the selection's cursor, the tab's overline,
// titles) and antique gold #B8862E for the translucent fills behind a hovered or
// selected row, a button and a tab.
//
// Contrast (tests/ui_theme_test.cpp checks it; WCAG ratios on the menu's
// panel colour, 0.055 0.065 0.085): the strokes against the panel 11.4:1;
// the menu's text over the fills (at most 0.35 of the fill over the panel)
// 9.6:1, over a pressed button (0.55) 6.5:1.
#pragma once

namespace ui::theme
{
    struct Rgb
    {
        float r, g, b;
    };

    // From 0xRRGGBB.
    constexpr Rgb FromHex(unsigned rgb)
    {
        return { float((rgb >> 16) & 0xFF) / 255.0f, float((rgb >> 8) & 0xFF) / 255.0f, float(rgb & 0xFF) / 255.0f };
    }

    // Silver for the strokes, antique gold for the fills (the Deathly Hallows - Part 1 cover; DH1's colours are kept for DH2 for now).
    constexpr Rgb kAccent = FromHex(0xC4C9CE);
    constexpr Rgb kAccentFill = FromHex(0xB8862E);
}
