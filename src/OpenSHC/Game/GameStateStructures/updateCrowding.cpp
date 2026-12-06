#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

#define PLAYER_FIELD(type, field)                                                                                      \
    (*(type*)((char*)currentPopulation + offsetof(PlayerData, field) - offsetof(PlayerData, currentPopulation)))

    // FUNCTION: STRONGHOLDCRUSADER 0x00458E60
    void GameStateStructures::updateCrowding()
    {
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
    }

#undef PLAYER_FIELD

} // namespace Game
} // namespace OpenSHC
