#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0220
    // FUNCTION: STRONGHOLDCRUSADER 0x004CFFD0
    BOOLEnum AICState::hasNoTroopsOrAllAreDiggers(int playerID)
    {
        int totalTroops = DAT_GameState.playerDataArray[playerID].totalAssassinTroops
            + DAT_GameState.playerDataArray[playerID].totalUnit2Troops
            + DAT_GameState.playerDataArray[playerID].totalUnitPatrolTroops;
        int halfOfDiggingTroops = 0;

        if (DAT_GameState.playerDataArray[playerID].aiPlayerState == 6) {
            totalTroops += DAT_GameState.playerDataArray[playerID].totalDiggingUnitTroops;
            if (DAT_GameState.playerDataArray[playerID].attackTicker > ATLC_BREACHED_BACKUP_TICKS)
                totalTroops += DAT_GameState.playerDataArray[playerID].totalUnitBackupTroops / ATLC_LATE_BACKUP_DIVISOR;
            else
                totalTroops += DAT_GameState.playerDataArray[playerID].totalUnitBackupTroops;
            totalTroops += DAT_GameState.playerDataArray[playerID].totalUnitEngageTroops
                + DAT_GameState.playerDataArray[playerID].totalUnitSiegeDefTroops
                + DAT_GameState.playerDataArray[playerID].totalMaxDefaultTroops;
        } else {
            halfOfDiggingTroops = DAT_GameState.playerDataArray[playerID].totalDiggingUnitTroops / 2;
            if (DAT_GameState.playerDataArray[playerID].attackTicker > ATLC_BACKUP_TICKS)
                totalTroops += DAT_GameState.playerDataArray[playerID].totalUnitBackupTroops / ATLC_LATE_BACKUP_DIVISOR;
            else
                totalTroops += DAT_GameState.playerDataArray[playerID].totalUnitBackupTroops;
            totalTroops += DAT_GameState.playerDataArray[playerID].totalUnitEngageTroops
                + DAT_GameState.playerDataArray[playerID].totalUnitSiegeDefTroops
                + DAT_GameState.playerDataArray[playerID].totalMaxDefaultTroops;
        }

        if (totalTroops <= 1)
            return TRUE;
        if (totalTroops <= ATLC_FEW_TROOPS && halfOfDiggingTroops > totalTroops * 2)
            return TRUE;
        return FALSE;
    }
}
}
