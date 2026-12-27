#include "../AICState.func.hpp"

#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB370
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB120
    int AICState::getAIBuildInterval(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return 0;
        return this->aics[aiType - 1].buildInterval;
    }
}
}
