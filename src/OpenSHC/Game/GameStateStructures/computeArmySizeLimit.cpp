#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459FB0
    // FUNCTION: STRONGHOLDCRUSADER 0x00459D80
    void GameStateStructures::computeArmySizeLimit()
    {
        if (DAT_GameSynchronyState.currentGameMode == GM_SOLITARY) {
            this->mapAndTime.armySizeLimit = ASZL_UNLIMITED;
            return;
        }
        int livingPlayers = 0;
        for (int playerID = 1; playerID < 9; playerID += 1) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                if (DAT_GameState.playerDataArray[playerID].lordKilledByPlayerID == 0) {
                    ++livingPlayers;
                }

            } else if (DAT_GameSynchronyState.currentAIArray[playerID] != 0) {
                if (DAT_GameState.playerDataArray[playerID].lordKilledByPlayerID == 0) {
                    ++livingPlayers;
                }
            }
        }
        if (livingPlayers != 0) {
            this->mapAndTime.armySizeLimit = ASZL_TOTAL_FOR_ALL_PLAYERS / livingPlayers - ASZL_DEDUCTION_PER_PLAYER;
            return;
        }
        this->mapAndTime.armySizeLimit = ASZL_UNLIMITED;
    }

}
}
