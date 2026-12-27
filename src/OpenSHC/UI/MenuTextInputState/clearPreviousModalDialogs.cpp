#include "../MenuTextInputState.func.hpp"

#include "OpenSHC/UI/Enums/MenuModalType.hpp"

namespace OpenSHC {

namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491890
    // FUNCTION: STRONGHOLDCRUSADER 0x00491730
    void MenuTextInputState::clearPreviousModalDialogs()
    {
        for (int i = 0; i < countof(this->previousModalDialogs); ++i) {
            this->previousModalDialogs[i] = OpenSHC::UI::Enums::MMT_NO_MENU;
        }
    }
}

}
