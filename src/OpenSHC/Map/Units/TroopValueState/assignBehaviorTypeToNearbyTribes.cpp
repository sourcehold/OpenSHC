#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00518930
        void TroopValueState::assignBehaviorTypeToNearbyTribes(
            SomeTribeBehaviorType tribeBehaviorType, undefined4 param_2, int upperLimitBase, int upperLimitStep)
        {
            DAT_TroopValueState::instance.attackInfo.unknownTribeCounterRelated = 0;
            for (int index = 0; index < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; ++index) {
                int const tribeID = DAT_TroopValueState::instance.attackInfo.tribeIDArray[index];
                int const area = DAT_TileMapState::instance.PathConnectionLayer[DAT_UnitsState::instance
                        .units[DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID]
                        .tile];
                if (DAT_TroopValueState::instance.attackInfo.tribeRelatedArrayValue0UpTo12[index] < 11
                    && MACRO_CALL_MEMBER(
                        Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                        DAT_PathFindingState::ptr)(DAT_TribesState::instance.tribes[tribeID].owner, area,
                        DAT_TroopValueState::instance.attackInfo.someArea, 1)) {
                    DAT_TribesState::instance.tribes[tribeID].someUpdateUpperLimit
                        = (index + 1) * upperLimitStep + upperLimitBase;
                    DAT_TribesState::instance.tribes[tribeID].tribeBehaviorType = tribeBehaviorType;
                    DAT_TribesState::instance.tribes[tribeID].attackInfo_someCounter1
                        = DAT_TroopValueState::instance.attackInfo.someCounter1;
                    DAT_TribesState::instance.tribes[tribeID].someCounter1
                        = DAT_TroopValueState::instance.attackInfo.unknownTribeCounterRelated;
                    DAT_TroopValueState::instance.attackInfo.unknownTribeCounterRelated++;
                    if (DAT_TroopValueState::instance.attackInfo.unknownTribeCounterRelated >= 5) {
                        return;
                    }
                }
                DAT_TribesState::instance.tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
            }
        }

    }
}
}
