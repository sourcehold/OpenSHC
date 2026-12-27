#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::MO_NONE;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005083B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00508030
    void TileMapState::placeOilsmelter(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int orientation, int averageHeight)
    {
        int const uniqueID = DAT_GameCore.uniqueGameObjectTracker;
        int index = 0;
        int partIndex;
        if (orientation == MO_NONE) {
            partIndex = 0;
        } else {
            partIndex = orientation / 2;
        }
        short tileBuildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, 15);
        int buildingID = tileBuildingID;
        this->placedBuildingID = buildingID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = tileBuildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            index++;
        } while (index < this->constructionTileCount);
        int const smelterID = buildingID;
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);

        x += DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[partIndex].x;
        y += DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[partIndex].y;
        tileBuildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_CAMPFIRE, 4, playerID, 15);
        buildingID = tileBuildingID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        DAT_BuildingsState.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        DAT_BuildingsState.buildings[smelterID].quarryStockpileID = tileBuildingID;
        // Match-driven: the two tests keep smelterID alive behind its last real use, so the row offset of the
        // store above is computed in a copy (mov edx, edi; imul edx) as in the original. The three identical
        // arms and both tests are removed by the late flow passes.
        int campIndex;
        if (smelterID == 1234567) {
            campIndex = 0;
        } else if (smelterID == 7654321) {
            campIndex = 0;
        } else {
            campIndex = 0;
        }
        do {
            this->getBuildingSizeIndexMappingData(campIndex, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->resetTileAndClearMoat(tile);
            this->HeightLayer[tile] = averageHeight;
            this->BuildingLayer[tile] = tileBuildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            campIndex++;
        } while (campIndex < this->constructionTileCount);
        DAT_BuildingsState.setTileRefsForOilSmelter(buildingID);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_PathFindingState.updateWalkAndPathLayer(8, x, y);
    }

}
}
