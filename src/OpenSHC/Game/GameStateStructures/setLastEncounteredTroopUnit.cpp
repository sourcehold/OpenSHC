#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004567D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004565A0
    void GameStateStructures::setLastEncounteredTroopUnit(int playerID, int unitID)
    {
        int const enemyUnitID = DAT_UnitsState.units[unitID].lastAttackerUnitID;
        if (playerID < 1 || playerID > 8) {
            return;
        }
        if (enemyUnitID <= 0) {
            return;
        }
        if (DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
            return;
        }
        DAT_GameState.playerDataArray[playerID].enemyEncounterCounter++;
        DAT_GameState.playerDataArray[playerID].lastEnemyEncounterX = DAT_UnitsState.units[unitID].x;
        DAT_GameState.playerDataArray[playerID].lastEnemyEncounterY = DAT_UnitsState.units[unitID].y;
        if (DAT_UnitsState.units[enemyUnitID].isSelectable_OR_matchTime == 0
            || DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[enemyUnitID].owner]
                == DAT_GameState.mapAndTime.playerTeams[playerID]) {
            DAT_GameState.playerDataArray[playerID].lastEncounteredTroopUnitID = 0;
        } else {
            DAT_GameState.playerDataArray[playerID].lastEncounteredTroopUnitID = enemyUnitID;
            DAT_GameState.playerDataArray[playerID].lastEncounteredTroopUnitUID = DAT_UnitsState.units[enemyUnitID].uid;
        }
        DAT_GameState.playerDataArray[playerID]
            .attackedByPlayer[DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID]
            .troopEncounters = DAT_GameState.playerDataArray[playerID]
                                   .attackedByPlayer[DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID]
                                   .troopEncounters
            + 1;
    }

}
}
