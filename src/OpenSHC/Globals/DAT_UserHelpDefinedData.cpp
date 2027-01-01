#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::UI::UserHelpDefinedData DAT_UserHelpDefinedData = {
    { 0 }, // padding_0x0
    { "help_main.hlp" }, // HelpSections
    { { "Stronghold 14 aa", 19 }, { "Stronghold 16 aa", 18 }, { "Stronghold 24 aa", 17 }, { "Stronghold 30 aa", 16 },
        { "Stronghold 44 aa", 15 }, { "Stronghold 14 aa", 19 }, { "Stronghold 16 aa", 18 }, { "Stronghold 24 aa", 17 },
        { 0, -1 } }, // field_0x7a124
    { { "BLACK" }, { "WHITE", 255, 250, 204 }, { "RED", 235, 131, 87 }, { "BLUE", 0, 0, 255 }, { "GREEN", 0, 255 },
        { "YELLOW", 255, 255 }, { "CYAN", 0, 255, 255 }, { "GREY", 128, 128, 128 }, { "ORANGE", 255, 128 },
        { "LIGHTORANGE", 255, 162 }, { "DARKORANGE", 102, 62 }, { "LIGHTBLUE", 32, 144, 255 },
        { 0, -1 } }, // field_0x7a16c
};

} // namespace OpenSHC
