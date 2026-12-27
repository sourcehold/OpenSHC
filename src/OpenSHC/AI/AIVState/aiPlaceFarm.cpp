#include "../AIVState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EFDF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004EFA60
    BOOLEnum AIVState::aiPlaceFarm(int playerID, MappersEnum buildingType)
    {
        // despite its declared type, buildingType holds a BuildingType
        if (buildingType <= 0) {
            return FALSE;
        }
        if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                DAT_BuildingsState.convertBuildingTypeToCommandBuildingType((Map::Buildings::BuildingType)buildingType),
                playerID, FALSE)) {
            return FALSE;
        }
        return this->findSuitableFarmLocationAndPlaceFarm(playerID, buildingType) != FALSE;
    }

}
}
