#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041BAC0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041BAB0
        int BuildingsState::findAccessibleAreaNearBuildingLocation(int x, int y, int buildingSize)
        {
            int const tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[buildingSize];
            for (int try_ = 0; try_ < tileCount; ++try_) {
                this->setupBuildingEntrancesOffset(buildingSize, 1, try_, 0);
                int const tile = DAT_ViewportRenderState.translationMatrix[this->DAT_TempYOffset + y].addXgetTile
                    + this->DAT_TempXOffset + x;
                if (DAT_TileMapState.PathConnectionLayer[tile] != 0) {
                    return DAT_TileMapState.PathConnectionLayer[tile];
                }
            }
            return 0;
        }

    }
}
}
