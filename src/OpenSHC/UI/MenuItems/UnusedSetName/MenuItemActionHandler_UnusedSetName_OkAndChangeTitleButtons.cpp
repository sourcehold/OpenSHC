#include "../UnusedSetName.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004268A0
        // FUNCTION: STRONGHOLDCRUSADER 0x004267F0
        void UnusedSetName::MenuItemActionHandler_UnusedSetName_OkAndChangeTitleButtons(int button)
        {
            switch (button) {
            case 8:
                // "OK": confirms the title, as Return does, and goes to the main menu
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                return;
            case 25:
                // "Change Your Title, Lord?": the player types a new title
                DAT_GameCore.isNameEntryActive = FALSE;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_ZERO);
                return;
            }
        }

    }
}
}
