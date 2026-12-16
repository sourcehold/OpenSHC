#include "../AICState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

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

        if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] > 10000) {
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength
                += DAT_GameState.playerDataArray[playerID].currentAttackWave * 7;
        } else {
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength
                += DAT_GameState.playerDataArray[playerID].currentAttackWave * 5;
        }

        if (DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength > 200) {
            DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength = 200;
        }
    }
}
}
