#include "../IdentityOptions.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00491CE0
        void IdentityOptions::MenuItemActionHandler_IdentityOptions_LordIcons(int button, ...)
        {
            if (button == 21) {
                DAT_GameCore.selectedLordTypeUnk = 0;
                if (DAT_GameCore.lordIconUnk < 20) {
                    DAT_GameCore.lordIconUnk = 2;
                }
            } else if (button == 22) {
                DAT_GameCore.selectedLordTypeUnk = 1;
                if (DAT_GameCore.lordIconUnk < 20) {
                    DAT_GameCore.lordIconUnk = 3;
                }
            } else if (button == 40) {
                --DAT_GameCore.lordIconUnk;
                if (DAT_GameCore.lordIconUnk < 2) {
                    DAT_GameCore.lordIconUnk = 21;
                }
            } else if (button == 41) {
                ++DAT_GameCore.lordIconUnk;
                if (DAT_GameCore.lordIconUnk > 21) {
                    DAT_GameCore.lordIconUnk = 2;
                }
            }
        }

    }
}
}
