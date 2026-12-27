#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041B7D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041B7C0
        void BuildingsState::computeBuildingEntranceFlagsForOrientations(int buildingID)
        {
            // Marks the sides of a keep-like building that have an entrance (field_0x280 holds one flag per side).
            uint const size = this->buildings[buildingID].widthOrHeight;
            int const tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[size];
            int sideLength;
            if (size == 4) {
                sideLength = size;
            } else if (size == 5) {
                sideLength = size;
            } else if (size == 6) {
                sideLength = size;
            } else {
                return;
            }
            int tryIndex;
            if (size == 4) {
                tryIndex = tileCount - 1;
            } else {
                tryIndex = tileCount - 2;
            }
            for (int side = 0; side < countof(this->buildings[buildingID].sideBordersWall); ++side) {
                this->buildings[buildingID].sideBordersWall[side] = false;
            }
            for (int i = 0; i < tileCount; ++i) {
                this->setupBuildingEntrancesOffset(size, 1, tryIndex, 0);
                ++tryIndex;
                if (tryIndex >= tileCount) {
                    tryIndex = 0;
                }
                uint const logic
                    = DAT_TileMapState
                          .LogicLayer[DAT_ViewportRenderState
                                          .translationMatrix[this->buildings[buildingID].y + this->DAT_TempYOffset]
                                          .addXgetTile
                              + this->buildings[buildingID].x + this->DAT_TempXOffset];
                if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0 && (logic & LogicHelpers::L_STOCKPILE) == 0
                    && (logic & LogicHelpers::L_CRENEL) == 0) {
                    this->buildings[buildingID].sideBordersWall[i / sideLength] = true;
                }
            }
        }

    }
}
}
