#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/MoatStage.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::MS_DUG;
    using OpenSHC::Map::Enums::MS_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00511550
    // FUNCTION: STRONGHOLDCRUSADER 0x005111D0
    BOOLEnum TileMapState::findNearestFriendlyMoatTileForDigging(int playerID, int unitID, MoatStageInt stage)
    {
        int best = 1000;
        int bestMoatID = -1;
        int const unitX = DAT_UnitsState.units[unitID].x;
        int const unitY = DAT_UnitsState.units[unitID].y;
        int const area
            = this->PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[unitY].addXgetTile + unitX];
        for (int moatID = 0; moatID < this->currentMoatCount; moatID++) {
            if (stage == MS_PLANNED) {
                if (DAT_GameState.mapAndTime.playerTeams[this->moats[moatID].owner]
                    == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                } else {
                    continue;
                }
            } else if (stage == MS_DUG) {
                if (DAT_GameState.mapAndTime.playerTeams[this->moats[moatID].owner]
                    == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                    continue;
                }
            }
            if (this->moats[moatID].stage != stage) {
                continue;
            }
            if (this->BuildingLayer[this->moats[moatID].tile] != 0 && this->moats[moatID].zeroOrTwo == 0) {
                continue;
            }
            int const tile = this->moats[moatID].tile;
            if ((this->LogicLayer[tile] & (L_MOAT_DUG_OR_PLANNED | L_MOAT)) == 0) {
                continue;
            }
            if (this->moats[moatID].diggerCrowding >= MDIG_MAX_CROWDING) {
                continue;
            }
            if (this->UnitLayer[tile] != 0 && DAT_UnitsState.units[this->UnitLayer[tile]].someUnitStat4 == 0) {
                continue;
            }
            if (stage == MS_DUG
                && !this->findTileInSameAreaAndNoTooHeightDifference(area, tile, this->moats[moatID].y)) {
                continue;
            }

            int const pathCost = DAT_TileMapState.SEC_PathfindingCostTileMap1105[this->moats[moatID].owner][tile];
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                unitX, unitY, this->moats[moatID].x, this->moats[moatID].y);
            int score = DAT_DirectionAlgorithmState.distanceHigh;
            int fromTarget;
            if (DAT_UnitsState.units[unitID].targetX > 0) {
                fromTarget
                    = DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[unitID].targetX,
                        DAT_UnitsState.units[unitID].targetY, this->moats[moatID].x, this->moats[moatID].y);
            } else {
                fromTarget = 0;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
                score += pathCost * MDIG_PATH_COST_WEIGHT;
            }
            score += fromTarget / MDIG_TARGET_DISTANCE_DIVISOR + this->moats[moatID].diggerCrowding;
            if (score < best) {
                best = score;
                bestMoatID = moatID;
            }
        }

        if (bestMoatID != 0) {
            this->moats[bestMoatID].diggerCrowding += MDIG_CROWDING_PER_DIGGER;
        }
        return bestMoatID;
    }
}
}
