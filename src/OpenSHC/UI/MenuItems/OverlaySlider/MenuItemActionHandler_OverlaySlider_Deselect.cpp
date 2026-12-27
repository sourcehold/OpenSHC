#include "../OverlaySlider.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B10E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B0F70
        void OverlaySlider::MenuItemActionHandler_OverlaySlider_Deselect(int unused)
        {
            if (DAT_MouseState.rightClickStart) {
                DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_MenuModalComposition2.sliderCallbackFunction != NULL) {
                    DAT_MenuModalComposition2.sliderCallbackFunction();
                    DAT_MenuModalComposition2.capturesInput = -1;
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
                DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                if (DAT_MenuModalComposition2.sliderCallbackFunction != NULL) {
                    DAT_MenuModalComposition2.sliderCallbackFunction();
                    DAT_MenuModalComposition2.capturesInput = -1;
                }
            }
        }

    }
}
}
