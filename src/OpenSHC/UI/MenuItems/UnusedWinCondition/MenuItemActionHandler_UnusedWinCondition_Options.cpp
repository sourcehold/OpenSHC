#include "../UnusedWinCondition.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1200
        // FUNCTION: STRONGHOLDCRUSADER 0x004B1090
        void UnusedWinCondition::MenuItemActionHandler_UnusedWinCondition_Options(int value)
        {
            if (value >= (int)DAT_MenuModalComposition1.optionCount) {
                return;
            }
            DAT_MenuModalComposition1.sliderValue = value;
            *DAT_MenuModalComposition1.destination = value;
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            if (DAT_MenuModalComposition1.sliderCallbackFunction != NULL) {
                DAT_MenuModalComposition1.sliderCallbackFunction();
            }
        }

    }
}
}
