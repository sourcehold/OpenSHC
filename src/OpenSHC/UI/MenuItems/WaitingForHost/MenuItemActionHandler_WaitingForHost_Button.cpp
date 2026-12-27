#include "../WaitingForHost.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E5B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047E3E0
        void WaitingForHost::MenuItemActionHandler_WaitingForHost_Button(int button)
        {
            if (button == 3) {
                DAT_GameSynchronyState.disconnectDPlay();
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_MAIN_MENU, 0);
                DAT_MouseState.resetMouseButtonStates();
            }
        }

    }
}
}
