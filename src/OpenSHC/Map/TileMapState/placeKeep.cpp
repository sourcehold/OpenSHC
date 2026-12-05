#include "../TileMapState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/PlayerDataBuildingCategoryEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::MO_NONE;
    using OpenSHC::Map::Enums::MO_NORTH;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::MD_BUILDING_MAIN_TILE;

    using OpenSHC::Game::Player::PlayerDataBuildingCategoryEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x005146D0
    void TileMapState::placeKeep(
        int playerID, uint x, uint y, BuildingType buildingType, uint buildingSize, int orientation, int averageHeight)
    {
        if (this->clearKeepFootprintOnPlace != 0) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::demolishBuildingsInKeepsConstructionFootprint, this)(
                playerID, x, y, buildingType, buildingSize, orientation, averageHeight);
            this->clearKeepFootprintOnPlace = 0;
        }

        int keepKind = 0;
        int index = 0;
        int const uid = DAT_GameCore::instance.uniqueGameObjectTracker;
        int const keepOrientation = orientation;
        int const grassy = this->Logic2Layer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x]
            & (OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS | OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB);
        short const keepType = buildingType;
        uint const baseX = x;
        uint const baseY = y;
        int buildingID = MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingData,
            DAT_BuildingsState::ptr)(playerID, x, y, averageHeight, (BuildingType)keepType, buildingSize, playerID, 15);
        this->placedBuildingID = buildingID;
        DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced = uid;
        DAT_BuildingsState::instance.buildings[buildingID].orientation = orientation;
        MACRO_CALL_MEMBER(
            OpenSHC::Game::GameStateStructures_Func::computeBuildingCategoryEntryPointAndDestroyEarlierBuilding,
            DAT_GameState::ptr)(buildingID, playerID, OpenSHC::Game::Player::PDBCE_KEEP);
        if (orientation == MO_NONE) {
            orientation = MO_NORTH;
        }

        int tile;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                index, buildingSize);
            tile = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if (index < countof(DAT_BuildingsState::instance.buildings[buildingID].tileRefs)) {
                DAT_BuildingsState::instance.buildings[buildingID].tileRefs[index] = tile;
            }
            this->HeightLayer[tile] = averageHeight;
            if (keepType == OpenSHC::Map::Buildings::BT_MANORHOUSE) {
                this->LogicLayer[tile] |= L_BUILDING;
            } else {
                this->LogicLayer[tile] |= L_KEEP_NON_MANOR_HOUSE;
            }
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = (uchar)keepType;
            if (grassy != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::setTerrain, this)(playerID, tile,
                    this->buildingY + y, 3, OpenSHC::Map::LogicHelpers::L_NONE,
                    OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB);
            } else {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::setTerrain, this)(playerID, tile,
                    this->buildingY + y, 6, OpenSHC::Map::LogicHelpers::L_NONE,
                    OpenSHC::Map::LogicHelpers::L2_EARTH_AND_STONES);
            }
            this->ChangedLayer[tile] = 2;
            index++;
        } while (index < this->constructionTileCount);
        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::setMiscDisplayLayer, this)(buildingID);
        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::updatePathLinkagesForBuilding, this)(buildingID);
        if (keepType == OpenSHC::Map::Buildings::BT_MANORHOUSE || keepType == OpenSHC::Map::Buildings::BT_STONEKEEP) {
            keepKind = 2;
        }
        tile = DAT_ViewportRenderState::instance
                   .translationMatrix[DAT_TerrainDefinedData::instance
                                          .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE]
                                                          [orientation / 2][0]
                                          .y
                       + y]
                   .addXgetTile
            + DAT_TerrainDefinedData::instance
                  .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][0]
                  .x
            + x;
        buildingID = MACRO_CALL_MEMBER(
            OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingData, DAT_BuildingsState::ptr)(playerID,
            DAT_TerrainDefinedData::instance
                    .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][0]
                    .x
                + x,
            DAT_TerrainDefinedData::instance
                    .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][0]
                    .y
                + y,
            averageHeight, OpenSHC::Map::Buildings::BT_KEEPDOOR_LEFT, 1, playerID, 15);
        DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced = uid;
        DAT_BuildingsState::instance.buildings[buildingID].unknownManorHouseOrStoneKeepRelated = keepKind;
        DAT_BuildingsState::instance.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        DAT_BuildingsState::instance.buildings[buildingID].orientation = keepOrientation;
        this->LogicLayer[tile] |= L_BUILDING;
        this->BuildingLayer[tile] = buildingID;
        this->ChangedLayer[tile] = 2;
        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updatePathLinkagesInAllEightDirections,
            DAT_PathFindingState::ptr)(DAT_BuildingsState::instance.buildings[buildingID].y, tile);

        tile = DAT_ViewportRenderState::instance
                   .translationMatrix[DAT_TerrainDefinedData::instance
                                          .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE]
                                                          [orientation / 2][1]
                                          .y
                       + y]
                   .addXgetTile
            + DAT_TerrainDefinedData::instance
                  .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][1]
                  .x
            + x;
        buildingID = MACRO_CALL_MEMBER(
            OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingData, DAT_BuildingsState::ptr)(playerID,
            DAT_TerrainDefinedData::instance
                    .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][1]
                    .x
                + x,
            DAT_TerrainDefinedData::instance
                    .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][1]
                    .y
                + y,
            averageHeight, OpenSHC::Map::Buildings::BT_KEEPDOOR, 1, playerID, 15);
        DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced = uid;
        DAT_BuildingsState::instance.buildings[buildingID].unknownManorHouseOrStoneKeepRelated = keepKind / 2;
        DAT_BuildingsState::instance.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        DAT_BuildingsState::instance.buildings[buildingID].orientation = keepOrientation;
        this->MiscDisplayLayer[tile] |= MD_BUILDING_MAIN_TILE;
        this->BuildingLayer[tile] = buildingID;
        this->ChangedLayer[tile] = 2;
        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updatePathLinkagesInAllEightDirections,
            DAT_PathFindingState::ptr)(DAT_BuildingsState::instance.buildings[buildingID].y, tile);

        tile = DAT_ViewportRenderState::instance
                   .translationMatrix[DAT_TerrainDefinedData::instance
                                          .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE]
                                                          [orientation / 2][2]
                                          .y
                       + y]
                   .addXgetTile
            + DAT_TerrainDefinedData::instance
                  .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][2]
                  .x
            + x;
        buildingID = MACRO_CALL_MEMBER(
            OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingData, DAT_BuildingsState::ptr)(playerID,
            DAT_TerrainDefinedData::instance
                    .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][2]
                    .x
                + x,
            DAT_TerrainDefinedData::instance
                    .keepDoorOffsets[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2][2]
                    .y
                + y,
            averageHeight, OpenSHC::Map::Buildings::BT_KEEPDOOR_RIGHT, 1, playerID, 15);
        DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced = uid;
        DAT_BuildingsState::instance.buildings[buildingID].unknownManorHouseOrStoneKeepRelated = keepKind;
        DAT_BuildingsState::instance.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        DAT_BuildingsState::instance.buildings[buildingID].orientation = keepOrientation;
        this->LogicLayer[tile] |= L_BUILDING;
        this->BuildingLayer[tile] = buildingID;
        this->ChangedLayer[tile] = 2;
        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updatePathLinkagesInAllEightDirections,
            DAT_PathFindingState::ptr)(DAT_BuildingsState::instance.buildings[buildingID].y, tile);

        y += DAT_TerrainDefinedData::instance
                 .keepOutbuildingOffsets_0x384[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2]
                 .yOffset;
        x += DAT_TerrainDefinedData::instance
                 .keepOutbuildingOffsets_0x384[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2]
                 .xOffset;
        buildingID = MACRO_CALL_MEMBER(
            OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingData, DAT_BuildingsState::ptr)(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_CAMPGROUND, 7, playerID, 15);
        DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced = uid;
        DAT_BuildingsState::instance.buildings[buildingID].quarryStockpileID = this->placedBuildingID;
        DAT_BuildingsState::instance.buildings[buildingID].orientation = keepOrientation;
        MACRO_CALL_MEMBER(
            OpenSHC::Game::GameStateStructures_Func::computeBuildingCategoryEntryPointAndDestroyEarlierBuilding,
            DAT_GameState::ptr)(buildingID, playerID, OpenSHC::Game::Player::PDBCE_CAMPGROUND);

        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, 7);
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::resetTileAndClearMoat, this)(
                DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX
                + x);
            index++;
        } while (index < this->constructionTileCount);

        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(
                index, DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight);
            tile = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if (index < countof(DAT_TerrainDefinedData::instance.field_0x444)) {
                DAT_BuildingsState::instance.buildings[buildingID].tileRefs[index]
                    = DAT_ViewportRenderState::instance
                          .translationMatrix[DAT_BuildingsState::instance.buildings[buildingID].y
                              + DAT_TerrainDefinedData::instance.field_0x444[index].y]
                          .addXgetTile
                    + DAT_BuildingsState::instance.buildings[buildingID].x
                    + DAT_TerrainDefinedData::instance.field_0x444[index].x;
            }
            this->HeightLayer[tile] = averageHeight;
            if (this->buildingX == 3 && this->buildingY == 3) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            if (this->buildingX == 3 && this->buildingY == 2) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            if (this->buildingX == 3 && this->buildingY == 4) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            if (this->buildingX == 2 && this->buildingY == 3) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            if (this->buildingX == 4 && this->buildingY == 3) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            this->BuildingLayer[tile] = buildingID;
            this->ChangedLayer[tile] = 2;
            if (grassy != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::setTerrain, this)(playerID, tile,
                    this->buildingY + y, 3, OpenSHC::Map::LogicHelpers::L_NONE,
                    OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB);
            } else {
                MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::setTerrain, this)(playerID, tile,
                    this->buildingY + y, 6, OpenSHC::Map::LogicHelpers::L_NONE,
                    OpenSHC::Map::LogicHelpers::L2_EARTH_AND_STONES);
            }
            index++;
        } while (index < this->constructionTileCount);
        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::setMiscDisplayLayer, this)(buildingID);
        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::updatePathLinkagesForBuilding, this)(buildingID);
        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
            DAT_PathFindingState::ptr)(10, x, y);

        x = DAT_TerrainDefinedData::instance
                .keepOutbuildingOffsets_0x3e4[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2]
                .xOffset
            + baseX;
        y = DAT_TerrainDefinedData::instance
                .keepOutbuildingOffsets_0x3e4[keepType - OpenSHC::Map::Buildings::BT_MANORHOUSE][orientation / 2]
                .yOffset
            + baseY;
        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, 5);
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::resetTileAndClearMoat, this)(
                DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX
                + x);
            index++;
        } while (index < this->constructionTileCount);
        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::placeStockpile, this)(
            playerID, x, y, OpenSHC::Map::Buildings::BT_STOCKPILE, 5, 15, averageHeight);
    }

}
}
