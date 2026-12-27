#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0E00
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0BB0
    void AICState::playGoodsSentBikFromPlayerToPlayer(int playerID, int targetPlayerID)
    {
        if (!DAT_UnitsState.getAliveLordForPlayer(playerID)) {
            return;
        }
        if (targetPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, DAT_GameState.playerDataArray[playerID].aiType - 1, 29);
    }
}
}
