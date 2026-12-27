#include "../AICState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0360
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0110
    void AICState::setAttackCoordinationLevel(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL) {
            return;
        }
        int willingnessPercentage = this->aics[aiType - 1].AttCoordinationPreference
            + DAT_GameState.playerDataArray[playerID].currentAttackWave * AACO_WILLINGNESS_PER_WAVE;
        if (AACO_MAX_WILLINGNESS < willingnessPercentage) {
            willingnessPercentage = AACO_MAX_WILLINGNESS;
        }
        int const rngMod100 = SEC_RNG.currentNumber2 % 100;
        SEC_RNG.nextRandomNumber2();
        if (rngMod100 < willingnessPercentage / AACO_FULL_COORDINATION_DIVISOR) {
            DAT_GameState.playerDataArray[playerID].aiAttackCoordinationLevel = 2;
            return;
        }
        DAT_GameState.playerDataArray[playerID].aiAttackCoordinationLevel = rngMod100 < willingnessPercentage;
    }
}
}
