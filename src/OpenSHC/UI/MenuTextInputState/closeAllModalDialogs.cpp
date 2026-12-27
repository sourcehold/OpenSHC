#include "../MenuTextInputState.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491920
    // FUNCTION: STRONGHOLDCRUSADER 0x004917C0
    void MenuTextInputState::closeAllModalDialogs()
    {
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
