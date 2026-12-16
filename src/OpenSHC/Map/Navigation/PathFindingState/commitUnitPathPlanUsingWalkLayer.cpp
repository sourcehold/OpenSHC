#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADER 0x00498FD0
        uint PathFindingState::commitUnitPathPlanUsingWalkLayer(
            uint searchBudgetLevel, int allowReturnPhase, int skipEqualDistance)
        {
            int const x = this->unitX;
            int const unitY = this->unitY;
            // empty arms: they keep the inline return 0 behind the map test
            if ((uint)x > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if ((uint)unitY > MC_MAP_XY_LIMIT_INCLUSIVE) {
            } else if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[unitY * MC_MAP_XY_LIMIT + x] == 0) {
            } else {
                int tile = DAT_ViewportRenderState.translationMatrix[unitY].addXgetTile + x;
                int y = unitY;
                if (DAT_TileMapState.PathConnectionLayer[tile] == 0) {
                    return 0;
                }
                if (searchBudgetLevel == 0) {
                    DAT_PathFindingState.findSuitableSpawnLocationUnk(x, unitY, -1, -1, 80, 0);
                } else if (searchBudgetLevel == 1) {
                    DAT_PathFindingState.findSuitableSpawnLocationUnk(x, unitY, -1, -1, 200, 0);
                } else if (searchBudgetLevel == 2) {
                    DAT_PathFindingState.findSuitableSpawnLocationUnk(x, unitY, -1, -1, 500, 0);
                } else if (searchBudgetLevel == 3) {
                    DAT_PathFindingState.findSuitableSpawnLocationUnk(x, unitY, -1, -1, 1000, 0);
                } else {
                    DAT_PathFindingState.findSuitableSpawnLocationUnk(x, unitY, -1, -1, 2000, 0);
                }
                int const walk = DAT_TileMapState.WalkLayer[tile];
                int rng = SEC_RNG.currentNumber2;
                this->searchQueue.pathPlanIndex = 0;
                int current = 1;
                // phase 0 climbs the distances away from the spawn search, phase 1 descends them again
                int phase = 0;
                int lastDirection = 10;
                while (phase == 0 || current > 1) {
                    int bestDirection = 8;
                    int const threshold = current;
                    int bestScore = current;
                    for (int direction = 0; direction < CD_UPPER_LIMIT; ++direction) {
                        int const candidate = DAT_TileMapState.directionTranslationMatrix[y][direction] + tile;
                        if (DAT_TileMapState.WalkLayer[candidate] != walk) {
                            continue;
                        }
                        // one variable for the raw and the masked value keeps both in one register
                        int distance = DAT_TileMapState.CertainPathLayer[candidate];
                        if (phase == 0) {
                            if ((distance & Enums::PFC_CERTAIN_PATH_FLAG_PHASE_0) != 0) {
                                continue;
                            }
                            distance &= Enums::PFC_CERTAIN_PATH_FLAG_DISTANCE;
                            if (distance < threshold) {
                                continue;
                            }
                            if (skipEqualDistance != 0 && distance == threshold) {
                                continue;
                            }
                            // the sum is written twice: a score local changes how the compiler forms it
                            int const random = (DAT_TileMapState.RandomLayer[candidate] ^ rng) & 7;
                            int biasedScore = random + distance;
                            if (direction == lastDirection) {
                                biasedScore++;
                            }
                            if (biasedScore > bestScore) {
                                current = distance;
                                bestScore = random + distance;
                                bestDirection = direction;
                            }
                            rng = (rng >> 1 & 0x7fff) | (rng & 1) << 15;
                        } else if (phase == 1) {
                            if ((distance & Enums::PFC_CERTAIN_PATH_FLAG_PHASE_1) != 0) {
                                continue;
                            }
                            distance &= Enums::PFC_CERTAIN_PATH_FLAG_DISTANCE;
                            if (distance > threshold) {
                                continue;
                            }
                            if (skipEqualDistance != 0 && distance == threshold) {
                                continue;
                            }
                            int const random = (DAT_TileMapState.RandomLayer[candidate] ^ rng) & 7;
                            int biasedScore = distance - random;
                            if (direction == lastDirection) {
                                biasedScore--;
                            }
                            if (biasedScore < bestScore) {
                                current = distance;
                                bestScore = distance - random;
                                bestDirection = direction;
                            }
                            rng = (rng >> 1 & 0x7fff) | (rng & 1) << 15;
                        }
                    }
                    if (phase == 0) {
                        DAT_TileMapState.CertainPathLayer[tile] |= Enums::PFC_CERTAIN_PATH_FLAG_PHASE_0;
                    } else {
                        DAT_TileMapState.CertainPathLayer[tile] |= Enums::PFC_CERTAIN_PATH_FLAG_PHASE_1;
                    }
                    if (bestDirection == 8) {
                        if (allowReturnPhase == 0 || phase != 0) {
                            break;
                        }
                        phase = 1;
                        continue;
                    }
                    tile += DAT_TileMapState.directionTranslationMatrix[y][bestDirection];
                    y += DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[bestDirection].int_.yOffset;
                    lastDirection = bestDirection;
                    // two directions per byte, the even step in the low nibble
                    if ((this->searchQueue.pathPlanIndex & 1) == 0) {
                        this->searchQueue.ptrPathPlan[this->searchQueue.pathPlanIndex / 2] = bestDirection;
                    } else {
                        this->searchQueue.ptrPathPlan[this->searchQueue.pathPlanIndex / 2] &= 0xf;
                        this->searchQueue.ptrPathPlan[this->searchQueue.pathPlanIndex / 2] += bestDirection << 4;
                    }
                    this->searchQueue.pathPlanIndex++;
                    if (this->searchQueue.pathPlanIndex >= 800) {
                        break;
                    }
                }
                return this->searchQueue.pathPlanIndex;
            }
            return 0;
        }

    }
}
}
