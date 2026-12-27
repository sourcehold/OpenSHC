#include "../AIVState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    using namespace Map::LogicHelpers;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F1210
    // FUNCTION: STRONGHOLDCRUSADER 0x004F0E80
    void AIVState::recomputeHeatmaps(int initialize)
    {
        if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
            return;
        }

        if (initialize) {
            // full reset
            this->clearTheHeatmaps();
            for (int y = 0; y < countof(this->heatMaps[0]); ++y) {
                for (int x = 0; x < countof(this->heatMaps); ++x) {
                    this->heatMaps[x][y].lowestTerrainHeight = 250;
                    this->heatMaps[x][y].isOutsideMap = 1;
                }
            }
            this->mapExtraInfo.largestSeparateArea = this->computeLargestSeparateArea();
        } else {
            for (int y = 0; y < countof(this->heatMaps[0]); ++y) {
                for (int x = 0; x < countof(this->heatMaps); ++x) {
                    this->heatMaps[x][y].treeCount = 0;
                    this->heatMaps[x][y].impassableCount = 0;
                    this->heatMaps[x][y].structureCount = 0;
                    this->heatMaps[x][y].tileOwnership = 0;
                    if (this->heatMaps[x][y].woodRelatedCountdownTo0 > 0) {
                        --this->heatMaps[x][y].woodRelatedCountdownTo0;
                    }
                    if (this->heatMaps[x][y].destructionBasedPlacementCooldown > 0) {
                        --this->heatMaps[x][y].destructionBasedPlacementCooldown;
                    }
                }
            }
        }

        this->mapExtraInfo.totalWoodAvailable = 0;
        if (this->mapExtraInfo.largestSeparateArea <= 0) {
            return;
        }

        if (initialize) {
            for (int tile = 0; tile < Map::MC_MAP_TILES_COUNT; ++tile) {
                // the tile coordinates are reduced to heat map cells in place; separate locals reorder the code
                int gridY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int gridX = tile - DAT_ViewportRenderState.translationMatrix[gridY].addXgetTile;
                gridY /= 5;
                gridX /= 5;
                if (gridX >= 1 && gridX <= countof(this->heatMaps) - 2 && gridY >= 1
                    && gridY <= countof(this->heatMaps[0]) - 2) {
                    this->heatMaps[gridX][gridY].isOutsideMap = 0;
                }
                if (DAT_TileMapState.PathConnectionLayer[tile] != this->mapExtraInfo.largestSeparateArea) {
                    ++this->heatMaps[gridX][gridY].tilesNotPartOfLargestAreaCount;
                }
                if (DAT_TileMapState.LogicLayer[tile] & (L_SEA | L_BORDER | L_BORDER_EDGE | L_RIVER | L_FORD)) {
                    continue;
                }

                int const height = DAT_TileMapState.DefaultHeightLayer[tile];
                if (height < this->heatMaps[gridX][gridY].lowestTerrainHeight) {
                    this->heatMaps[gridX][gridY].lowestTerrainHeight = height;
                }
                if (height > this->heatMaps[gridX][gridY].highestTerrainHeight) {
                    this->heatMaps[gridX][gridY].highestTerrainHeight = height;
                }
                if (this->heatMaps[gridX][gridY].highestTerrainHeight
                    > this->heatMaps[gridX][gridY].lowestTerrainHeight + AIVHM_UNEVEN_HEIGHT_DIFFERENCE) {
                    this->heatMaps[gridX][gridY].terrainDiffHigherThan12 = 1;
                }

                int const logic = DAT_TileMapState.LogicLayer[tile];
                if (logic & L_TREE) {
                    int const treeID = DAT_TileMapState.OrganismLayer[tile];
                    // tree types 1 to 4 give wood
                    if (treeID != 0
                        && (DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_OLIVE
                            || DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_DATE
                            || DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_COCONUT
                            || DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_CHERRY)
                        && DAT_LandscapeState.trees[treeID].stage < 4 && DAT_LandscapeState.trees[treeID].state == 2
                        && DAT_LandscapeState.isTreeAdult(treeID, DAT_LandscapeState.trees[treeID].uid)) {
                        this->heatMaps[gridX][gridY].treeCount += AIVHM_WOOD_PER_TREE;
                        this->mapExtraInfo.totalWoodAvailable += AIVHM_WOOD_PER_TREE;
                    }
                    continue;
                }
                if (logic & L_BOULDERS) {
                    ++this->heatMaps[gridX][gridY].bouldersCount;
                } else if (logic & L_IRON) {
                    ++this->heatMaps[gridX][gridY].ironCount;
                } else if (logic & L_OIL) {
                    ++this->heatMaps[gridX][gridY].oilCount;
                } else if (logic & L_MARSH) {
                    ++this->heatMaps[gridX][gridY].marshCount;
                } else if (logic & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) {
                    ++this->heatMaps[gridX][gridY].structureCount;
                } else if (logic & L_WALL_OR_GATEHOUSE) {
                    ++this->heatMaps[gridX][gridY].structureCount;
                } else if (logic & L_ROCKY) {
                    ++this->heatMaps[gridX][gridY].impassableCount;
                }
                if (!(DAT_TileMapState.LogicLayer[tile] & L_RIVER)) {
                    // separate flag tests rather than one mask: a written mask is what MSVC keeps in a register
                    if ((DAT_TileMapState.Logic2Layer[tile] & L2_SCRUB)
                        || (DAT_TileMapState.Logic2Layer[tile] & L2_OASIS_GRASS)
                        || (DAT_TileMapState.Logic2Layer[tile] & L2_THICK_SCRUB)) {
                        ++this->heatMaps[gridX][gridY].oasisScrubCount;
                    }
                    if ((DAT_TileMapState.Logic2Layer[tile] & L2_OASIS_GRASS)
                        || (DAT_TileMapState.Logic2Layer[tile] & L2_THICK_SCRUB)) {
                        ++this->heatMaps[gridX][gridY].oasisThickScrubCount;
                    }
                }
            }
            return;
        }

        // only update what can change during the game
        for (int tile = 0; tile < Map::MC_MAP_TILES_COUNT; ++tile) {
            if (!(DAT_TileMapState.LogicLayer[tile]
                    & (L_ROCKY | L_WALL_OR_GATEHOUSE | L_BUILDING | L_TREE | L_KEEP_NON_MANOR_HOUSE))) {
                continue;
            }
            if (DAT_TileMapState.LogicLayer[tile] & L_ROCKY) {
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const gridX = (tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile) / 5;
                int const gridY = y / 5;
                ++this->heatMaps[gridX][gridY].impassableCount;
            }
            if (DAT_TileMapState.LogicLayer[tile] & L_TREE) {
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const gridX = (tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile) / 5;
                int const gridY = y / 5;
                int const treeID = DAT_TileMapState.OrganismLayer[tile];
                // tree types 1 to 4 give wood
                if (treeID != 0
                    && (DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_OLIVE
                        || DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_DATE
                        || DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_COCONUT
                        || DAT_LandscapeState.trees[treeID].treeType == Map::Trees::TT_TREE_CHERRY)
                    && DAT_LandscapeState.trees[treeID].stage < 4 && DAT_LandscapeState.trees[treeID].state == 2
                    && DAT_LandscapeState.isTreeAdult(treeID, DAT_LandscapeState.trees[treeID].uid)) {
                    this->heatMaps[gridX][gridY].treeCount += AIVHM_WOOD_PER_TREE;
                    this->mapExtraInfo.totalWoodAvailable += AIVHM_WOOD_PER_TREE;
                }
            } else if (DAT_TileMapState.BuildingLayer[tile] != 0) {
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const gridX = (tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile) / 5;
                int const gridY = y / 5;
                ++this->heatMaps[gridX][gridY].structureCount;
                this->heatMaps[gridX][gridY].tileOwnership
                    = DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[tile]].owner;
            } else if (DAT_TileMapState.LogicLayer[tile] & L_WALL_OR_GATEHOUSE) {
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const gridX = (tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile) / 5;
                int const gridY = y / 5;
                ++this->heatMaps[gridX][gridY].structureCount;
                this->heatMaps[gridX][gridY].tileOwnership = (DAT_TileMapState.WallOwnerLayer[tile] & 7) + 1;
            }
        }
    }

}
}
