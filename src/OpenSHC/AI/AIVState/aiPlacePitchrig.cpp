#include "../AIVState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F0120
    // FUNCTION: STRONGHOLDCRUSADER 0x004EFD90
    void AIVState::aiPlacePitchrig(int playerID)
    {
        if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(Map::M_MAPPER_PITCH_WORKINGS, playerID, FALSE)
            || DAT_BuildingsState.freeBuildingSlots < AIVBC_MIN_FREE_BUILDING_SLOTS) {
            return;
        }
        this->findAppropriateGridLocationForResourceTypeBuilding(playerID, AIGCRT_OIL);
        if (this->buildingApproriateGridXPosition == -1) {
            return;
        }
        ++this->heatMaps[this->buildingApproriateGridXPosition][this->buildingAppropriateGridYPosition].structureCount;
        DAT_TileMapState.placeBuilding(playerID, this->buildingApproriateGridXPosition * 5,
            this->buildingAppropriateGridYPosition * 5, Map::M_MAPPER_PITCH_WORKINGS,
            DAT_TileMapState.getBuildingSizeForCommandBuildingType(Map::M_MAPPER_PITCH_WORKINGS),
            // rotation 15 is a magic value: the building ends up with rotation 0
            // unless DAT_TileMapState::skipPlacementCheck is set
            15);
    }

}
}
