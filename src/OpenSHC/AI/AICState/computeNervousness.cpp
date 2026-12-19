#include "../AICState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004D3780
    void AICState::computeNervousness(int playerID)
    {
        int const troopValueNearKeep = DAT_TroopValueState.attackInfo.playerTotalTroopValueOfTroopsNearKeep[playerID];
        int const enemyTroopValue = DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue;

        BOOLEnum isNotNervous = TRUE;
        int margin;
        if (enemyTroopValue < 50)
            margin = -20;
        else if (enemyTroopValue < 100)
            margin = 0;
        else if (enemyTroopValue < 200)
            margin = 20;
        else if (enemyTroopValue < 400)
            margin = 100;
        else if (enemyTroopValue < 600)
            margin = 200;
        else if (enemyTroopValue < 800)
            margin = 300;
        else
            margin = 500;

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
