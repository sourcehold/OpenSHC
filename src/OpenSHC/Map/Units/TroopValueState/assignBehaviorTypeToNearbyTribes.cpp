#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00518CB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00518930
        void TroopValueState::assignBehaviorTypeToNearbyTribes(
            SomeTribeBehaviorType tribeBehaviorType, undefined4 param_2, int upperLimitBase, int upperLimitStep)
        {
            DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount = 0;
            for (int index = 0; index < DAT_TroopValueState.attackInfo.tribeIDArraySize; ++index) {
                int const tribeID = DAT_TroopValueState.attackInfo.tribeIDArray[index];
                int const area = DAT_TileMapState.PathConnectionLayer
                                     [DAT_UnitsState.units[DAT_TribesState.tribes[tribeID].selectionTargetUnitID].tile];
                if (DAT_TroopValueState.attackInfo.tribeRelatedArrayValue0UpTo12[index] < 11
                    && DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        DAT_TribesState.tribes[tribeID].owner, area, DAT_TroopValueState.attackInfo.lordArea, 1)) {
                    DAT_TribesState.tribes[tribeID].behaviorDelayTicks = (index + 1) * upperLimitStep + upperLimitBase;
                    DAT_TribesState.tribes[tribeID].tribeBehaviorType = tribeBehaviorType;
                    DAT_TribesState.tribes[tribeID].assignedAttackStage
                        = DAT_TroopValueState.attackInfo.attackStageCounter;
                    DAT_TribesState.tribes[tribeID].behaviorAssignmentIndex
                        = DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount;
                    DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount++;
                    if (DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount
                        >= AWRL_NEARBY_TRIBES_PER_ASSIGNMENT) {
                        return;
                    }
                }
                DAT_TribesState.tribes[tribeID].behaviorTickCounter = 0;
            }
        }

    }
}
}
