// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Cutscene skip. Deathly Hallows - Part 2's story cutscenes are WMV movies (HD\CS01.wmv .. CS21.wmv,
// CharacterHistory.wmv; the game asks for HD\<language>\<name> first) that the XDK's XMV player streams from
// disc; no button ends one (A, Start and Back mid-CS01 did nothing). A press of Start or Back during one makes the
// file layer (kernel/imports_file.cpp) answer the player's next read with end of file, so the player ends the movie
// the way it ends one read to the end and the game's own state follows; nothing is forced. DH1's design (VP6
// there). docs/PORTING.md, "Cutscene skip".
#pragma once
#include <cctype>
#include <string_view>

namespace game::movieskip
{
    // A story cutscene: any .wmv but the boot logos and the title's loop (Logopt1, LogosLoop): the title handles
    // the buttons for those itself.
    inline bool Skippable(std::string_view path)
    {
        constexpr std::string_view ext = ".wmv";
        if (path.size() <= ext.size())
            return false;
        for (size_t i = 0; i < ext.size(); i++)
            if (std::tolower(static_cast<unsigned char>(path[path.size() - ext.size() + i])) != ext[i])
                return false;
        size_t slash = path.find_last_of("\\/:");
        std::string_view name = slash == std::string_view::npos ? path : path.substr(slash + 1);
        constexpr std::string_view logo = "logo";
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
