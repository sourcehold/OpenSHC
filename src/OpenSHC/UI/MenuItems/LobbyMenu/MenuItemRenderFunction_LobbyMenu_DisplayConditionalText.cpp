#include "../LobbyMenu.func.hpp"

#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace LobbyMenu {

            using OpenSHC::UI::Enums::MenuModalType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042AC70
            // FUNCTION: STRONGHOLDCRUSADER 0x0042AC40
            void MenuItemRenderFunction_LobbyMenu_DisplayConditionalText(int textID)
            {
                if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                    DAT_BottomLeftTextDisplayState.renderDisplayedText(textID);
                }
            }

        }
    }
}
}
