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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EFFC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004EFC30
    void AIVState::aiPlaceAdditionalOxtether(int playerID)
    {
        if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(Map::M_MAPPER_OXENBASE, playerID, FALSE)
            || DAT_BuildingsState.freeBuildingSlots < AIVBC_MIN_FREE_BUILDING_SLOTS) {
            return;
        }

        int const quarryID = DAT_GameState.playerDataArray[playerID].oxTetherTargetQuarryID;
        this->findSuitableGridLocationFittingCriteria((short)DAT_BuildingsState.buildings[quarryID].x / 5
                + DAT_AIVDefinedData.OffsetsForFiveByFiveAreaSpotCheck[this->mapExtraInfo.algBuildingPlacementNudge % 9]
                    .x,
            (short)DAT_BuildingsState.buildings[quarryID].y / 5
                + DAT_AIVDefinedData.OffsetsForFiveByFiveAreaSpotCheck[this->mapExtraInfo.algBuildingPlacementNudge % 9]
                    .y);
        if (this->buildingApproriateGridXPosition == -1) {
            return;
        }

        ++this->heatMaps[this->buildingApproriateGridXPosition][this->buildingAppropriateGridYPosition].structureCount;
        DAT_TileMapState.placeBuilding(playerID, this->buildingApproriateGridXPosition * 5,
            this->buildingAppropriateGridYPosition * 5, Map::M_MAPPER_OXENBASE,
            DAT_TileMapState.getBuildingSizeForCommandBuildingType(Map::M_MAPPER_OXENBASE),
            // rotation 15 is a magic value: the building ends up with rotation 0
            // unless DAT_TileMapState::skipPlacementCheck is set
            15);

        // link the new ox tether to the first free slot of the quarry
        int const oxTetherID = DAT_TileMapState.placedBuildingID;
        for (int tetherIndex = 0; tetherIndex < 3; ++tetherIndex) {
            if (DAT_BuildingsState.buildings[quarryID].quarryLinkedOxTethers[tetherIndex] == 0) {
                DAT_BuildingsState.buildings[quarryID].quarryLinkedOxTethers[tetherIndex] = (short)oxTetherID;
                break;
            }
        }
        DAT_BuildingsState.buildings[oxTetherID].oxtetherLinkedQuarryID = (short)quarryID;
    }

}
}
