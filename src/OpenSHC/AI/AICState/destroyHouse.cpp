#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004CB810
    BOOLEnum AICState::destroyHouse(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL)
            return FALSE;
        if (DAT_GameState.playerDataArray[playerID].currentPopulation
            > DAT_GameState.playerDataArray[playerID].populationCap)
            return FALSE;
        if (DAT_GameState.playerDataArray[playerID].currentPopulation <= 8)
            return FALSE;
        if (DAT_GameState.playerDataArray[playerID].averagePopulationGrowthUnk <= 20)
            return FALSE;

        int hovelID = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_HOVEL);
        if (hovelID == 0)
            return FALSE;

        DAT_BuildingsState.giveBackResourceForDestroyedBuilding(hovelID, playerID, 50);
        DAT_BuildingsState.destroyBuilding(hovelID);
        return TRUE;
    }
}
}
