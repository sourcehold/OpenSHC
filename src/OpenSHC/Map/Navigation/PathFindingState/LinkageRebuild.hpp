/**
  HAND WRITTEN - not generated. Not in the original: only for builds with OPENSHC_PERFORMANCE.

  path: 'OpenSHC/Map/Navigation/PathFindingState/LinkageRebuild.hpp'

  When traceAndCommitPathPlan cannot follow a path back, it rebuilds the PathLinkageLayer of the whole map in that
  tick. The original computes all 80,400 tiles, and then again each tile of a building with its eight neighbours.

  computePathLinkageAtTile depends only on the logic, height, building and damage of the nine tiles around, and on
  the types of the buildings there. So the values of the last rebuild are kept together with this input, and only
  tiles whose input has changed are computed. The layers end up the same as in the original.

  include in: traceAndCommitPathPlan.cpp
*/

#pragma once

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {
        namespace LinkageRebuild {

            static int const BUILDING_COUNT = 2000;
            // Near the ends of a map row directionTranslationMatrix leads to tiles that do not lead back. These tiles
            // are always computed.
            static int const ROW_END_TILES = 4;

            struct LastRebuild {
                bool exists;
                int logic[MC_MAP_TILES_COUNT];
                short building[MC_MAP_TILES_COUNT];
                byte height[MC_MAP_TILES_COUNT];
                char damage[MC_MAP_TILES_COUNT];
                uchar linkage[MC_MAP_TILES_COUNT];
                short buildingType[BUILDING_COUNT];
            };
            static LastRebuild last;

            static bool isBuildingTypeChanged(int buildingID)
            {
                return last.buildingType[buildingID] != DAT_BuildingsState.buildings[buildingID].buildingType;
            }

            static bool isInputChanged(int tile)
            {
                return last.logic[tile] != DAT_TileMapState.LogicLayer[tile]
                    || last.height[tile] != DAT_TileMapState.HeightLayer[tile]
                    || last.damage[tile] != DAT_TileMapState.DamageLayer[tile]
                    || last.building[tile] != DAT_TileMapState.BuildingLayer[tile]
                    || (last.building[tile] != 0 && isBuildingTypeChanged(last.building[tile]));
            }

            static void computeTile(int tile)
            {
                DAT_PathFindingState.computePathLinkageAtTile(
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile], tile);
            }

            static void computeChangedTiles()
            {
                static bool isOutdated[MC_MAP_TILES_COUNT];
                memset(isOutdated, 0, sizeof(isOutdated));
                for (int tile = 0; tile < MC_MAP_TILES_COUNT; tile++) {
                    if (!isInputChanged(tile)) {
                        continue;
                    }
                    isOutdated[tile] = true;
                    int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                    for (int direction = 0; direction < Enums::PFC_DIRECTIONS; direction++) {
                        int const neighbour = tile + DAT_TileMapState.directionTranslationMatrix[y][direction];
                        if (0 <= neighbour && neighbour < MC_MAP_TILES_COUNT) {
                            isOutdated[neighbour] = true;
                        }
                    }
                }
                memcpy(DAT_TileMapState.PathLinkageLayer, last.linkage, sizeof(last.linkage));
                for (int y = 0; y < MC_MAP_XY_LIMIT; y++) {
                    int const rowStart = DAT_ViewportRenderState.translationMatrix[y].firstTileOfRow;
                    int const rowEnd = DAT_ViewportRenderState.translationMatrix[y + 1].firstTileOfRow;
                    for (int tile = rowStart; tile < rowEnd; tile++) {
                        if (isOutdated[tile] || tile < rowStart + ROW_END_TILES || rowEnd - ROW_END_TILES <= tile) {
                            computeTile(tile);
                        }
                    }
                }
            }

            // In place of updatePathLinkageLayerForEachBuildingAtEachTile.
            static void relinkAllTiles()
            {
                if (last.exists) {
                    computeChangedTiles();
                } else {
                    DAT_PathFindingState.updatePathLinkageLayerForEachBuildingAtEachTile();
                    last.exists = true;
                }
                memcpy(last.logic, DAT_TileMapState.LogicLayer, sizeof(last.logic));
                memcpy(last.building, DAT_TileMapState.BuildingLayer, sizeof(last.building));
                memcpy(last.height, DAT_TileMapState.HeightLayer, sizeof(last.height));
                memcpy(last.damage, DAT_TileMapState.DamageLayer, sizeof(last.damage));
                memcpy(last.linkage, DAT_TileMapState.PathLinkageLayer, sizeof(last.linkage));
                for (int buildingID = 0; buildingID < BUILDING_COUNT; buildingID++) {
                    last.buildingType[buildingID] = DAT_BuildingsState.buildings[buildingID].buildingType;
                }
            }

            static bool isGatehouseOrKeep(int buildingID)
            {
                int const type = DAT_BuildingsState.buildings[buildingID].buildingType;
                return DAT_BuildingDefinedData.BuildingIsGateHouseArray[type] != 0
                    || DAT_BuildingDefinedData.BuildingIsKeepArray[type] != 0;
            }

            // The tile the original looks at for this part of the building.
            static int getTileOfBuilding(int buildingID, int part)
            {
                DAT_TileMapState.getBuildingSizeIndexMappingData(
                    part, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
                return DAT_ViewportRenderState
                           .translationMatrix[DAT_BuildingsState.buildings[buildingID].y + DAT_TileMapState.buildingY]
                           .addXgetTile
                    + DAT_BuildingsState.buildings[buildingID].x + DAT_TileMapState.buildingX;
            }

            static bool isOnMoat(int buildingID)
            {
                int part = 0;
                do {
                    if ((DAT_TileMapState.LogicLayer[getTileOfBuilding(buildingID, part)]
                            & LogicHelpers::L_MOAT_DUG_OR_PLANNED)
                        != 0) {
                        return true;
                    }
                    part++;
                } while (part < DAT_TileMapState.constructionTileCount);
                return false;
            }

            // updatePathLinkagesForBuilding with the values that relinkAllTiles has just computed
            static void relinkBuilding(int buildingID)
            {
                int part = 0;
                do {
                    int const tile = getTileOfBuilding(buildingID, part);
                    int const y = DAT_BuildingsState.buildings[buildingID].y + DAT_TileMapState.buildingY;
                    DAT_TileMapState.PathLinkageLayer[tile] = last.linkage[tile];
                    for (int direction = 0; direction < Enums::PFC_DIRECTIONS; direction++) {
                        int const neighbour = tile + DAT_TileMapState.directionTranslationMatrix[y][direction];
                        DAT_TileMapState.PathLinkageLayer[neighbour] = last.linkage[neighbour];
                        int const neighbourBuilding = DAT_TileMapState.BuildingLayer[neighbour];
                        if (neighbourBuilding != 0 && isGatehouseOrKeep(neighbourBuilding)) {
                            DAT_BuildingsState.gatePathLinkageUpdatePending = 1;
                        }
                    }
                    part++;
                } while (part < DAT_TileMapState.constructionTileCount);

                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case Buildings::BT_GATEHOUSELARGE:
                case Buildings::BT_GATEHOUSESMALL:
                case Buildings::BT_WOODGATE1:
                    DAT_PathFindingState.updateGatePassagePathLinkage(buildingID);
                    break;
                case Buildings::BT_STONEKEEP:
                case Buildings::BT_STRONGHOLD:
                case Buildings::BT_KEEPFOUR:
                case Buildings::BT_KEEPFIVE:
                    DAT_PathFindingState.linkKeepEntrancePathLinkage(buildingID);
                    break;
                case Buildings::BT_SIEGETOWER_PLACED:
                    DAT_PathFindingState.linkPlacedSiegeTowerPathLinkage(buildingID);
                    break;
                }
            }

            // In place of updatePathLinkageLayerForAllBuildings. Call relinkAllTiles before it.
            static void relinkAllBuildings()
            {
                // The original clears moat under buildings, which changes the input. That should not happen in
                // practice; if it does, the rest is left to the original.
                bool isInputCurrent = true;
                for (int buildingID = 1; buildingID < BUILDING_COUNT; buildingID++) {
                    if (DAT_BuildingsState.buildings[buildingID].logicalState == 0) {
                        continue;
                    }
                    if (isInputCurrent && isOnMoat(buildingID)) {
                        isInputCurrent = false;
                    }
                    if (isInputCurrent) {
                        relinkBuilding(buildingID);
                    } else {
                        DAT_TileMapState.updatePathLinkagesForBuilding(buildingID);
                    }
                }
            }

        }
    }
}
}
