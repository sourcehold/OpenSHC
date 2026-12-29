#include "../Allies.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AD460
        // FUNCTION: STRONGHOLDCRUSADER 0x004AD2F0
        void Allies::ProcessAllyRequestAttackDefense(
            int targetPlayerID, int playerID, int requestedByPlayerID, int param_4)
        {
            if (param_4 == 10) {
                DAT_GameState.playerDataArray[playerID].allyRequestType = 0;
                DAT_GameState.playerDataArray[requestedByPlayerID].isNotNervousByEnemyTroopValue = FALSE;
                return;
            }
            if (param_4 == 11) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                    if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                        _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 70));
                        DAT_GameSynchronyState.addChatMessageToDisplayList(requestedByPlayerID, 0);
                    }
                    DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID = requestedByPlayerID;
                    DAT_GameState.playerDataArray[playerID].allyRequestType = 2;
                    DAT_GameState.playerDataArray[requestedByPlayerID].isNotNervousByEnemyTroopValue = TRUE;
                    return;
                }
                if (DAT_AICState.determineAIPlayerHelp(playerID, requestedByPlayerID)) {
                    DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID = requestedByPlayerID;
                    DAT_GameState.playerDataArray[playerID].allyRequestType = 2;
                }
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 71));
                    DAT_GameSynchronyState.addChatMessageToDisplayList(requestedByPlayerID, targetPlayerID);
                }
                DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID = requestedByPlayerID;
                DAT_GameState.playerDataArray[playerID].allyRequestTargetPlayerID = targetPlayerID;
                DAT_GameState.playerDataArray[playerID].allyRequestType = 1;
                DAT_GameState.playerDataArray[requestedByPlayerID].isNotNervousByEnemyTroopValue = FALSE;
                return;
            }
            if (DAT_AICState.determineAIPlayerAttackRequestResponse(playerID, targetPlayerID, requestedByPlayerID)) {
                DAT_GameState.playerDataArray[playerID].allyRequestType = 1;
                DAT_GameState.playerDataArray[playerID].allyRequestTargetPlayerID = targetPlayerID;
                DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID = requestedByPlayerID;
                DAT_AICState.abortAttackAndGoIdle(playerID);
            }
        }

    }
}
}
