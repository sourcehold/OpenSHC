#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0F40
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0CF0
    void AICState::playNervous1BikFromPlayer(int playerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].nervous1BikCooldown != 0) {
            return;
        }

        DAT_GameState.playerDataArray[playerID].nervous1BikCooldown = AMCD_NERVOUS1;
        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, DAT_GameState.playerDataArray[playerID].aiType - 1, 8);
    }
}
}
