#include "../EnterTitleOnGameStart.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace EnterTitleOnGameStart {

            using OpenSHC::UI::Enums::MenuModalType;
            using OpenSHC::UI::Enums::MenuViewType;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491D80
            // FUNCTION: STRONGHOLDCRUSADER 0x00491C20
            void MenuItemActionHandler_EnterTitleOnGameStart_Button(int param_1)
            {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                DAT_UserTextHandlerState.resetToTextIndex(9);
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
            }

        }
    }
}
}
