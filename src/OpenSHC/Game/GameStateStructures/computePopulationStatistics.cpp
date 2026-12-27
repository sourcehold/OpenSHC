#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B160
    // FUNCTION: STRONGHOLDCRUSADER 0x0045AF30
    void GameStateStructures::computePopulationStatistics()
    {
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            this->playerDataArray[playerID].currentPopulation
                = ((this->playerDataArray[playerID].countEntities
                       - this->playerDataArray[playerID].nonInteractiveCitizenCount)
                      - this->playerDataArray[playerID].drunkardCount)
                - this->playerDataArray[playerID].armySize;
            if (this->playerDataArray[playerID].lordID != 0
                && DAT_UnitsState.units[this->playerDataArray[playerID].lordID].uid
                    == this->playerDataArray[playerID].lordUID) {
                --this->playerDataArray[playerID].currentPopulation;
            }
            if (this->playerDataArray[playerID].ladyID != 0
                && DAT_UnitsState.units[this->playerDataArray[playerID].ladyID].uid
                    == this->playerDataArray[playerID].ladyUID) {
                --this->playerDataArray[playerID].currentPopulation;
            }
            if (this->playerDataArray[playerID].jesterID != 0
                && DAT_UnitsState.units[this->playerDataArray[playerID].jesterID].uid
                    == this->playerDataArray[playerID].jesterUID) {
                --this->playerDataArray[playerID].currentPopulation;
            }
            this->playerDataArray[playerID].workingPopulation = this->playerDataArray[playerID].currentPopulation_2
                - this->playerDataArray[playerID].availablePeasantsOrHousedPeasants;
            if (this->playerDataArray[playerID].blessedPeopleCount <= 0) {
                this->playerDataArray[playerID].blessedPeoplePercentage = 0;
            } else {
                int const total = this->playerDataArray[playerID].unblessedPeopleCount
                    + this->playerDataArray[playerID].blessedPeopleCount;
                int blessedPercentage;
                if (total == 0) {
                    blessedPercentage = 100;
                } else {
                    blessedPercentage = (this->playerDataArray[playerID].blessedPeopleCount * 100) / total;
                }
                this->playerDataArray[playerID].blessedPeoplePercentage = blessedPercentage;
            }
            if (this->mapAndTime.startOfDay) {
                this->playerDataArray[playerID]
                    .populationGrowth[this->playerDataArray[playerID].populationGrowthStatisticCounter]
                    = this->playerDataArray[playerID].availablePeasantsOrHousedPeasants;
                ++this->playerDataArray[playerID].populationGrowthStatisticCounter;
                if (this->playerDataArray[playerID].populationGrowthStatisticCounter
                    >= countof(this->playerDataArray[playerID].populationGrowth)) {
                    this->playerDataArray[playerID].populationGrowthStatisticCounter = 0;
                }
                int growthSum = 0;
                for (int sample = 0; sample < countof(this->playerDataArray[playerID].populationGrowth); ++sample) {
                    growthSum += this->playerDataArray[playerID].populationGrowth[sample];
                }
                this->playerDataArray[playerID].averageAvailablePeasants
                    = growthSum / countof(this->playerDataArray[playerID].populationGrowth);
            }
            if (this->mapAndTime.monthChanged != 0) {
                if (this->mapAndTime.populationIndex < countof(this->mapAndTime.playerPopulationStatistics[playerID])) {
                    this->mapAndTime.playerPopulationStatistics[playerID][this->mapAndTime.populationIndex]
                        = (short)this->playerDataArray[playerID].currentPopulation;
                } else {
                    // Running average move values
                    for (int sample = 0; sample < countof(this->mapAndTime.playerPopulationStatistics[playerID]) - 1;
                        ++sample) {
                        this->mapAndTime.playerPopulationStatistics[playerID][sample]
                            = this->mapAndTime.playerPopulationStatistics[playerID][sample + 1];
                    }
                    this->mapAndTime
                        .playerPopulationStatistics[playerID]
                                                   [countof(this->mapAndTime.playerPopulationStatistics[playerID]) - 1]
                        = (short)this->playerDataArray[playerID].currentPopulation;
                }
            }
            if (this->playerDataArray[playerID].currentPopulation
                > DAT_GameSynchronyState.finalResults.finalMaxPopulation[playerID]) {
                DAT_GameSynchronyState.finalResults.finalMaxPopulation[playerID]
                    = (short)this->playerDataArray[playerID].currentPopulation;
            }
            if (DAT_GameCore.gameMode_2 != GM_EDITOR) {
                if (this->playerDataArray[playerID].tacticalPowersBarLevel < TPWR_BAR_MAXIMUM) {
                    ++this->playerDataArray[playerID].tacticalPowersBarLevel;
                }
                if (this->playerDataArray[playerID].goldDonation > 0) {
                    int goldIncrement = this->playerDataArray[playerID].goldDonation;
                    if (goldIncrement > TPWR_GOLD_PAID_PER_TICK) {
                        goldIncrement = TPWR_GOLD_PAID_PER_TICK;
                    }
                    this->playerDataArray[playerID].currentResources[Resources::RT_GOLD] += goldIncrement;
                    this->playerDataArray[playerID].goldDonation -= goldIncrement;
                    if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                        DAT_WindowAndDirectDraw.menuOverlayBltMode = 1;
                    }
                }
            }
        }
        if (this->mapAndTime.monthChanged != 0) {
            ++this->mapAndTime.populationIndex;
        }
        this->updateFoodTypesInStockForAllPlayers();
    }

} // namespace Game
} // namespace OpenSHC
