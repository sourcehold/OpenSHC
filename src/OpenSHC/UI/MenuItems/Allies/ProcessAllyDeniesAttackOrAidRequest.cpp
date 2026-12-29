#include "../Allies.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AD350
        // FUNCTION: STRONGHOLDCRUSADER 0x004AD1E0
        void Allies::ProcessAllyDeniesAttackOrAidRequest(int receiverID, int requesterID)
        {
            if (DAT_GameState.playerDataArray[requesterID].allyRequestType == 2) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[receiverID] != -1
                    && receiverID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ALLIES2, 6));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(requesterID, 0);
                }
            } else if (DAT_GameState.playerDataArray[requesterID].allyRequestType == 1) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[receiverID] != -1
                    && receiverID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ALLIES2, 5));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(
                        requesterID, DAT_GameState.playerDataArray[requesterID].allyRequestTargetPlayerID);
                }
            }
            DAT_GameState.playerDataArray[requesterID].allyRequestType = 0;
            DAT_GameState.playerDataArray[receiverID].isNotNervousByEnemyTroopValue = FALSE;
        }

    }
}
}
