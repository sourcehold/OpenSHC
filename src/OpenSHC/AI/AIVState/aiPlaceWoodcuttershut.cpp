#include "../AIVState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004EFAB0
    void AIVState::aiPlaceWoodcuttershut(int playerID)
    {
        if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(Map::M_MAPPER_WOODSMAN, playerID, FALSE)
            || DAT_BuildingsState.unknownCountdown01 < 20) {
            return;
        }
        this->findAppropriateWoodCutterGridLocation(playerID);
        if (this->buildingApproriateGridXPosition == -1) {
            return;
        }
        this->heatMaps[(uint)this->buildingApproriateGridXPosition][this->buildingAppropriateGridYPosition]
            .woodRelatedCountdownTo0 = 4;
        // search around the result of the woodcutter search
        this->findSuitableGridLocationFittingCriteria(
            this->buildingApproriateGridXPosition, this->buildingAppropriateGridYPosition);
        if (this->buildingApproriateGridXPosition == -1) {
            return;
        }
        ++this->heatMaps[(uint)this->buildingApproriateGridXPosition][this->buildingAppropriateGridYPosition]
              .structureCount;
        DAT_TileMapState.placeBuilding(playerID, this->buildingApproriateGridXPosition * 5,
            this->buildingAppropriateGridYPosition * 5, Map::M_MAPPER_WOODSMAN,
            DAT_TileMapState.getBuildingSizeForCommandBuildingType(Map::M_MAPPER_WOODSMAN), Map::Enums::MO_NONE);
    }

}
}
