#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using namespace OpenSHC::Map::LogicHelpers;
        using OpenSHC::Map::Navigation::Enums::PFC_SEARCH_GENERATION_LIMIT;

        /*
          Breadth-first search from (x, y) up to maxDistance for the best tile to attack: an enemy building or wall
          of targetPlayerID whose zone distance is below maxZoneDistance. Buildings with L_BUILDING score higher than
          keeps; walls score by their height above the default terrain. Neighbours are taken along an arc around
          direction, and a step costs 1 to 3 depending on how much higher it is, compared to heightMargin. A fire
          ballista (isFireBallista) ignores walls and only aims at flammable buildings that do not burn yet.
          The best tile is written to ALG_TargetX, ALG_TargetY and ALG_TargetTile.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A6010
        void PathFindingState::findBestAttackTargetTileWithHeightAndOwner(int maxDistance, uint x, uint y,
            int direction, int heightMargin, int attackFacingDirection, int targetPlayerID, int maxZoneDistance,
            BOOLEnum isFireBallista)
        {
            int bestX = -1;
            int bestY = -1;
            uint bestTile = -1;
            this->calculations++;
            int bestScore = 1000000;
            this->ALG_TargetTile = 0;
            this->ALG_TargetY = 0;
            this->ALG_TargetX = 0;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return;
            }
            this->searchGeneration++;
            if (this->searchGeneration > PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.yQueue[0] = (short)y;
            this->searchQueue.xQueue[0] = (short)x;
            uint tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            this->searchQueue.tilesQueue[0] = tile;
            DAT_TileMapState::instance.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            int const startHeight = DAT_TileMapState::instance.HeightLayer[tile];
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const tileX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const tileY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                uint const logic = DAT_TileMapState::instance.LogicLayer[tile];
                int zoneDistance = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[targetPlayerID][tile];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > maxDistance) {
                    this->searchQueue.readIndex++;
                    if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.readIndex = 0;
                    }
                    continue;
                }
                if (DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_SOLITARY
                    && attackFacingDirection >= 8) {
                    zoneDistance = 1;
                }
                int buildingID;
                if ((logic & L_STOCKPILEUnk) == 0) {
                    if ((logic & (L_WALL_OR_GATEHOUSE | L_UNKNOWN_WALL_RELATED)) != 0 && zoneDistance != 0
                        && zoneDistance < maxZoneDistance) {
                        // enemy wall: scored by its height above the default terrain
                        if ((DAT_TileMapState::instance.WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 == targetPlayerID
                            && !isFireBallista) {
                            int const heightAboveTerrain = DAT_TileMapState::instance.HeightLayer[tile]
                                - DAT_TileMapState::instance.DefaultHeightLayer[tile];
                            int score;
                            if (this->searchQueue.currentDistance <= 0) {
                                score = 100000;
                            } else if (this->searchQueue.currentDistance <= 15) {
                                score = (20 - this->searchQueue.currentDistance) * 300 + heightAboveTerrain;
                            } else {
                                score = this->searchQueue.currentDistance * 100 + heightAboveTerrain;
                            }
                            // the original writes this test out in both arms (merged after the stack slots are laid
                            // out, which is what orders bestScore's slot)
                            if (score < bestScore
                                && MACRO_CALL(OpenSHC::Map::Navigation_Func::CalcApproxEuclideanDistance)(
                                       x, tileX, y, tileY)
                                    <= maxDistance) {
                                bestScore = score;
                                bestX = tileX;
                                bestY = tileY;
                                bestTile = tile;
                            }
                        }
                    } else if ((logic & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) != 0 && zoneDistance != 0
                        && zoneDistance < maxZoneDistance
                        && (buildingID = DAT_TileMapState::instance.BuildingLayer[tile], buildingID != 0)
                        && DAT_BuildingDefinedData::instance
                            .BuildingTypeHasHealth[DAT_BuildingsState::instance.buildings[buildingID].buildingType]
                        && DAT_BuildingsState::instance.buildings[buildingID].owner == targetPlayerID
                        && (!isFireBallista
                            || (MACRO_CALL_MEMBER(
                                    OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingFlammabilityFactor,
                                    DAT_BuildingsState::ptr)(buildingID)
                                    != 0
                                && DAT_BuildingsState::instance.buildings[buildingID].fireDuration == 0))) {
                        // enemy building: L_BUILDING scores higher than the keep
                        int distanceFactor = 150;
                        if ((logic & L_BUILDING) == 0) {
                            distanceFactor = 75;
                        }
                        int score;
                        if (this->searchQueue.currentDistance <= 0) {
                            score = 100000;
                        } else if (this->searchQueue.currentDistance <= 15) {
                            score = (distanceFactor - 100) * this->searchQueue.currentDistance + 1500;
                        } else {
                            score = this->searchQueue.currentDistance * distanceFactor;
                        }
                        if (score < bestScore
                            && MACRO_CALL(OpenSHC::Map::Navigation_Func::CalcApproxEuclideanDistance)(
                                   x, tileX, y, tileY)
                                <= maxDistance) {
                            bestScore = score;
                            bestX = tileX;
                            bestY = tileY;
                            bestTile = tile;
                        }
                    }
                }
                // expand along the arc: 1 direction on even distances, 3 on odd ones
                // the byte cast is the original's byte read (movzx) of currentDistance
                int arcCount = ((signed char)this->searchQueue.currentDistance & 1) * 2 | 1;
                int* pArcDirection = DAT_ClimbLogicDefinedData::instance.field_0x13c[direction];
                // do-while with the step in the condition: a for-loop tests arcCount once more before the first pass,
                // an index loop or a step at the top of the body changes the loop as well
                do {
                    int const arcDirection = *pArcDirection;
                    int const neighbour
                        = DAT_TileMapState::instance.directionTranslationMatrix[tileY][arcDirection] + tile;
                    uint const neighbourLogic = DAT_TileMapState::instance.LogicLayer[neighbour];
                    if (DAT_TileMapState::instance.WalkLayer[neighbour] != this->searchGeneration
                        && (neighbourLogic & (L_BORDER | L_BORDER_EDGE)) == 0) {
                        int height;
                        if ((neighbourLogic & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE)) != 0) {
                            int const neighbourBuildingID = DAT_TileMapState::instance.BuildingLayer[neighbour];
                            if (neighbourBuildingID == 0
                                || DAT_BuildingsState::instance.buildings[neighbourBuildingID].owner != targetPlayerID)
                                continue;
                            height = MACRO_CALL_MEMBER(
                                OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                                DAT_BuildingsState::ptr)(neighbourBuildingID);
                        } else if ((neighbourLogic & L_WALL_OR_GATEHOUSE) != 0) {
                            if ((DAT_TileMapState::instance.WallOwnerLayer[neighbour] & WO_OWNER_MASK) + 1
                                != targetPlayerID) {
                                continue;
                            }
                            height = DAT_TileMapState::instance.HeightLayer[neighbour];
                        } else {
                            height = DAT_TileMapState::instance.HeightLayer[neighbour];
                            if (height > startHeight + heightMargin) {
                                continue;
                            }
                        }
                        int stepCost;
                        if (height > (heightMargin * 2) / 3 + startHeight) {
                            stepCost = 3;
                        } else {
                            if (height > heightMargin / 3 + startHeight) {
                                stepCost = 2;
                            } else {
                                stepCost = 1;
                            }
                        }
                        DAT_TileMapState::instance.CertainPathLayer[neighbour]
                            = (short)this->searchQueue.currentDistance + stepCost;
                        DAT_TileMapState::instance.WalkLayer[neighbour] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[arcDirection]
                                  .short_.xOffset
                            + (short)tileX;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[arcDirection]
                                  .short_.yOffset
                            + (short)tileY;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = neighbour;
                        this->searchQueue.writeIndex++;
                        if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                            this->searchQueue.writeIndex = 0;
                        }
                    }
                } while (pArcDirection++, --arcCount != 0);
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            if (bestX != -1) {
                this->ALG_TargetX = bestX;
                this->ALG_TargetY = bestY;
                this->ALG_TargetTile = bestTile;
            }
        }

    }
}
}
