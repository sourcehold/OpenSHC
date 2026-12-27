#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A040
        // FUNCTION: STRONGHOLDCRUSADER 0x00519CC0
        int TroopValueState::findEnemyWalls(int unitID)
        {
            int const owner = DAT_UnitsState.units[unitID].owner;
            int minDistance = 1000;
            int bestIndex = -1;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hack2; ++i) {
                if (DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[i].score
                        >= Map::Enums::SSS_UNUSABLE
                    || DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[i].unitID) {
                    continue;
                }
                int const fromYPosition
                    = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                          [DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[i].tile2];
                int const fromXPosition = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[i].tile2
                    - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                int const distance = DAT_DirectionAlgorithmState.distanceHigh
                    + DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[i].score * ATSW_WALL;
                DAT_DirectionAlgorithmState.distanceHigh = distance;
                if (distance < minDistance) {
                    minDistance = distance;
                    this->y = fromYPosition;
                    this->x = fromXPosition;
                    this->tile = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[i].tile;
                    bestIndex = i;
                }
            }
            if (-1 < bestIndex) {
                DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[bestIndex].unitID = unitID;
                return DAT_TroopValueState.attackInfo.playerInfo[owner - 1].hackValuesArray[bestIndex].tile2;
            }
            return 0;
        }

    }
}
}
