#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B370
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AFF0
        int TroopValueState::claimArcherAttackPoint(int tribeID)
        {
            int const unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int pointIndex = DAT_TribesState.tribeHasActiveLaddermanUnit(tribeID);
            if (!pointIndex) {
                pointIndex = DAT_PathFindingState.findNearestFreeArcherPoint(
                    200, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, tribeID);
                if (!pointIndex) {
                    return 0;
                }
                short const oldPointIndex = DAT_TribesState.tribes[tribeID].archerPointIndex;
                int const tribeUID = DAT_TribesState.tribes[tribeID].uid;
                DAT_TribesState.tribes[tribeID].oldArcherPointIndex = oldPointIndex;
                DAT_TroopValueState.attackInfo.archerPointArray[oldPointIndex].tribeID = 0;
                DAT_TroopValueState.attackInfo.archerPointArray[oldPointIndex].tribeUID = 0;
                int const pointY = DAT_TroopValueState.attackInfo.archerPointArray[pointIndex].y;
                DAT_TroopValueState.attackInfo.archerPointArray[pointIndex].tribeUID = tribeUID;
                int const pointX = DAT_TroopValueState.attackInfo.archerPointArray[pointIndex].x;
                DAT_TribesState.tribes[tribeID].archerPointIndex = pointIndex;
                DAT_TroopValueState.attackInfo.archerPointArray[pointIndex].tribeID = tribeID;
                DAT_TroopValueState.attackInfo.archerPointArray[pointIndex].claimCooldown = APCL_COOLDOWN;
                DAT_TribesState.giveTribeMoveInstruction(
                    tribeID, pointX, pointY, 0, 0, Map::Units::Instructions::UMSE_0);
                return pointIndex;
            }
            return 0;
        }

    }
}
}
