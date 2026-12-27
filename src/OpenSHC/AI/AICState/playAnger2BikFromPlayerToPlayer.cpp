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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0E50
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0C00
    void AICState::playAnger2BikFromPlayerToPlayer(int playerID, int targetPlayerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL) {
            return;
        }
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].anger2BikCooldown != 0) {
            return;
        }

        DAT_GameState.playerDataArray[playerID].anger2BikCooldown = AMCD_ANGER2;
        if (targetPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, DAT_GameState.playerDataArray[playerID].aiType - 1, 6);
    }
}
}
