#include "../InGameMenu.func.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace InGameMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00433470
            // FUNCTION: STRONGHOLDCRUSADER 0x00433230
            void MenuItemActionHandler_InGameMenu_RedrawMenuWhileBinkPlays(int param_1)
            {
                if (DAT_GameCore.isBinkVideoPlaying == 0) {
                    return;
                }
                if (DAT_BinkControlState.binkObjPtrArray[1] == NULL) {
                    DAT_GameCore.isBinkVideoPlaying = 0;
                }
                DAT_GameCore.countdown = 1;
            }

        }
    }
}
}
