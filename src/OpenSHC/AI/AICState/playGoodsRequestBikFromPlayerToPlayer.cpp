#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0C70
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0A20
    void AICState::playGoodsRequestBikFromPlayerToPlayer(int playerID, int targetPlayerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }
        if (targetPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID != 0) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, DAT_GameState.playerDataArray[playerID].aiType - 1, 14);
    }
}
}
