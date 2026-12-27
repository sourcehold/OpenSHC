#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A6B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A330
        int TroopValueState::findEnemyTowersOrGates(int unitID)
        {
            int const owner = DAT_UnitsState.units[unitID].owner;
            int minDistance = 1000;
            int bestIndex = -1;
            int i;
            for (i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesCount; ++i) {
                if (Map::Enums::SSS_UNUSABLE_THRESHOLD
                        <= DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].score
                    || DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].unitID) {
                    continue;
                }
                int const fromYPosition
                    = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                          [DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].tile2];
                int const fromXPosition = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].tile2
                    - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh < minDistance) {
                    minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    this->y = fromYPosition;
                    this->x = fromXPosition;
                    this->tile = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].tile;
                    bestIndex = i;
                }
            }
            if (-1 < bestIndex) {
                int const bestTile
                    = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[bestIndex].tile2;
                DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[bestIndex].unitID = unitID;
                return bestTile;
            }
            for (i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesCount; ++i) {
                DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].unitID = 0;
            }
            minDistance = 1000;
            for (i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesCount; ++i) {
                if (Map::Enums::SSS_UNUSABLE_THRESHOLD
                        <= DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].score
                    || DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].unitID) {
                    continue;
                }
                int const fromYPosition
                    = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                          [DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].tile2];
                int const fromXPosition = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].tile2
                    - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh < minDistance) {
                    minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    this->y = fromYPosition;
                    this->x = fromXPosition;
                    this->tile = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[i].tile;
                    bestIndex = i;
                }
            }
            if (-1 < bestIndex) {
                return DAT_TroopValueState.attackInfo.playerInfo[owner - 1].gateValuesArray[bestIndex].tile2;
            }
            return 0;
        }

    }
}
}
