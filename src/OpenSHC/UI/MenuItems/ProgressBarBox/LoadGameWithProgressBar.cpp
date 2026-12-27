#include "../ProgressBarBox.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::UI::Enums::MenuModalType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004959A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00495840
        void ProgressBarBox::LoadGameWithProgressBar()
        {
            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 31;
            DAT_MenuModalComposition1.renderModalDialogOnceToScreen(OpenSHC::UI::Enums::MMT_PROGRESS_BAR_BOX);
            OpenSHC::UI::MenuItems::ProgressBarBox::MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic(0);
        }

    }
}
}
