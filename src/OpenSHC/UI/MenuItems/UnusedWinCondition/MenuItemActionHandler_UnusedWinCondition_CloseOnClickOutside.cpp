#include "../UnusedWinCondition.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1170
        // FUNCTION: STRONGHOLDCRUSADER 0x004B1000
        void UnusedWinCondition::MenuItemActionHandler_UnusedWinCondition_CloseOnClickOutside(int unused)
        {
            if (DAT_MouseState.rightClickStart) {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_MenuModalComposition1.sliderCallbackFunction != NULL) {
                    DAT_MenuModalComposition1.sliderCallbackFunction();
                    DAT_MenuModalComposition1.capturesInput = -1;
                }
            }
            if (DAT_MouseState.leftClickStart) {
                if (DAT_MouseState.screenSpaceX >= DAT_MenuModalComposition2.modalMenu.x
                    && DAT_MouseState.screenSpaceX
                        < DAT_MenuModalComposition2.modalMenu.width + DAT_MenuModalComposition2.modalMenu.x
                    && DAT_MouseState.screenSpaceY >= DAT_MenuModalComposition2.modalMenu.y
                    && DAT_MouseState.screenSpaceY
                        < DAT_MenuModalComposition2.modalMenu.height + DAT_MenuModalComposition2.modalMenu.y) {
                    return;
                }
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_MenuModalComposition1.sliderCallbackFunction != NULL) {
                    DAT_MenuModalComposition1.sliderCallbackFunction();
                    DAT_MenuModalComposition1.capturesInput = -1;
                }
            }
        }

    }
}
}
