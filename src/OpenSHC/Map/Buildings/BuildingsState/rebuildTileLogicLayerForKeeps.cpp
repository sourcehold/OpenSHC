#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419BF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00419BE0
        void BuildingsState::rebuildTileLogicLayerForKeeps()
        {
            for (int buildingID = 1; buildingID < 2000; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                    && DAT_BuildingDefinedData
                            .BuildingIsKeepArray[DAT_BuildingsState.buildings[buildingID].buildingType]
                        != 0) {
                    int i = 0;
                    do {
                        DAT_TileMapState.getBuildingSizeIndexMappingData(
                            i, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
                        int const tile = DAT_ViewportRenderState
                                             .translationMatrix[DAT_BuildingsState.buildings[buildingID].y
                                                 + DAT_TileMapState.buildingY]
                                             .addXgetTile
                            + DAT_BuildingsState.buildings[buildingID].x + DAT_TileMapState.buildingX;
                        DAT_TileMapState.LogicLayer[tile]
                            = DAT_TileMapState.LogicLayer[tile] & ~LogicHelpers::L_BUILDING
                            | LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
                        ++i;
                    } while (i < DAT_TileMapState.constructionTileCount);
                }
            }
        }

    }
}
}
