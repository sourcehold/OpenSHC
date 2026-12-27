#include "../AICState.func.hpp"

#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D01B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CFF60
    BOOLEnum AICState::yieldCowThrow(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType != AITA_NULL) {
            int const aicIndex = aiType - 1;
            if (DAT_GameState.mapAndTime.skirmishNoCowThrowing == 0 && this->aics[aicIndex].CowThrowInterval != 0
                && DAT_GameState.playerDataArray[playerID].availableCows > 0) {
                DAT_GameState.playerDataArray[playerID].aiCowThrowCounter++;
                if (DAT_GameState.playerDataArray[playerID].aiCowThrowCounter > this->aics[aicIndex].CowThrowInterval) {
                    DAT_GameState.playerDataArray[playerID].aiCowThrowCounter = 0;
                    return TRUE;
                }
            }
        }
        return FALSE;
    }
}
}
