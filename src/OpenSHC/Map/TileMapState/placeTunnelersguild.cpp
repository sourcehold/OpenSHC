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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00508180
    // FUNCTION: STRONGHOLDCRUSADER 0x00507E00
    void TileMapState::placeTunnelersguild(int playerID, uint x, uint y, BuildingTypeShort buildingType,
        uint buildingSize, int orientation, int averageHeight)
    {
        int const uniqueID = DAT_GameCore.uniqueGameObjectTracker;
        int index = 0;
        int partIndex;
        if (orientation == MO_NONE) {
            partIndex = 0;
        } else {
            partIndex = orientation / 2;
        }
        short placedID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, 15);
        int buildingID = placedID;
        this->placedBuildingID = buildingID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = placedID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            index++;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);

        x += DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][1].x;
        y += DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][1].y;
        placedID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_PARADEGROUND5, 5, playerID, 15);
        buildingID = placedID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        DAT_BuildingsState.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        int campIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(campIndex, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->resetTileAndClearMoat(tile);
            this->HeightLayer[tile] = averageHeight;
            this->BuildingLayer[tile] = placedID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            campIndex++;
        } while (campIndex < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_PathFindingState.updateWalkAndPathLayer(8, x, y);
        DAT_BuildingsState.setupTunnelersGuildCampgroundPositions(playerID);
    }

}
}
