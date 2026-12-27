#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041B8A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041B890
        void BuildingsState::findQuarryPileLocation(undefined4 playerID, int x, int y, int buildingSize, int pileSize,
            int tryUnk, MappersEnum commandBuildingType)
        {
            int const tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[buildingSize];
            int try_ = tileCount / 4;
            for (int i = 0; i < tileCount; ++i) {
                this->setupBuildingEntrancesOffset(buildingSize, pileSize, try_, tryUnk);
                DAT_TileMapState.DAT_TempBuildingRotation = 0;
                DAT_TileMapState.checkBuildingCanBePlacedHere(
                    playerID, this->DAT_TempXOffset + x, this->DAT_TempYOffset + y, commandBuildingType, pileSize);
                if (DAT_TileMapState.buildingPlacementFail == 0) {
                    return;
                }
                ++try_;
                if (try_ >= tileCount) {
                    try_ = 0;
                }
            }
        }

    }
}
}
