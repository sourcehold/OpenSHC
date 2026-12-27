#include "../ProgressBarBox.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::UI::Enums::MenuModalType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00495960
        // FUNCTION: STRONGHOLDCRUSADER 0x00495800
        void ProgressBarBox::ShowProgressBarSaveLoadDialog(int isSaving)
        {
            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = (isSaving != 0 ? 14 : 0) + 32;
            DAT_MenuModalComposition1.renderModalDialogOnceToScreen(OpenSHC::UI::Enums::MMT_PROGRESS_BAR_BOX);
            DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_PROGRESS_BAR_BOX;
            OpenSHC::UI::MenuItems::ProgressBarBox::MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic(0);
        }

    }
}
}
