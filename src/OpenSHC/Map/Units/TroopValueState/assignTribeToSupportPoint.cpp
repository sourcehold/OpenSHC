#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B510
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B190
        int TroopValueState::assignTribeToSupportPoint(int x, int y, int tribeID)
        {
            int const pointIndex = DAT_PathFindingState.findSupportPointIndex(200, x, y, tribeID);
            if (pointIndex) {
                short const oldPointIndex = DAT_TribesState.tribes[tribeID].supportPointIndex;
                DAT_TribesState.tribes[tribeID].oldSupportPointIndex = oldPointIndex;
                DAT_TroopValueState.attackInfo.supportPointsArray[oldPointIndex].tribeID = 0;
                DAT_TroopValueState.attackInfo.supportPointsArray[oldPointIndex].tribeUID = 0;
                DAT_TribesState.tribes[tribeID].supportPointIndex = pointIndex;
                int const pointY = DAT_TroopValueState.attackInfo.supportPointsArray[pointIndex].y;
                DAT_TroopValueState.attackInfo.supportPointsArray[pointIndex].tribeUID
                    = DAT_TribesState.tribes[tribeID].uid;
                DAT_TroopValueState.attackInfo.supportPointsArray[pointIndex].tribeID = tribeID;
                DAT_TroopValueState.attackInfo.supportPointsArray[pointIndex].claimCooldown = APCL_COOLDOWN;
                DAT_TribesState.giveTribeMoveInstruction(tribeID,
                    DAT_TroopValueState.attackInfo.supportPointsArray[pointIndex].x, pointY, 0, 0,
                    Map::Units::Instructions::UMSE_0);
                return pointIndex;
            }
            return 0;
        }

    }
}
}
