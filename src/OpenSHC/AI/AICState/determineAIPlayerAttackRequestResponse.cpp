#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3C70
    // FUNCTION: STRONGHOLDCRUSADER 0x004D38C0
    BOOLEnum AICState::determineAIPlayerAttackRequestResponse(
        int playerID, undefined4 targetPlayerID, int requestedByPlayerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return FALSE;
        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;

        if (DAT_GameState.playerDataArray[playerID].isNotNervousByEnemyTroopValue) {
            this->playWillNotAttack1BikFromPlayerToPlayer(playerID, requestedByPlayerID);
            return FALSE;
        }

        if (DAT_GameState.playerDataArray[playerID].totalAttackTroops
                - DAT_GameState.playerDataArray[playerID].totalAttackingEngineerTroops
            < this->aics[aicIndex].AttForceSupportAllyThreshold) {
            this->playWillNotAttack2BikFromPlayerToPlayer(playerID, requestedByPlayerID);
            return FALSE;
        }

        this->playWillAttackBikFromPlayerToPlayer(playerID, requestedByPlayerID);
        return TRUE;
    }

}
}
