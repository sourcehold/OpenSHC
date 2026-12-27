#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045C180
    // FUNCTION: STRONGHOLDCRUSADER 0x0045BF50
    void GameStateStructures::updateTaxing()
    {
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id > 0
                && this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id > 0) {
                if (this->playerDataArray[playerID].taxesSetting < 3) {
                    this->playerDataArray[playerID].taxBribeMonthlyAccumulator
                        += this->calculateTaxBribeExpenseForPlayer(playerID,
                            this->playerDataArray[playerID].taxesSetting,
                            this->playerDataArray[playerID].currentPopulation);
                } else if (this->playerDataArray[playerID].taxesSetting > 3) {
                    this->playerDataArray[playerID].taxIncomeMonthlyAccumulator
                        += this->calculateTaxIncomeForPlayer(playerID, this->playerDataArray[playerID].taxesSetting,
                            this->playerDataArray[playerID].currentPopulation);
                }
                if (this->mapAndTime.monthChanged != 0) {
                    this->playerDataArray[playerID].taxBribeMonthlyAccumulator /= TGR_ACCUMULATOR_DIVISOR;
                    this->playerDataArray[playerID].taxIncomeMonthlyAccumulator /= TGR_ACCUMULATOR_DIVISOR;
                    this->playerDataArray[playerID].currentResources[Resources::RT_GOLD]
                        += this->playerDataArray[playerID].taxIncomeMonthlyAccumulator;
                    DAT_GameSynchronyState.finalResults.finalGold[playerID]
                        += this->playerDataArray[playerID].taxIncomeMonthlyAccumulator;
                    this->playerDataArray[playerID].currentResources[Resources::RT_GOLD]
                        -= this->playerDataArray[playerID].taxBribeMonthlyAccumulator;
                    if (this->playerDataArray[playerID].currentResources[Resources::RT_GOLD] < 0) {
                        this->playerDataArray[playerID].currentResources[Resources::RT_GOLD] = 0;
                    }
                    this->playerDataArray[playerID].lastMonthsBribeTax
                        = this->playerDataArray[playerID].taxBribeMonthlyAccumulator;
                    this->playerDataArray[playerID].lastMonthsIncomeTax
                        = this->playerDataArray[playerID].taxIncomeMonthlyAccumulator;
                    this->playerDataArray[playerID].taxIncomeMonthlyAccumulator = 0;
                    this->playerDataArray[playerID].taxBribeMonthlyAccumulator = 0;
                    this->playerDataArray[playerID].beforeLastMonthsGold
                        = this->playerDataArray[playerID].lastMonthsGold;
                    this->playerDataArray[playerID].lastMonthsGold
                        = this->playerDataArray[playerID].currentResources[Resources::RT_GOLD];
                    this->playerDataArray[playerID].marketGold = 0;
                }
            }
        }
    }

}
}
