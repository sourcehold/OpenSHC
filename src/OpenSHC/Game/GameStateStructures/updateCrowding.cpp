#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    /*
      This form differs from the original in register allocation only: edi and ebx are swapped.
      The original walks the players with one pointer at playerDataArray[1].currentPopulation, stepping
      sizeof(PlayerData), and reaches populationCap and crowding at negative offsets from it
      (add ecx, 0x368b4; mov esi, [ecx - 0x210c]; mov [ecx - 0x2100], ...). Writing that walk out matches
      100%:

        #define PLAYER_FIELD(type, field) \
            (*(type*)((char*)currentPopulation + offsetof(PlayerData, field) - offsetof(PlayerData, currentPopulation)))

        int* currentPopulation = &this->playerDataArray[1].currentPopulation;
        for (int playerID = 1; playerID != countof(this->playerDataArray); ++playerID) {
            int const populationCap = PLAYER_FIELD(int, populationCap);
            int const population = PLAYER_FIELD(int, currentPopulation);
            if (population <= populationCap) {
                PLAYER_FIELD(int, crowding) = 0;
                currentPopulation += sizeof(PlayerData) / sizeof(int);
                continue;
            }
            if (population <= 0) {
                PLAYER_FIELD(int, crowding) = 0;
            } else if (populationCap <= 0) {
                PLAYER_FIELD(int, crowding) = 150;
            } else {
                PLAYER_FIELD(int, crowding) = (population * 100) / populationCap;
            }
            currentPopulation += sizeof(PlayerData) / sizeof(int);
        }
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x00458E60
    void GameStateStructures::updateCrowding()
    {
        for (int playerID = 1; playerID < countof(this->playerDataArray); ++playerID) {
            if (this->playerDataArray[playerID].currentPopulation <= this->playerDataArray[playerID].populationCap) {
                this->playerDataArray[playerID].crowding = 0;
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
