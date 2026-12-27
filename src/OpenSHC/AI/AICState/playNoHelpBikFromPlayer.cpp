#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D12A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D1050
    void AICState::playNoHelpBikFromPlayer(int playerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, DAT_GameState.playerDataArray[playerID].aiType - 1, 31);
    }
}
}
