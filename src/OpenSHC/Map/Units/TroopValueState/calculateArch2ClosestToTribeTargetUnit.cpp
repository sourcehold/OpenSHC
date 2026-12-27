#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051AEE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AB60
        int TroopValueState::calculateArch2ClosestToTribeTargetUnit(int tribeID)
        {
            int const unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int minDistance = 1000;
            int bestIndex = -1;
            int i = 0;
            if (0 < DAT_TroopValueState.attackInfo.arch2) {
                for (; i < DAT_TroopValueState.attackInfo.arch2; ++i) {
                    if (DAT_BuildingsState.buildings[DAT_TroopValueState.attackInfo.arch2ValuesArray[i].buildingID]
                                .adjacentSpecialArea
                            >= 9999
                        || DAT_TroopValueState.attackInfo.arch2ValuesArray[i].unitID) {
                        continue;
                    }
                    int const fromYPosition = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                                                  [DAT_TroopValueState.attackInfo.arch2ValuesArray[i].tile2];
                    int const fromXPosition = DAT_TroopValueState.attackInfo.arch2ValuesArray[i].tile2
                        - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                    if (DAT_DirectionAlgorithmState.distanceHigh < minDistance) {
                        minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                        this->y = fromYPosition;
                        this->x = fromXPosition;
                        this->tile = DAT_TroopValueState.attackInfo.arch2ValuesArray[i].tile;
                        bestIndex = i;
                    }
                }
                if (-1 < bestIndex) {
                    DAT_TroopValueState.attackInfo.arch2ValuesArray[bestIndex].unitID = unitID;
                    return DAT_TroopValueState.attackInfo.arch2ValuesArray[bestIndex].tile2;
                }
            }
            return 0;
        }

    }
}
}
