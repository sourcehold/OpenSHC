#include "../AICState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE160
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDF10
    void AICState::setCurrentAttackRaidParameter(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return;
        int aicIndex = aiType - 1;

        int randomPercent = SEC_RNG.currentNumber2 % 100;
        SEC_RNG.nextRandomNumber2();

        int attackedPlayerID = DAT_GameState.playerDataArray[playerID].raidTargetPlayerID;
        int raidUnits = this->aics[aicIndex].RaidUnitsRandom;
        if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] < ARSZ_POOR_GOLD) {
            raidUnits = 0;
        } else if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
            >= ARSZ_RICH_GOLD) {
            raidUnits *= ARSZ_RICH_MULTIPLIER;
        }

        if (DAT_GameState.playerDataArray[attackedPlayerID].currentResources[Game::Resources::RT_GOLD]
            < ARSZ_POOR_TARGET_GOLD) {
            raidUnits = -(this->aics[aicIndex].RaidUnitsBase / ARSZ_POOR_TARGET_DIVISOR);
        }

        DAT_GameState.playerDataArray[playerID].currentAttackRaidParameter = (raidUnits * randomPercent) / 100;
    }
}
}
