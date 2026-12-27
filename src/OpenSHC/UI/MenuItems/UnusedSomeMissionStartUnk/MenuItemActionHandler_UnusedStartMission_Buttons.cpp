#include "../UnusedSomeMissionStartUnk.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00427130
        // FUNCTION: STRONGHOLDCRUSADER 0x00427080
        void UnusedSomeMissionStartUnk::MenuItemActionHandler_UnusedStartMission_Buttons(int button)
        {
            if (DAT_MenuTextInputState.currentModalDialog == OpenSHC::UI::Enums::MMT_NO_MENU
                && DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                // a sparse switch; the original lays out the case 14 arm first
                switch (button) {
                case 14:
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                    break;
                case 13:
                    DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = OpenSHC::UI::Enums::BMTT_CASTLE;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                    DAT_GameCore.section1066 = 1;
                    DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = 231;
                    DAT_MapPropertiesState.loadMissionMapAndSetLord(DAT_GameCore.missionNumber1to20);
                    DAT_MenuTextInputState.clearPreviousModalDialogs();
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
                    break;
                }
            }
        }

    }
}
}
