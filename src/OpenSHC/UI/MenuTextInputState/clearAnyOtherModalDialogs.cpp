#include "../MenuTextInputState.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004918B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00491750
    void MenuTextInputState::clearAnyOtherModalDialogs()
    {
        // the original reads some fields through the global instance rather than this, so they stay that way
        DAT_UserTextHandlerState.allowUserTextInput = 0;
        DAT_UserTextHandlerState.resetToTextIndex(DAT_MenuTextInputState.savedTextArrayIndex);
        if (DAT_MenuTextInputState.savedTextArrayIndex != 0) {
            DAT_UserTextHandlerState.clearTextAndCursor();
        }
        this->currentModalDialog = OpenSHC::UI::Enums::MMT_NO_MENU;
        DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, TRUE);
        this->clearPreviousModalDialogs();
        if (this->redrawMenuOnDialogClose != 0) {
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
            DAT_WindowAndDirectDraw.menuOverlayBltMode = 1;
        }
        this->redrawMenuOnDialogClose = 0;
    }

}
}
