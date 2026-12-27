#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3B30
    // FUNCTION: STRONGHOLDCRUSADER 0x004D3780
    void AICState::computeNervousness(int playerID)
    {
        int const troopValueNearKeep = DAT_TroopValueState.attackInfo.playerTotalTroopValueOfTroopsNearKeep[playerID];
        int const enemyTroopValue = DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue;

        BOOLEnum isNotNervous = TRUE;
        int margin;
        if (enemyTroopValue < ANRV_TIER1_ENEMY_BELOW)
            margin = ANRV_TIER1_MARGIN;
        else if (enemyTroopValue < ANRV_TIER2_ENEMY_BELOW)
            margin = ANRV_TIER2_MARGIN;
        else if (enemyTroopValue < ANRV_TIER3_ENEMY_BELOW)
            margin = ANRV_TIER3_MARGIN;
        else if (enemyTroopValue < ANRV_TIER4_ENEMY_BELOW)
            margin = ANRV_TIER4_MARGIN;
        else if (enemyTroopValue < ANRV_TIER5_ENEMY_BELOW)
            margin = ANRV_TIER5_MARGIN;
        else if (enemyTroopValue < ANRV_TIER6_ENEMY_BELOW)
            margin = ANRV_TIER6_MARGIN;
        else
            margin = ANRV_TIER7_MARGIN;

        if (troopValueNearKeep > enemyTroopValue + margin) {
            isNotNervous = FALSE;
        } else if (!DAT_GameState.playerDataArray[playerID].isNotNervousByEnemyTroopValue) {
            if (DAT_GameState.playerDataArray[playerID]
                    .totalEnemyTroopValueByPlayerID[DAT_GameSynchronyState.currentPlayerSlotID]
                > troopValueNearKeep)
                this->playNervous1BikFromPlayer(playerID);
            this->playRequestHelpBikFromPlayer(playerID);
        }
        DAT_GameState.playerDataArray[playerID].isNotNervousByEnemyTroopValue = isNotNervous;
    }

}
}
