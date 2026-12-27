#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB0F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CAEA0
    void AICState::aiUpdateTaxesAndRations(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return;
        int const aicIndex = aiType - 1;

        int const popularity = DAT_GameState.playerDataArray[playerID].popularity;
        if (popularity <= this->aics[aicIndex].criticalPopularity)
            DAT_GameState.playerDataArray[playerID].aiPopularityDecisionValue = 2;
        else if (popularity <= this->aics[aicIndex].lowestPopularity)
            DAT_GameState.playerDataArray[playerID].aiPopularityDecisionValue = 1;
        else if (popularity >= this->aics[aicIndex].highestPopularity)
            DAT_GameState.playerDataArray[playerID].aiPopularityDecisionValue = 0;

        if (DAT_GameState.playerDataArray[playerID].aiPopularityDecisionValue == 2) {
            DAT_GameState.playerDataArray[playerID].taxesSetting = 2;
            if (DAT_GameState.playerDataArray[playerID].totalFood <= 0)
                DAT_GameState.playerDataArray[playerID].rationsSetting = 0;
            else if (DAT_GameState.playerDataArray[playerID].totalFood <= ATXR_CRITICAL_NORMAL_RATIONS_MAX_FOOD)
                DAT_GameState.playerDataArray[playerID].rationsSetting = 2;
            else if (DAT_GameState.playerDataArray[playerID].totalFood <= ATXR_CRITICAL_EXTRA_RATIONS_MAX_FOOD)
                DAT_GameState.playerDataArray[playerID].rationsSetting = 3;
            else
                DAT_GameState.playerDataArray[playerID].rationsSetting = 4;
        } else if (DAT_GameState.playerDataArray[playerID].aiPopularityDecisionValue == 1) {
            if (DAT_GameState.playerDataArray[playerID].taxesSetting > this->aics[aicIndex].taxesMin)
                DAT_GameState.playerDataArray[playerID].taxesSetting--;
            else
                DAT_GameState.playerDataArray[playerID].taxesSetting = this->aics[aicIndex].taxesMin;

            if (DAT_GameState.playerDataArray[playerID].totalFood <= 0)
                DAT_GameState.playerDataArray[playerID].rationsSetting = 0;
            else if (DAT_GameState.playerDataArray[playerID].totalFood <= ATXR_LOW_NORMAL_RATIONS_MAX_FOOD)
                DAT_GameState.playerDataArray[playerID].rationsSetting = 2;
            else
                DAT_GameState.playerDataArray[playerID].rationsSetting = 3;
            if (this->aics[aicIndex].doubleRationsFoodThreshold != 0
                && DAT_GameState.playerDataArray[playerID].totalFood >= this->aics[aicIndex].doubleRationsFoodThreshold)
                DAT_GameState.playerDataArray[playerID].rationsSetting = 4;
        } else if (DAT_GameState.playerDataArray[playerID].aiPopularityDecisionValue == 0) {
            if (DAT_GameState.playerDataArray[playerID].taxesSetting < this->aics[aicIndex].taxesMax) {
                int lowerTaxesLimit;
                if (DAT_GameState.playerDataArray[playerID].previousAvailablePeasants >= ATXR_MANY_PEASANTS)
                    lowerTaxesLimit = ATXR_MANY_PEASANTS_MIN_TAXES;
                else if (DAT_GameState.playerDataArray[playerID].previousAvailablePeasants >= ATXR_SOME_PEASANTS)
                    lowerTaxesLimit = ATXR_SOME_PEASANTS_MIN_TAXES;
                else
                    lowerTaxesLimit = ATXR_FEW_PEASANTS_MIN_TAXES;

                if (DAT_GameState.playerDataArray[playerID].storedPopularityPercent <= popularity)
                    DAT_GameState.playerDataArray[playerID].taxesSetting++;
                else if (DAT_GameState.playerDataArray[playerID].taxesSetting > lowerTaxesLimit)
                    DAT_GameState.playerDataArray[playerID].taxesSetting--;
            } else {
                DAT_GameState.playerDataArray[playerID].taxesSetting = this->aics[aicIndex].taxesMax;
            }

            if (DAT_GameState.playerDataArray[playerID].totalFood <= ATXR_HIGH_NO_RATIONS_MAX_FOOD) {
                DAT_GameState.playerDataArray[playerID].rationsSetting = 0;
            } else {
                DAT_GameState.playerDataArray[playerID].rationsSetting = 2;
                if (this->aics[aicIndex].doubleRationsFoodThreshold != 0
                    && DAT_GameState.playerDataArray[playerID].totalFood
                        >= this->aics[aicIndex].doubleRationsFoodThreshold)
                    DAT_GameState.playerDataArray[playerID].rationsSetting = 4;
            }
        }

        if (DAT_GameState.playerDataArray[playerID].taxesSetting < 0)
            DAT_GameState.playerDataArray[playerID].taxesSetting = 0;
        if (DAT_GameState.playerDataArray[playerID].taxesSetting > 11)
            DAT_GameState.playerDataArray[playerID].taxesSetting = 11;
        if (DAT_GameState.playerDataArray[playerID].rationsSetting < 0)
            DAT_GameState.playerDataArray[playerID].rationsSetting = 0;
        if (DAT_GameState.playerDataArray[playerID].rationsSetting > 4)
            DAT_GameState.playerDataArray[playerID].rationsSetting = 4;
    }
}
}
