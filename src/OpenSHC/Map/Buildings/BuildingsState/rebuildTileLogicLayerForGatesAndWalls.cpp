#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419AD0
        // FUNCTION: STRONGHOLDCRUSADER 0x00419AC0
        void BuildingsState::rebuildTileLogicLayerForGatesAndWalls()
        {
            for (int buildingID = 1; buildingID < 2000; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                    && (DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSELARGE
                        || DAT_BuildingsState.buildings[buildingID].buildingType == BT_GATEHOUSESMALL
                        || DAT_BuildingsState.buildings[buildingID].buildingType == BT_WOODGATE1)) {
                    int i = 0;
                    do {
                        DAT_TileMapState.getBuildingSizeIndexMappingData(
                            i, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
                        int const tile = DAT_ViewportRenderState
                                             .translationMatrix[DAT_BuildingsState.buildings[buildingID].y
                                                 + DAT_TileMapState.buildingY]
                                             .addXgetTile
                            + DAT_BuildingsState.buildings[buildingID].x + DAT_TileMapState.buildingX;
                        if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_WOODGATE1) {
                            DAT_TileMapState.LogicLayer[tile] = DAT_TileMapState.LogicLayer[tile]
                                    & ~(LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_LOW_WALL)
                                | LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
                            // 0x20 is MD_GATEHOUSE_RAISED; including MiscDisplay.hpp for it moves
                            // UpdateCatapultBuilding, a later member of this unit: 100% -> 99.6%
                            DAT_TileMapState.MiscDisplayLayer[tile] &= ~0x20;
                            DAT_TileMapState.HeightLayer[tile]
                                = (byte)DAT_BuildingsState.buildings[buildingID].terrainHeight;
                        } else {
                            DAT_TileMapState.LogicLayer[tile] |= LogicHelpers::L_WALL_OR_GATEHOUSE;
                            DAT_TileMapState.WallOwnerLayer[tile] = DAT_TileMapState.WallOwnerLayer[tile] & 0xf8
                                | DAT_BuildingsState.buildings[buildingID].owner - 1;
                        }
                        DAT_TileMapState.LogicLayer[tile] &= ~LogicHelpers::L_BUILDING;
                        ++i;
                    } while (i < DAT_TileMapState.constructionTileCount);
                }
            }
        }

    }
}
}
