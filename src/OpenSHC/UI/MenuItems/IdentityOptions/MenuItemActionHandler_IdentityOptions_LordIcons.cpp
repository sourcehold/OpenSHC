#include "../IdentityOptions.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491E40
        // FUNCTION: STRONGHOLDCRUSADER 0x00491CE0
        void IdentityOptions::MenuItemActionHandler_IdentityOptions_LordIcons(int button)
        {
            if (button == 21) {
                DAT_GameCore.selectedLordType = 0;
                if (DAT_GameCore.lordIcon < 20) {
                    DAT_GameCore.lordIcon = 2;
                }
            } else if (button == 22) {
                DAT_GameCore.selectedLordType = 1;
                if (DAT_GameCore.lordIcon < 20) {
                    DAT_GameCore.lordIcon = 3;
                }
            } else if (button == 40) {
                --DAT_GameCore.lordIcon;
                if (DAT_GameCore.lordIcon < 2) {
                    DAT_GameCore.lordIcon = 21;
                }
            } else if (button == 41) {
                ++DAT_GameCore.lordIcon;
                if (DAT_GameCore.lordIcon > 21) {
                    DAT_GameCore.lordIcon = 2;
                }
            }
        }

    }
}
}
