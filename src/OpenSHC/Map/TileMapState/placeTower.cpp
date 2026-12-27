#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005074B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00507130
    void TileMapState::placeTower(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        int uniqueID = DAT_GameCore.uniqueGameObjectTracker;
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, variation);
        this->placedBuildingID = buildingID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            if (index < countof(DAT_BuildingsState.buildings[buildingID].tileRefs)) {
                DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            }
            this->HeightLayer[tile] = averageHeight;
            if (DAT_TerrainDefinedData.TowerTileOffsetsBySize[buildingSize][0] == index) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else if (DAT_TerrainDefinedData.TowerTileOffsetsBySize[buildingSize][1] == index) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else if (DAT_TerrainDefinedData.TowerTileOffsetsBySize[buildingSize][2] == index) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else if (DAT_TerrainDefinedData.TowerTileOffsetsBySize[buildingSize][3] == index) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else {
                this->LogicLayer[tile] |= L_KEEP_NON_MANOR_HOUSE;
            }
            this->BuildingLayer[tile] = buildingID;
            index++;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
    }

}
}
