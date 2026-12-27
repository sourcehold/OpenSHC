#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522520
        // FUNCTION: STRONGHOLDCRUSADER 0x005221A0
        void TribesState::applyTribeBehaviorType(int attackWave, SomeTribeBehaviorType tribeBehaviorType)
        {
            int const attackInfoCounter1 = DAT_TroopValueState.attackInfo.attackStageCounter;
            for (int _tribeID = 1; _tribeID < countof(DAT_TribesState.tribes); ++_tribeID) {
                Tribe& _tribe = DAT_TribesState.tribes[_tribeID];
                if (_tribe.tribeState && _tribe.attackWave == attackWave
                    && _tribe.tribeBehaviorType != tribeBehaviorType
                    && _tribe.assignedAttackStage != attackInfoCounter1) {
                    _tribe.tribeBehaviorType = tribeBehaviorType;
                    _tribe.behaviorTickCounter = 0;
                }
            }
        }

    }
}
}
