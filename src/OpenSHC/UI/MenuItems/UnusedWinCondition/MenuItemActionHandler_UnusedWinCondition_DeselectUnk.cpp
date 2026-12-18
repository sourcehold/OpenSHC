#include "../UnusedWinCondition.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004B1000
        void UnusedWinCondition::MenuItemActionHandler_UnusedWinCondition_DeselectUnk(int unused, ...)
        {
            if (DAT_MouseState::instance.rightClickStart) {
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuModalComposition_Func::activateModalDialog,
                    DAT_MenuModalComposition1::ptr)(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_MenuModalComposition1::instance.sliderCallbackFunction != NULL) {
                    DAT_MenuModalComposition1::instance.sliderCallbackFunction();
                    DAT_MenuModalComposition1::instance.minus1 = -1;
                }
            }
            if (DAT_MouseState::instance.leftClickStart) {
                if (DAT_MouseState::instance.screenSpaceX >= DAT_MenuModalComposition2::instance.modalMenu.x
                    && DAT_MouseState::instance.screenSpaceX < DAT_MenuModalComposition2::instance.modalMenu.width
                            + DAT_MenuModalComposition2::instance.modalMenu.x
                    && DAT_MouseState::instance.screenSpaceY >= DAT_MenuModalComposition2::instance.modalMenu.y
                    && DAT_MouseState::instance.screenSpaceY < DAT_MenuModalComposition2::instance.modalMenu.height
                            + DAT_MenuModalComposition2::instance.modalMenu.y) {
                    return;
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuModalComposition_Func::activateModalDialog,
                    DAT_MenuModalComposition1::ptr)(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_MenuModalComposition1::instance.sliderCallbackFunction != NULL) {
                    DAT_MenuModalComposition1::instance.sliderCallbackFunction();
                    DAT_MenuModalComposition1::instance.minus1 = -1;
                }
            }
        }

    }
}
}
