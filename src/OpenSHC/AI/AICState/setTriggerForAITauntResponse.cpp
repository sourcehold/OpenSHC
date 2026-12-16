#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004D1090
    void AICState::setTriggerForAITauntResponse()
    {
        if (DAT_GameCore.getAreWeInAInGameMenu()) {
            this->aiTauntResponseTimeWindow = timeGetTime();
        }
    }
}
}
