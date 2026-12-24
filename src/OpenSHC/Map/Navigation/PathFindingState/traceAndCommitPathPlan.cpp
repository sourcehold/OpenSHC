#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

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

        /*
          WARNING: Enum "MappersEnum": Some values do not have unique names
         */
        /*
          decompilerscript: committed: 2025-01-30 21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A97D0
        void PathFindingState::traceAndCommitPathPlan(uint ySpace, uint y, uint x2, uint y2, int param_5)
        {
            if (DAT_ViewportRenderState.xyAreValid(ySpace, y) && DAT_ViewportRenderState.xyAreValid(x2, y2)) {
                // volatile: the original keeps curY in a stack slot and reads it from there at every use
                // declared and zeroed up here (no code): a local's symbol number is given at its first
                // initialisation, and c2 orders the two operands of the linkage byte test by those numbers.
                // With dir numbered in front of tileUnk it loads the tile's linkage byte, as the original does.
                int dir = 0;
                int volatile curY = y2;
                int tileUnk = DAT_ViewportRenderState.translationMatrix[y2].addXgetTile + x2;
                int distance = DAT_TileMapState.CertainPathLayer[tileUnk];
                int start = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + ySpace;
                int next = 0;
                int generation = DAT_TileMapState.WalkLayer[tileUnk];
                DAT_PathFindingState.pathWallTileCount = 0;
                if (tileUnk != start) {
                    do {
                        uint logic = DAT_TileMapState.LogicLayer[tileUnk];
                        // isClimbable first: it takes ebp and isWalkableArea a stack slot, as in the original
                        uint isClimbable = logic & LogicHelpers::L_MOAT;
                        int best = 8;
                        uint isWalkableArea = logic & LogicHelpers::L_WALL_OR_GATEHOUSE;
                        for (dir = 0; dir < 8; dir++) {
                            if (param_5 == 1) {
                                if ((DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir]
                                        & DAT_TileMapState.PathLinkageLayer[tileUnk])
                                    == 0)
                                    continue;
                            } else if (param_5 == 2) {
                                if ((DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir]
                                        & DAT_TileMapState.PathLinkageLayer[tileUnk])
                                    == 0) {
                                    int n = DAT_TileMapState.directionTranslationMatrix[curY][dir] + tileUnk;
                                    if (isClimbable != 0) {
                                        if ((DAT_TileMapState.LogicLayer[n]
                                                & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER
                                                    | LogicHelpers::L_BORDER_EDGE | LogicHelpers::L_ROCKY
                                                    | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                                    | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON
                                                    | LogicHelpers::L_FARM_FIELD_HOP
                                                    | LogicHelpers::L_FARM_FIELD_DAIRY))
                                            != 0)
                                            continue;
                                        int heightN = DAT_TileMapState.HeightLayer[n];
                                        int high = DAT_TileMapState.HeightLayer[tileUnk];
                                        if (high > heightN + 16)
                                            continue;
                                        if (high < heightN - 16)
                                            continue;
                                    } else if ((DAT_TileMapState.LogicLayer[n] & LogicHelpers::L_MOAT) == 0) {
                                        continue;
                                    }
                                }
                            } else if (param_5 == 3) {
                                if ((DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[dir]
                                        & DAT_TileMapState.PathLinkageLayer[tileUnk])
                                    == 0) {
                                    if ((dir & 1) != 0)
                                        continue;
                                    int n = DAT_TileMapState.directionTranslationMatrix[curY][dir] + tileUnk;
                                    int const building = DAT_TileMapState.BuildingLayer[tileUnk];
                                    if (building != 0)
                                        continue;
                                    // compared with `building` (0 here), as the original does: `cmp word [n], ax`
                                    // and `cmp [isWalkableArea], eax`. It takes edi where the original has it in
                                    // eax, and the constant 0x100 then has no register (205 of 208 instructions)
                                    if (DAT_TileMapState.BuildingLayer[n] != building)
                                        continue;
                                    if (isWalkableArea == building) {
                                        if ((DAT_TileMapState.LogicLayer[n] & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0)
                                            continue;
                                    } else if ((DAT_TileMapState.LogicLayer[n] & LogicHelpers::L_WALL_OR_GATEHOUSE)
                                        != 0) {
                                        continue;
                                    }
                                }
                            }
                            int n = DAT_TileMapState.directionTranslationMatrix[curY][dir] + tileUnk;
                            if (DAT_TileMapState.WalkLayer[n] == generation) {
                                int d = DAT_TileMapState.CertainPathLayer[n];
                                if (d >= distance - 2 && d < distance) {
                                    next = n;
                                    distance = d;
                                    best = dir;
                                }
                            }
                        }
                        if (best == 8) {
                            /*
                              I guess this increment means "total recomputes of the path linkage layer"
                             */
                            this->DAT_lWys++;
                            this->searchQueue.pathPlanIndex = 0;
                            this->updatePathLinkageLayerForEachBuildingAtEachTile();
                            this->updateSeparateAreaTileMap(1);
                            DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();
                            this->mirrorPathLinkageToNeighbours(tileUnk, curY);
                            return;
                        }
                        tileUnk = next;
                        // the offset and the next tile's logic read before curY changes: the original's load order
                        int const yOffset
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[best].int_.yOffset;
                        uint const nextLogic = DAT_TileMapState.LogicLayer[tileUnk];
                        curY += yOffset;
                        if ((nextLogic & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                            != 0) {
                            int const building = DAT_TileMapState.BuildingLayer[tileUnk];
                            if ((nextLogic & LogicHelpers::L_STOCKPILE) == 0) {
                                // the increment in both arms (merged again after allocation): one more use
                                // of the constant 1, which then keeps edi from the loop latch on
                                if (building == 0) {
                                    DAT_PathFindingState.pathWallTileCount++;
                                } else if (DAT_BuildingDefinedData.BuildingIsGateHouseArray
                                               [(short)DAT_BuildingsState.buildings[building].buildingType]
                                    == 0) {
                                    DAT_PathFindingState.pathWallTileCount++;
                                }
                            }
                        }
                        best += 4;
                        if (best > 7) {
                            best -= 8;
                        }
                        /*
                          commit path plan
                         */
                        if ((this->searchQueue.pathPlanIndex & 1) == 0) {
                            this->searchQueue.ptrPathPlan[(int)this->searchQueue.pathPlanIndex / 2] = (byte)best;
                        } else {
                            this->searchQueue.ptrPathPlan[(int)this->searchQueue.pathPlanIndex / 2] &= 0xf;
                            this->searchQueue.ptrPathPlan[(int)this->searchQueue.pathPlanIndex / 2]
                                += (byte)best * '\x10';
                        }
                        this->searchQueue.pathPlanIndex++;
                    } while ((int)this->searchQueue.pathPlanIndex < 800 && tileUnk != start);
                }
                this->reverseCurrentPathPlan();
            }
        }

    }
}
}
