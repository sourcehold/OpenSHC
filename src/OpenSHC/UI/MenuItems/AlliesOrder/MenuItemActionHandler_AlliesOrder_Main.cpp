#include "../AlliesOrder.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_EnemyArrayIndex.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LastTeamMemberIndex.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_RequestedGoodsByWhoArray.hpp"
#include "OpenSHC/Globals/DAT_SomeTeamMemberPlayerIDArray.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1580
        // FUNCTION: STRONGHOLDCRUSADER 0x004B1410
        void AlliesOrder::MenuItemActionHandler_AlliesOrder_Main(int button)
        {
            // -2 shows the allies dialog again
            if (button == -2) {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ALLIES, FALSE);
                return;
            }
            // buttons 1 to 6 name an enemy from the list BuildEnemyPlayerList made
            if (button <= 6 && button - 1 >= DAT_EnemyArrayIndex) {
                return;
            }
            int const allyPlayerID = DAT_SomeTeamMemberPlayerIDArray[DAT_LastTeamMemberIndex];
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[allyPlayerID] == -1
                && DAT_GameSynchronyState.currentAIArray[allyPlayerID] == 0) {
                return;
            }
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
            if (button <= 6) {
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_RequestedGoodsByWhoArray[button];
            } else {
                DAT_GameSynchronyState.DAT_GameCommandParam1 = 0;
            }
            DAT_GameSynchronyState.DAT_GameCommandParam2 = allyPlayerID;
            DAT_GameSynchronyState.DAT_GameCommandParam3 = DAT_GameSynchronyState.currentPlayerSlotID;
            DAT_GameSynchronyState.DAT_GameCommandParam4 = button;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SEND_PLAYER_TO_PLAYER_REQUEST);
            // 10 shows the allies dialog again after its order, the others close it
            if (button == 10) {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ALLIES, FALSE);
            } else {
                DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
            }
        }

    }
}
}
