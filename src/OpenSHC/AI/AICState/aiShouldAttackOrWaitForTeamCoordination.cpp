#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CDF40
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDCF0
    BOOLEnum AICState::aiShouldAttackOrWaitForTeamCoordination(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return FALSE;
        if (DAT_GameState.playerDataArray[playerID].allyRequestType == 1)
            return TRUE;
        int aicIndex = aiType - 1;
        if (DAT_GameState.playerDataArray[DAT_GameState.playerDataArray[playerID].attackedPlayerID].totalTroopValue
            <= AAST_WEAK_TARGET_TROOP_VALUE)
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength = 0;
        int readyTeamMembers = 0;
        int unreadyTeamMembers = 0;
        if (DAT_GameState.playerDataArray[playerID].totalAttackTroops
                - DAT_GameState.playerDataArray[playerID].totalAttackingEngineerTroops
            >= this->aics[aicIndex].AttForceBase
                + DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength) {
            // nested so that the three ways to attack share one return: an early return here loses the match;
            // readiness is tested after the level's if (0 < 0 at level 0): inside it, the compare comes out reversed
            if (DAT_GameState.playerDataArray[playerID].aiAttackCoordinationLevel != 0) {
                for (int otherPlayerID = 1; otherPlayerID < countof(DAT_GameState.mapAndTime.playerTeams);
                    ++otherPlayerID) {
                    if (otherPlayerID == playerID)
                        continue;
                    if (DAT_UnitsState.getAliveLordForPlayer(otherPlayerID) == 0)
                        continue;
                    if (!DAT_GameSynchronyState.isAIPlayer(otherPlayerID))
                        continue;
                    if (DAT_GameState.mapAndTime.playerTeams[otherPlayerID]
                        != DAT_GameState.mapAndTime.playerTeams[playerID])
                        continue;
                    if (DAT_GameState.playerDataArray[otherPlayerID].aiPlayerState != 0)
                        return TRUE;
                    if (DAT_GameState.playerDataArray[otherPlayerID].totalAttackTroops
                            - DAT_GameState.playerDataArray[otherPlayerID].totalAttackingEngineerTroops
                        >= this->aics[DAT_GameState.playerDataArray[otherPlayerID].aiType - 1].AttForceBase
                            + DAT_GameState.playerDataArray[otherPlayerID].currentWaveRandomAttackingStrength)
                        ++readyTeamMembers;
                    else
                        ++unreadyTeamMembers;
                }
            }
            if (readyTeamMembers < DAT_GameState.playerDataArray[playerID].aiAttackCoordinationLevel
                && unreadyTeamMembers != 0) {
                ++DAT_GameState.playerDataArray[playerID].aiCoordinatedAttackPatience;
                if (DAT_GameState.playerDataArray[playerID].aiCoordinatedAttackPatience <= AACO_MAX_PATIENCE
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION)
                    return FALSE;
            }
            return TRUE;
        }
        return FALSE;
    }
}
}
