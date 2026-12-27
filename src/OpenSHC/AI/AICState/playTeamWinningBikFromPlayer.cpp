#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1250
    // FUNCTION: STRONGHOLDCRUSADER 0x004D1000
    void AICState::playTeamWinningBikFromPlayer(int playerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].aiBuildingDestroyChoiceTracker != 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker != 0) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, DAT_GameState.playerDataArray[playerID].aiType - 1, 30);
    }
}
}
