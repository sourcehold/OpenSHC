#include "../MenuTextInputState.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493A60
    // FUNCTION: STRONGHOLDCRUSADER 0x00493900
    void MenuTextInputState::popModalDialog()
    {
        MenuModalTypeInt const previousDialog = this->previousModalDialogs[0];
        // Pop the stack (written out per element: quick_diff 0.9394 -> 0.8788)
        for (int i = 0; i < countof(this->previousModalDialogs) - 1; ++i) {
            this->previousModalDialogs[i] = this->previousModalDialogs[i + 1];
        }
        this->previousModalDialogs[countof(this->previousModalDialogs) - 1] = OpenSHC::UI::Enums::MMT_NO_MENU;
        this->currentModalDialog = previousDialog;
        // Guarded, not an early return (an early return for the empty stack: quick_diff 0.9394 -> 0.8788)
        if (previousDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
            if (previousDialog == OpenSHC::UI::Enums::MMT_SAVE_MAP) {
                this->fileListVisibleRowCount = 16;
                DAT_UserTextHandlerState.allowUserTextInput = 0;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_TWO__FILTER_A);
                DAT_UserTextHandlerState.moveCursorToEnd();
                DAT_UserTextHandlerState.allowUserTextInput = 1;
            }
            DAT_MenuModalComposition1.activateModalDialog((MenuModalType)previousDialog, TRUE);
        } else {
            this->clearAnyOtherModalDialogs();
        }
    }

}
}
