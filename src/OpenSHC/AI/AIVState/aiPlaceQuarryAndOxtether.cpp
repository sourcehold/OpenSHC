#include "../AIVState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"

#include "OpenSHC/Globals/DAT_AIVDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F0260
    // FUNCTION: STRONGHOLDCRUSADER 0x004EFED0
    void AIVState::aiPlaceQuarryAndOxtether(int playerID)
    {
        if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(Map::M_MAPPER_QUARRY, playerID, FALSE)
            || DAT_BuildingsState.freeBuildingSlots < AIVBC_MIN_FREE_BUILDING_SLOTS) {
            return;
        }
        this->findAppropriateGridLocationForResourceTypeBuilding(playerID, AIGCRT_BOULDER);
        if (this->buildingApproriateGridXPosition == -1) {
            return;
        }

        ++this->heatMaps[this->buildingApproriateGridXPosition][this->buildingAppropriateGridYPosition].structureCount;
        int const quarryXOffset
            = DAT_AIVDefinedData
                  .OffsetsForClockwiseThreeByThreeAreaCheck[this->mapExtraInfo.algBuildingPlacementNudge % 9]
                  .x;
        int const quarryYOffset
            = DAT_AIVDefinedData
                  .OffsetsForClockwiseThreeByThreeAreaCheck[this->mapExtraInfo.algBuildingPlacementNudge % 9]
                  .y;
        DAT_TileMapState.placeBuilding(playerID, quarryXOffset + this->buildingApproriateGridXPosition * 5,
            quarryYOffset + this->buildingAppropriateGridYPosition * 5, Map::M_MAPPER_QUARRY,
            DAT_TileMapState.getBuildingSizeForCommandBuildingType(Map::M_MAPPER_QUARRY),
            // rotation 15 is a magic value: the building ends up with rotation 0
            // unless DAT_TileMapState::skipPlacementCheck is set
            15);
        if (DAT_TileMapState.buildingPlacementFail) {
            return;
        }
        int const quarryID = DAT_TileMapState.placedBuildingID;
        this->findSuitableGridLocationFittingCriteria(
            this->buildingApproriateGridXPosition, this->buildingAppropriateGridYPosition);
        if (this->buildingApproriateGridXPosition == -1) {
            return;
        }

        // place an ox tether on the first free side and link it to the quarry
        for (int side = 0; side < 4; ++side) {
            int const xOffset = DAT_AIVDefinedData.OffsetsForSpotCheckThreeByThreeAreaOnTheSide[side].x;
            int const yOffset = DAT_AIVDefinedData.OffsetsForSpotCheckThreeByThreeAreaOnTheSide[side].y;
            DAT_TileMapState.placeBuilding(playerID, xOffset + this->buildingApproriateGridXPosition * 5,
                yOffset + this->buildingAppropriateGridYPosition * 5, Map::M_MAPPER_OXENBASE,
                DAT_TileMapState.getBuildingSizeForCommandBuildingType(Map::M_MAPPER_OXENBASE),
                // rotation 15 is a magic value: the building ends up with rotation 0
                // unless DAT_TileMapState::skipPlacementCheck is set
                15);
            if (!DAT_TileMapState.buildingPlacementFail) {
                int const oxTetherID = DAT_TileMapState.placedBuildingID;
                DAT_BuildingsState.buildings[quarryID].quarryLinkedOxTethers[0] = (short)oxTetherID;
                DAT_BuildingsState.buildings[oxTetherID].oxtetherLinkedQuarryID = (short)quarryID;
                return;
            }
        }
    }

}
}
