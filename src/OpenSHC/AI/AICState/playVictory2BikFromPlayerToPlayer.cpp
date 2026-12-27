#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0EC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0C70
    void AICState::playVictory2BikFromPlayerToPlayer(int playerID, int targetPlayerID)
    {
        if (DAT_GameState.playerDataArray[targetPlayerID].aiType == AITA_NULL) {
            return;
        }
        if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
            return;
        }
        if (DAT_UnitsState.getAliveLordForPlayer(targetPlayerID) == 0) {
            return;
        }
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[targetPlayerID].victory2BikCooldown != 0) {
            return;
        }

        DAT_GameState.playerDataArray[targetPlayerID].victory2BikCooldown = AMCD_VICTORY2;
        if (playerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(
            targetPlayerID, DAT_GameState.playerDataArray[targetPlayerID].aiType - 1, 11);
    }
}
}
