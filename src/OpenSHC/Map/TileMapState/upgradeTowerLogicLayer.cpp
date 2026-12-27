#include "../TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00507600
    // FUNCTION: STRONGHOLDCRUSADER 0x00507280
    void TileMapState::upgradeTowerLogicLayer(int buildingID)
    {
        int buildingSizeTileIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(
                buildingSizeTileIndex, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
            int tile = DAT_ViewportRenderState
                           .translationMatrix[DAT_BuildingsState.buildings[buildingID].y + this->buildingY]
                           .addXgetTile
                + DAT_BuildingsState.buildings[buildingID].x + this->buildingX;
            this->LogicLayer[tile] &= ~L_BUILDING;
            if (DAT_TerrainDefinedData.TowerTileOffsetsBySize[DAT_BuildingsState.buildings[buildingID].widthOrHeight][0]
                == buildingSizeTileIndex) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else if (DAT_TerrainDefinedData
                           .TowerTileOffsetsBySize[DAT_BuildingsState.buildings[buildingID].widthOrHeight][1]
                == buildingSizeTileIndex) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else if (DAT_TerrainDefinedData
                           .TowerTileOffsetsBySize[DAT_BuildingsState.buildings[buildingID].widthOrHeight][2]
                == buildingSizeTileIndex) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else if (DAT_TerrainDefinedData
                           .TowerTileOffsetsBySize[DAT_BuildingsState.buildings[buildingID].widthOrHeight][3]
                == buildingSizeTileIndex) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else {
                this->LogicLayer[tile] |= L_KEEP_NON_MANOR_HOUSE;
            }
            buildingSizeTileIndex++;
        } while (buildingSizeTileIndex < this->constructionTileCount);
        this->updatePathLinkagesForBuilding(buildingID);
    }

}
}
