#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041BA10
        // FUNCTION: STRONGHOLDCRUSADER 0x0041BA00
        int BuildingsState::findParticularBuilding(
            int playerID, int x, int y, int buildingSize, BuildingType buildingType, int buildingID)
        {
            int const tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[buildingSize];
            int try_ = 0;
            for (int i = 0; i < tileCount; ++i) {
                this->setupBuildingEntrancesOffset(buildingSize, 1, try_, 0);
                int const tile = DAT_ViewportRenderState.translationMatrix[this->DAT_TempYOffset + y].addXgetTile
                    + this->DAT_TempXOffset + x;
                int const foundID = DAT_TileMapState.BuildingLayer[tile];
                if (foundID > 0 && buildingID != foundID && this->buildings[foundID].logicalState == BLS_NORMAL
                    && this->buildings[foundID].buildingType == buildingType) {
                    return foundID;
                }
                ++try_;
                if (try_ >= tileCount) {
                    try_ = 0;
                }
            }
            return 0;
        }

    }
}
}
