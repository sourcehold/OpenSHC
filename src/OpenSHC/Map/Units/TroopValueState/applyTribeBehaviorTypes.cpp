#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00518BF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00518870
        void TroopValueState::applyTribeBehaviorTypes(
            SomeTribeBehaviorType tribeBehaviorType, SomeTribeBehaviorType tribeBehaviorType2, int off1, int off2)
        {
            int assignedCount = 0;
            DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount = assignedCount;
            for (int index = 0; index < DAT_TroopValueState.attackInfo.tribeIDArraySize; ++index) {
                int const tribeID = DAT_TroopValueState.attackInfo.tribeIDArray[index];
                if (11 <= DAT_TroopValueState.attackInfo.tribeRelatedArrayValue0UpTo12[index]) {
                    if (tribeBehaviorType2 != 0) {
                        DAT_TribesState.tribes[tribeID].tribeBehaviorType = tribeBehaviorType2;
                    }
                } else {
                    DAT_TribesState.tribes[tribeID].behaviorDelayTicks = (index + 1) * off2 + off1;
                    short const someCounter1 = DAT_TroopValueState.attackInfo.attackStageCounter;
                    DAT_TribesState.tribes[tribeID].behaviorAssignmentIndex = assignedCount;
                    ++assignedCount;
                    DAT_TribesState.tribes[tribeID].tribeBehaviorType = tribeBehaviorType;
                    DAT_TribesState.tribes[tribeID].assignedAttackStage = someCounter1;
                    DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount = assignedCount;
                }
                DAT_TribesState.tribes[tribeID].behaviorTickCounter = 0;
            }
        }

    }
}
}
