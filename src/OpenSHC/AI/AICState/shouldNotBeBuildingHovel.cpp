#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB800
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB5B0
    BOOLEnum AICState::shouldNotBeBuildingHovel(int playerID, Map::MappersEnum mapper)
    {
        if (mapper != Map::M_MAPPER_HOVEL) {
            return FALSE;
        }

        int const populationCap = DAT_GameState.playerDataArray[playerID].populationCap;
        if (populationCap <= AHVB_MIN_POPULATION_CAP) {
            return FALSE;
        }

        if (DAT_GameState.playerDataArray[playerID].currentPopulation < populationCap) {
            return TRUE;
        }

        if (DAT_GameState.playerDataArray[playerID].previousAvailablePeasants >= AHVB_ENOUGH_PEASANTS) {
            return TRUE;
        }

        if (DAT_GameState.playerDataArray[playerID].averageAvailablePeasants >= AHVB_ENOUGH_PEASANTS) {
            return TRUE;
        }

        return DAT_GameState.playerDataArray[playerID].popularity < AHVB_MIN_POPULARITY;
    }
}
}
