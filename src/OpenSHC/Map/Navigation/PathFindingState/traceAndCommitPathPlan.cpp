#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using namespace OpenSHC::Map::LogicHelpers;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;

        /*
          Walks back from (x2, y2) to (x, y) over the distances a search left in CertainPathLayer and stores the
          directions of the steps in the path plan, two to a byte. traceMode says which steps are allowed:
          0 any, 1 only along the PathLinkageLayer, 2 also into and out of a moat (used when climbing is illegal),
          3 also between neighbours outside buildings on the same wall level (used for assassins).
          If no step is found the linkage layers are rebuilt.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A97D0
        void PathFindingState::traceAndCommitPathPlan(uint x, uint y, uint x2, uint y2, int traceMode)
        {
            if (x <= MC_MAP_XY_LIMIT_INCLUSIVE && y <= MC_MAP_XY_LIMIT_INCLUSIVE
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0
                && x2 <= MC_MAP_XY_LIMIT_INCLUSIVE && y2 <= MC_MAP_XY_LIMIT_INCLUSIVE
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y2 * MC_MAP_XY_LIMIT + x2] != 0) {
                int curY = y2;
                int next = 0;
                int tile = DAT_ViewportRenderState::instance.translationMatrix[y2].addXgetTile + x2;
                int generation = DAT_TileMapState::instance.WalkLayer[tile];
                int start = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
                int distance = DAT_TileMapState::instance.CertainPathLayer[tile];
                DAT_PathFindingState::instance.field_0x94 = 0;
                // guard and do-while: the plan index is only tested after a step
                if (tile != start) {
                    do {
                        uint const logic = DAT_TileMapState::instance.LogicLayer[tile];
                        uint const isWall = logic & L_WALL_OR_GATEHOUSE;
                        int best = CD_UPPER_LIMIT;
                        uint const isMoat = logic & L_MOAT;
                        for (int dir = 0; dir < CD_UPPER_LIMIT; dir++) {
                            if (traceMode == 1) {
                                if ((DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[dir]
                                        & DAT_TileMapState::instance.PathLinkageLayer[tile])
                                    == 0)
                                    continue;
                            } else if (traceMode == 2) {
                                if ((DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[dir]
                                        & DAT_TileMapState::instance.PathLinkageLayer[tile])
                                    == 0) {
                                    int neighbour
                                        = DAT_TileMapState::instance.directionTranslationMatrix[curY][dir] + tile;
                                    if (isMoat) {
                                        if ((DAT_TileMapState::instance.LogicLayer[neighbour]
                                                & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE
                                                    | L_RIVER | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP
                                                    | L_FARM_FIELD_DAIRY))
                                            != 0) {
                                            continue;
                                        }
                                        int const neighbourHeight = DAT_TileMapState::instance.HeightLayer[neighbour];
                                        int const height = DAT_TileMapState::instance.HeightLayer[tile];
                                        if (height > neighbourHeight + 16) {
                                            continue;
                                        }
                                        if (height < neighbourHeight - 16) {
                                            continue;
                                        }
                                    } else if ((DAT_TileMapState::instance.LogicLayer[neighbour] & L_MOAT) == 0) {
                                        continue;
                                    }
                                }
                            } else if (traceMode == 3) {
                                if ((DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[dir]
                                        & DAT_TileMapState::instance.PathLinkageLayer[tile])
                                    == 0) {
                                    if ((dir & 1) != 0) {
                                        continue;
                                    }
                                    int neighbour
                                        = DAT_TileMapState::instance.directionTranslationMatrix[curY][dir] + tile;
                                    int const building = DAT_TileMapState::instance.BuildingLayer[tile];
                                    if (building != 0) {
                                        continue;
                                    }
                                    if (DAT_TileMapState::instance.BuildingLayer[neighbour] != building) {
                                        continue;
                                    }
                                    if (!isWall) {
                                        if ((DAT_TileMapState::instance.LogicLayer[neighbour] & L_WALL_OR_GATEHOUSE)
                                            == 0) {
                                            continue;
                                        }
                                    } else if ((DAT_TileMapState::instance.LogicLayer[neighbour] & L_WALL_OR_GATEHOUSE)
                                        != 0) {
                                        continue;
                                    }
                                }
                            }
                            int neighbour = DAT_TileMapState::instance.directionTranslationMatrix[curY][dir] + tile;
                            if (DAT_TileMapState::instance.WalkLayer[neighbour] == generation) {
                                int const neighbourDistance = DAT_TileMapState::instance.CertainPathLayer[neighbour];
                                if (neighbourDistance >= distance - 2 && neighbourDistance < distance) {
                                    next = neighbour;
                                    distance = neighbourDistance;
                                    best = dir;
                                }
                            }
                        }
                        if (best == CD_UPPER_LIMIT) {
                            // no step back found: count it and rebuild the linkage layers
                            this->DAT_lWys++;
                            this->searchQueue.pathPlanIndex = 0;
                            MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                  updatePathLinkageLayerForEachBuildingAtEachTile,
                                this)();
                            MACRO_CALL_MEMBER(
                                OpenSHC::Map::Navigation::PathFindingState_Func::updateSeparateAreaTileMap, this)(1);
                            MACRO_CALL_MEMBER(
                                OpenSHC::Map::Buildings::BuildingsState_Func::updatePathLinkageLayerForAllBuildings,
                                DAT_BuildingsState::ptr)();
                            MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                  updatePathLinkageLayerAtTileForSomeLogicalReason,
                                this)(tile, curY);
                            return;
                        }
                        tile = next;
                        curY += DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[best].int_.yOffset;
                        int const building = DAT_TileMapState::instance.BuildingLayer[tile];
                        if ((DAT_TileMapState::instance.LogicLayer[tile]
                                & (L_WALL_OR_GATEHOUSE | L_KEEP_NON_MANOR_HOUSE))
                                != 0
                            && (DAT_TileMapState::instance.LogicLayer[tile] & L_STOCKPILEUnk) == 0
                            && (building == 0
                                || DAT_BuildingDefinedData::instance.BuildingIsGateHouseArray
                                        [(short)DAT_BuildingsState::instance.buildings[building].buildingType]
                                    == 0)) {
                            DAT_PathFindingState::instance.field_0x94++;
                        }
                        // the plan stores the direction from the next tile back towards this one, the opposite of best
                        best += 4;
                        if (best > CD_UPPER_LIMIT - 1) {
                            best -= CD_UPPER_LIMIT;
                        }
                        if ((this->searchQueue.pathPlanIndex & 1) == 0) {
                            // even steps go into the low nibble
                            this->searchQueue.ptrPathPlan[this->searchQueue.pathPlanIndex / 2] = (byte)best;
                        } else {
                            // odd steps go into the high nibble
                            this->searchQueue.ptrPathPlan[this->searchQueue.pathPlanIndex / 2] &= 0xf;
                            this->searchQueue.ptrPathPlan[this->searchQueue.pathPlanIndex / 2] += best * 16;
                        }
                        this->searchQueue.pathPlanIndex++;
                    } while (this->searchQueue.pathPlanIndex < 800 && tile != start);
                }
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::reverseCurrentPathPlan, this)();
            }
        }

    }
}
}
