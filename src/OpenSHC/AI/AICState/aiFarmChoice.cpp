#include "../AICState.func.hpp"

#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB3D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB180
    int AICState::aiFarmChoice(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return 0;
        return (&this->aics[aiType - 1].farm1)[DAT_GameState.playerDataArray[playerID].aiFarmIndex];
    }
}
}
