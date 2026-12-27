#include "../Allies.func.hpp"

#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_00df4284.hpp"
#include "OpenSHC/Globals/DAT_AlliesCount.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LastTeamMemberIndex.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_RequestedGoodsByWhoArray.hpp"
#include "OpenSHC/Globals/DAT_SentOrRequestedGoodsAmount.hpp"
#include "OpenSHC/Globals/DAT_SomeTeamMemberPlayerIDArray.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1440
        // FUNCTION: STRONGHOLDCRUSADER 0x004B12D0
        void Allies::MenuItemActionHandler_Allies_Main(int button)
        {
            if (button == -1 || button == 100) {
                DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
                return;
            }
            if (button <= 6) {
                // buttons 1 to 6 pick an ally
                OpenSHC::UI::MenuItems::Allies::RecalculateAllies();
                int const ally = button - 1;
                if (ally < DAT_AlliesCount) {
                    DAT_LastTeamMemberIndex = ally;
                }
                return;
            }
            if (button == 20) {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ALLIES_ORDER, FALSE);
                return;
            }
            if (button == 21) {
                DAT_RequestedGoodsByWhoArray[0] = -1;
                int const allyPlayerID = DAT_SomeTeamMemberPlayerIDArray[DAT_LastTeamMemberIndex];
                short const requestedResource
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .goodsRequestTypeByPlayer[allyPlayerID];
                DAT_SentOrRequestedGoodsAmount = 0;
                DAT_00df4284 = 0;
                if (requestedResource >= OpenSHC::Game::Resources::RT_WOOD) {
                    DAT_00df4284 = 1;
                    DAT_RequestedGoodsByWhoArray[0] = requestedResource - 1;
                    DAT_SentOrRequestedGoodsAmount
                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                              .goodsRequestAmountByPlayer[allyPlayerID];
                }
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ALLIES_SEND_GOODS, FALSE);
                return;
            }
            if (button == 22) {
                DAT_RequestedGoodsByWhoArray[0] = -1;
                DAT_SentOrRequestedGoodsAmount = 0;
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ALLIES_REQUEST_GOODS, FALSE);
                return;
            }
            // the answer to the ally's request: 4 accepts it, 5 denies it
            if (button == 110) {
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 4;
            } else if (button == 111) {
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 5;
            } else {
                return;
            }
            DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_SomeTeamMemberPlayerIDArray[DAT_LastTeamMemberIndex];
            DAT_GameSynchronyState.DAT_GameCommandParam4 = DAT_GameSynchronyState.currentPlayerSlotID;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SEND_PLAYER_TO_PLAYER_REQUEST);
        }

    }
}
}
