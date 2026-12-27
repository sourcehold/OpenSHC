#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D03E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0190
    BOOLEnum AICState::teamIsWeakRelativeToEnemy(int playerID, BOOLEnum alreadyNervous)
    {
        // strength of the own team in percent of the enemy strength
        int relativeStrength;
        if (DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue == 0) {
            relativeStrength = 100;
        } else {
            relativeStrength = DAT_GameState.playerDataArray[playerID].totalTeamTroopValue * 100
                / DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue;
        }
        DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy = relativeStrength;

        // the team counts as weak below a threshold that is lower with an enclosed keep
        // and much higher early in the game
        if (alreadyNervous) {
            if (DAT_GameState.checkKeepEnclosed(playerID)) {
                if (DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy >= ATWK_CALM_ENCLOSED)
                    return FALSE;
            } else if ((int)DAT_GameCore.mapTimeInTicks < ATWK_EARLY_GAME_TICKS) {
                if (DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy >= ATWK_CALM_EARLY)
                    return FALSE;
            } else if (DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy >= ATWK_CALM) {
                return FALSE;
            }
            return TRUE;
        } else {
            // without enemy ranged troops there is no reason to become nervous
            if (DAT_GameState.playerDataArray[playerID].totalEnemyRangedTroopValue < ATWK_MIN_ENEMY_RANGED_VALUE)
                return FALSE;
            if (DAT_GameState.checkKeepEnclosed(playerID)) {
                if (DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy
                    >= ATWK_NERVOUS_ENCLOSED)
                    return FALSE;
            } else if ((int)DAT_GameCore.mapTimeInTicks < ATWK_EARLY_GAME_TICKS) {
                if (DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy >= ATWK_NERVOUS_EARLY)
                    return FALSE;
            } else if (DAT_GameState.playerDataArray[playerID].relativeStrengthOfTeamComparedToEnemy >= ATWK_NERVOUS) {
                return FALSE;
            }
            return TRUE;
        }
    }
}
}
