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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A1C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00519E40
        int TroopValueState::findNearestAvailableScalePoint(int unitID)
        {
            int const playerID = DAT_UnitsState.units[unitID].owner;
            int minDistance = 1000;
            int bestIndex = -1;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2; ++i) {
                if (Map::Enums::SSS_UNUSABLE_THRESHOLD
                        <= DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].score
                    || DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].unitID != 0) {
                    continue;
                }
                int const fromYPosition
                    = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                          [DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].tile2];
                int const fromXPosition
                    = DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].tile2
                    - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh < minDistance) {
                    minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    this->y = fromYPosition;
                    this->x = fromXPosition;
                    this->tile = DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].tile;
                    bestIndex = i;
                }
            }
            if (-1 < bestIndex) {
                DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[bestIndex].unitID = unitID;
                return DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[bestIndex].tile2;
            }
            return 0;
        }

    }
}
}
