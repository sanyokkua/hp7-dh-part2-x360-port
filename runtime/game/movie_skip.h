// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Cutscene skip. TODO(DH2): written for DH1, whose cutscenes are VP6 files (.vp6). DH2's movies are WMV through
// XMV in hd/ and pal/, so no path matches and the skip stays off until its file names are known (and the
// test names). DH1's: the game's story cutscenes are VP6 movies (HD/*.vp6) that its
// own player streams from disc in 512 KB reads; no button ends one (A, B, X, Y, Start and Back were pressed for
// the whole 77 s of DLA1_0 with no effect). A press of Start or Back during one makes the file layer
// (kernel/imports_file.cpp) answer the player's next read with end of file: the player ends the movie the way it
// ends one that has been read to the end (the same StopMovie call and the same next step, within about a second),
// so the game's own state follows and nothing is forced. docs/PORTING.md, "Cutscene skip".
#pragma once
#include <cctype>
#include <string_view>

namespace game::movieskip
{
    // A story cutscene. Not the boot logo (E3_logo) and not the title's loops and transitions (01_..06_*): the
    // game's title handles the buttons for those itself.
    inline bool Skippable(std::string_view path)
    {
        constexpr std::string_view ext = ".vp6";
        if (path.size() <= ext.size())
            return false;
        for (size_t i = 0; i < ext.size(); i++)
            if (std::tolower(static_cast<unsigned char>(path[path.size() - ext.size() + i])) != ext[i])
                return false;
        size_t slash = path.find_last_of("\\/:");
        std::string_view name = slash == std::string_view::npos ? path : path.substr(slash + 1);
        if (name.size() >= 3 && std::isdigit(static_cast<unsigned char>(name[0])) && std::isdigit(static_cast<unsigned char>(name[1])) &&
            name[2] == '_')
            return false;
        constexpr std::string_view logo = "e3_logo";
        if (name.size() >= logo.size())
        {
            bool same = true;
            for (size_t i = 0; i < logo.size() && same; i++)
                same = std::tolower(static_cast<unsigned char>(name[i])) == logo[i];
            if (same)
                return false;
        }
        return true;
    }

    // The movie has played `ageSeconds`; Start or Back was last pressed `secondsSincePress` ago (infinity: never).
    // A press from before the movie opened (the A that chose New Game) or in its first second doesn't count. A press
    // counts once it is 250 ms old: until then it may become the Back + Start settings chord, and opening the menu
    // clears it (hid::SetBlocked).
    inline bool ShouldEnd(bool skippable, double ageSeconds, double secondsSincePress)
    {
        constexpr double kFirstSeconds = 1.0;
        constexpr double kChordSeconds = 0.25;
        return skippable && ageSeconds >= kFirstSeconds && secondsSincePress >= kChordSeconds && secondsSincePress < ageSeconds;
    }
}
