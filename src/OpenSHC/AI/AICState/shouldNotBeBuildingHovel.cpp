#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004CB5B0
    BOOLEnum AICState::shouldNotBeBuildingHovel(int playerID, Map::MappersEnum mapper)
    {
        if (mapper != Map::M_MAPPER_HOVEL) {
            return FALSE;
        }

        int const populationCap = DAT_GameState::instance.playerDataArray[playerID].populationCap;
        if (populationCap <= 12) {
            return FALSE;
        }

        if (DAT_GameState::instance.playerDataArray[playerID].currentPopulation < populationCap) {
            return TRUE;
        }

        if (DAT_GameState::instance.playerDataArray[playerID].previousAvailablePeasants >= 5) {
            return TRUE;
        }

        if (DAT_GameState::instance.playerDataArray[playerID].averagePopulationGrowthUnk >= 5) {
            return TRUE;
        }

        return DAT_GameState::instance.playerDataArray[playerID].popularity < 5000;
    }
}
}
