#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D11E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0F90
    void AICState::playJokeBikFromAIToHuman(int playerID, int aiType)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, aiType, 20);
    }
}
}
