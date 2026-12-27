#include "../AICState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE0B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDE60
    void AICState::setCurrentAttackStrength(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL)
            return;
        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        int const randomPercent = SEC_RNG.currentNumber2 % 100;
        SEC_RNG.nextRandomNumber2();

        DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength
            = (this->aics[aicIndex].AttForceRandom * randomPercent) / 100;
        DAT_GameState.playerDataArray[playerID].currentAttackWave++;

        if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] > AAST_RICH_GOLD) {
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength
                += DAT_GameState.playerDataArray[playerID].currentAttackWave * AAST_RICH_PER_WAVE;
        } else {
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength
                += DAT_GameState.playerDataArray[playerID].currentAttackWave * AAST_PER_WAVE;
        }

        if (DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength > AAST_MAX_RANDOM_STRENGTH) {
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength = AAST_MAX_RANDOM_STRENGTH;
        }
    }
}
}
