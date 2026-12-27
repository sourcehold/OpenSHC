#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459090
    // FUNCTION: STRONGHOLDCRUSADER 0x00458E60
    void GameStateStructures::updateCrowding()
    {
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            if (this->playerDataArray[playerID].currentPopulation <= this->playerDataArray[playerID].populationCap) {
                // Match-driven: one arm per sign of the population. The compiler merges the arms back, but only
                // after register allocation; with them the zero is served before the loop counter (zero in edi,
                // counter in ebx) as in the original.
                if (this->playerDataArray[playerID].currentPopulation < 0) {
                    this->playerDataArray[playerID].crowding = 0;
                } else if (this->playerDataArray[playerID].currentPopulation == 0) {
                    this->playerDataArray[playerID].crowding = 0;
                } else {
                    this->playerDataArray[playerID].crowding = 0;
                }
                continue;
            }

            int const populationCap = this->playerDataArray[playerID].populationCap;
            if (this->playerDataArray[playerID].currentPopulation <= 0) {
                this->playerDataArray[playerID].crowding = 0;
            } else if (populationCap <= 0) {
                this->playerDataArray[playerID].crowding = CRWD_WITHOUT_HOUSING;
            } else {
                this->playerDataArray[playerID].crowding
                    = (this->playerDataArray[playerID].currentPopulation * 100) / populationCap;
            }
        }
    }

} // namespace Game
} // namespace OpenSHC
