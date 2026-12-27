#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::MO_NONE;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00507A20
    // FUNCTION: STRONGHOLDCRUSADER 0x005076A0
    void TileMapState::placeBarracks(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int orientation, int averageHeight)
    {
        uint const baseX = x;
        uint const baseY = y;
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

        x += DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][0].x;
        y += DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][0].y;
        placedID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_PARADEGROUND3, 5, playerID, 15);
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
            if (this->buildingX == 2 && this->buildingY == 2) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            this->BuildingLayer[tile] = placedID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            campIndex++;
        } while (campIndex < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_PathFindingState.updateWalkAndPathLayer(8, x, y);

        x = DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][1].x + baseX;
        y = DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][1].y + baseY;
        placedID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_PARADEGROUND4, 5, playerID, 15);
        buildingID = placedID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        DAT_BuildingsState.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        campIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(campIndex, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->resetTileAndClearMoat(tile);
            this->HeightLayer[tile] = averageHeight;
            if (this->buildingX == 2 && this->buildingY == 2) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            this->BuildingLayer[tile] = placedID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            campIndex++;
        } while (campIndex < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_PathFindingState.updateWalkAndPathLayer(8, x, y);

        x = DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][2].x + baseX;
        y = DAT_TerrainDefinedData.BuildingPartsOffsets[partIndex][2].y + baseY;
        placedID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_PARADEGROUND2, 5, playerID, 15);
        buildingID = placedID;
        DAT_BuildingsState.buildings[buildingID].uidWhenPlaced = uniqueID;
        DAT_BuildingsState.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        campIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(campIndex, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->resetTileAndClearMoat(tile);
            this->HeightLayer[tile] = averageHeight;
            if (this->buildingX == 2 && this->buildingY == 2) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            this->BuildingLayer[tile] = placedID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            campIndex++;
        } while (campIndex < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_PathFindingState.updateWalkAndPathLayer(8, x, y);

        if (buildingType == OpenSHC::Map::Buildings::BT_MERCENARYPOST) {
            DAT_BuildingsState.setupMercenaryPostCampgroundPositions(playerID);
        } else {
            DAT_BuildingsState.setupBarracksCampgroundPositions(playerID);
        }

        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
            && DAT_BuildingsState.buildings[buildingID].buildingTypeBasedEmployeeCount
                > DAT_GameState.playerDataArray[playerID].availablePeasantsAtFire
            && (DAT_GameState.playerDataArray[playerID].populationCap
                    <= DAT_GameState.playerDataArray[playerID].currentPopulation
                || DAT_GameState.playerDataArray[playerID].popularity < PSWN_MIN_POPULARITY)) {
            DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                1, OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK, 1, 0, 100, 6000);
        }
    }

}
}
