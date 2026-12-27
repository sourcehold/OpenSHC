#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041ADF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041ADE0
        BuildingEntranceSearchResult BuildingsState::determineBuildingEntranceFromKeepArea(
            int buildingID, int workerIndexPlus1, BOOLEnum flag)
        {
            // Finds an entrance tile of the building that can be reached from the campground of the owner.
            // flag enlarges the area around the building by one tile, workerIndexPlus1 - 1 matching tiles are skipped.
            // BESR_UNREACHABLE is an entrance that cannot be reached from the campground (e.g. behind a locked gate).

            // Tiles that cannot hold an entrance
            enum {
                BLOCKING_LOGIC = LogicHelpers::L_SEA | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING
                    | LogicHelpers::L_TREE | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON
                    | LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_MOAT
            };
            int const playerID = this->buildings[buildingID].owner;
            int found = 0;
            int const areaFrom = DAT_TileMapState.PathConnectionLayer[DAT_GameState.playerDataArray[playerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .tileEntry];
            // Only the first search allows the larger height difference for quarries
            int heightStep = 16;
            if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_QUARRY) {
                heightStep = 32;
            }
            int const size = this->buildings[buildingID].widthOrHeight + flag * 2;
            int tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[size];
            int index;
            if (tileCount > 0) {
                index = this->buildings[buildingID].entranceAttemptTileIndex % tileCount;
                this->buildings[buildingID].entranceAttemptTileIndex = index;
            } else {
                index = 0;
            }
            this->buildings[buildingID].buildingEntryX = 0;
            this->buildings[buildingID].buildingEntryY = 0;
            int const height = this->buildings[buildingID].terrainHeight;

            // Tiles next to the building.
            int tries;
            for (tries = 0; tries < tileCount; ++tries) {
                this->setupBuildingEntrancesOffset(size, 1, index, 0);
                int const tile = DAT_ViewportRenderState
                                     .translationMatrix[this->buildings[buildingID].y - flag + this->DAT_TempYOffset]
                                     .addXgetTile
                    + this->buildings[buildingID].x - flag + this->DAT_TempXOffset;
                int tileHeight = DAT_TileMapState.HeightLayer[tile];
                if (DAT_TileMapState.BuildingLayer[tile] != 0) {
                    tileHeight
                        += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[tile]);
                }
                if ((DAT_TileMapState.LogicLayer[tile] & BLOCKING_LOGIC) == 0 && height <= tileHeight + heightStep
                    && height >= tileHeight - heightStep
                    && (areaFrom == 0 || DAT_TileMapState.PathConnectionLayer[tile] == areaFrom
                        || DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                               playerID, areaFrom, DAT_TileMapState.PathConnectionLayer[tile], 0)
                            != 0
                        || DAT_BuildingDefinedData
                            .BuildingExemptFromReachabilityCheck[this->buildings[buildingID].buildingType])
                    && ++found >= workerIndexPlus1) {
                    this->buildings[buildingID].buildingEntryX
                        = this->buildings[buildingID].x - flag + this->DAT_TempXOffset;
                    this->buildings[buildingID].buildingEntryY
                        = this->buildings[buildingID].y - flag + this->DAT_TempYOffset;
                    return OpenSHC::Map::Buildings::Enums::BESR_FOUND;
                }
                ++index;
                if (index >= tileCount) {
                    index = 0;
                }
            }

            // Tiles one step further away
            tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCountForOneLarger[size];
            for (tries = 0; tries < tileCount; ++tries) {
                this->computePerimeterTileOffset(size, 1, index, 0);
                int const tile = DAT_ViewportRenderState
                                     .translationMatrix[this->buildings[buildingID].y - flag + this->DAT_TempYOffset]
                                     .addXgetTile
                    + this->buildings[buildingID].x - flag + this->DAT_TempXOffset;
                int tileHeight = DAT_TileMapState.HeightLayer[tile];
                if (DAT_TileMapState.BuildingLayer[tile] != 0) {
                    tileHeight
                        += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[tile]);
                }
                if ((DAT_TileMapState.LogicLayer[tile] & BLOCKING_LOGIC) == 0 && height <= tileHeight + 16
                    && height >= tileHeight - 16
                    && (areaFrom == 0 || DAT_TileMapState.PathConnectionLayer[tile] == areaFrom
                        || DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                               playerID, areaFrom, DAT_TileMapState.PathConnectionLayer[tile], 0)
                            != 0
                        || DAT_BuildingDefinedData
                            .BuildingExemptFromReachabilityCheck[this->buildings[buildingID].buildingType])
                    && ++found >= workerIndexPlus1) {
                    this->buildings[buildingID].buildingEntryX
                        = this->buildings[buildingID].x - flag + this->DAT_TempXOffset;
                    this->buildings[buildingID].buildingEntryY
                        = this->buildings[buildingID].y - flag + this->DAT_TempYOffset;
                    return OpenSHC::Map::Buildings::Enums::BESR_FOUND;
                }
                ++index;
                if (index >= tileCount) {
                    index = 0;
                }
            }

            // Accept any walkable tile next to the building
            tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[size];
            if (tileCount > 0) {
                index = this->buildings[buildingID].entranceAttemptTileIndex % tileCount;
                this->buildings[buildingID].entranceAttemptTileIndex = index;
            } else {
                index = 0;
            }
            for (tries = 0; tries < tileCount; ++tries) {
                this->setupBuildingEntrancesOffset(size, 1, index, 0);
                int const tile = DAT_ViewportRenderState
                                     .translationMatrix[this->buildings[buildingID].y - flag + this->DAT_TempYOffset]
                                     .addXgetTile
                    + this->buildings[buildingID].x - flag + this->DAT_TempXOffset;
                int tileHeight = DAT_TileMapState.HeightLayer[tile];
                if (DAT_TileMapState.BuildingLayer[tile] != 0) {
                    tileHeight
                        += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[tile]);
                }
                if ((DAT_TileMapState.LogicLayer[tile] & BLOCKING_LOGIC) == 0 && height <= tileHeight + 16
                    && height >= tileHeight - 16 && DAT_TileMapState.PathConnectionLayer[tile] != 0
                    && ++found >= workerIndexPlus1) {
                    this->buildings[buildingID].buildingEntryX
                        = this->buildings[buildingID].x - flag + this->DAT_TempXOffset;
                    this->buildings[buildingID].buildingEntryY
                        = this->buildings[buildingID].y - flag + this->DAT_TempYOffset;
                    return OpenSHC::Map::Buildings::Enums::BESR_UNREACHABLE;
                }
                ++index;
                if (index >= tileCount) {
                    index = 0;
                }
            }
            return OpenSHC::Map::Buildings::Enums::BESR_NOT_FOUND;
        }

    }
}
}
