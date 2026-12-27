#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A4C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A140
        int TroopValueState::calculateTile2PeoplValueClosestToUnit(int unitID)
        {
            int minDistance = 1000;
            int bestIndex = -1;
            int i = 0;
            if (0 < DAT_TroopValueState.attackInfo.people2) {
                for (; i < DAT_TroopValueState.attackInfo.people2; ++i) {
                    if (DAT_TroopValueState.attackInfo.peopleValuesArray[i].unitID != 0) {
                        continue;
                    }
                    int const fromYPosition = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                                                  [DAT_TroopValueState.attackInfo.peopleValuesArray[i].tile2];
                    int const fromXPosition = DAT_TroopValueState.attackInfo.peopleValuesArray[i].tile2
                        - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                    if (DAT_DirectionAlgorithmState.distanceHigh < minDistance) {
                        minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                        this->y = fromYPosition;
                        this->x = fromXPosition;
                        this->tile = DAT_TroopValueState.attackInfo.peopleValuesArray[i].tile;
                        bestIndex = i;
                    }
                }
                if (bestIndex <= -1) {
                    return 0;
                }
                DAT_TroopValueState.attackInfo.peopleValuesArray[bestIndex].unitID = unitID;
                return DAT_TroopValueState.attackInfo.peopleValuesArray[bestIndex].tile2;
            }
            return 0;
        }

    }
}
}
