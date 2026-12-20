#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00518D90
        // FUNCTION: STRONGHOLDCRUSADER 0x00518A10
        void TroopValueState::assignBehaviorTypeAndLinkSupportTribe(
            int param_1, int param_2, SomeTribeBehaviorType param_3, undefined4 param_4, undefined4 param_5)
        {
            if (param_2 <= 0) {
                param_2 = 2;
            }
            for (int _tribeID = 1; _tribeID < OPENSHC_MAX_TRIBES; ++_tribeID) {
                if (DAT_TribesState.tribes[_tribeID].owner == param_2) {
                    DAT_TribesState.tribes[_tribeID].tribeID = 0;
                }
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.tribeIDArraySize; ++i) {
                int _tribeID = DAT_TroopValueState.attackInfo.tribeIDArray[i];
                // The original stops at the first tribe that is too far along or still linked; it does not skip it.
                if (11 <= DAT_TroopValueState.attackInfo.tribeRelatedArrayValue0UpTo12[i]) {
                    return;
                }
                int _supportTribeID = (int)DAT_TribesState.tribes[_tribeID].supportTribeID;
                if (_supportTribeID
                    && DAT_TribesState.tribes[_tribeID].supportTribeUID
                        == DAT_TribesState.tribes[_supportTribeID].uid) {
                    return;
                }
                // The original stores the update limit first.
                DAT_TribesState.tribes[_tribeID].behaviorDelayTicks = ((short)i + 1) * (short)param_5 + (short)param_4;
                DAT_TribesState.tribes[_tribeID].tribeBehaviorType = (undefined2)param_3;
                DAT_TribesState.tribes[_tribeID].assignedAttackStage
                    = (short)DAT_TroopValueState.attackInfo.attackStageCounter;
                DAT_TribesState.tribes[_tribeID].behaviorTickCounter = 0;
                bool linked = false;
                for (_supportTribeID = 1; _supportTribeID < OPENSHC_MAX_TRIBES; ++_supportTribeID) {
                    if (DAT_TribesState.tribes[_supportTribeID].tribeState != 0
                        && DAT_TribesState.tribes[_supportTribeID].tribeState != 3
                        && DAT_TribesState.tribes[_supportTribeID].owner == DAT_TribesState.tribes[_tribeID].owner
                        && DAT_TribesState.tribes[_supportTribeID].tribeID == 0
                        && (DAT_TribesState.tribes[_supportTribeID].tribeType == AI::Tribes::AITT_CATAPULT
                            || (DAT_TribesState.tribes[_supportTribeID].tribeType == AI::Tribes::AITT_TREBUCHET))) {
                        linked = true;
                        break;
                    }
                }
                if (!linked) {
                    for (_supportTribeID = 1; _supportTribeID < OPENSHC_MAX_TRIBES; ++_supportTribeID) {
                        if (DAT_TroopValueState.attackInfo.attackWaveStates[param_1]
                            == Map::Enums::AWS_DELAYED_TARGET_ASSIGNMENT) {
                            break;
                        }
                        if (DAT_TribesState.tribes[_supportTribeID].tribeState != 0
                            && DAT_TribesState.tribes[_supportTribeID].tribeState != 3
                            && DAT_TribesState.tribes[_supportTribeID].owner == DAT_TribesState.tribes[_tribeID].owner
                            && DAT_TribesState.tribes[_supportTribeID].tribeID == 0
                            && (DAT_TribesState.tribes[_supportTribeID].tribeType == AI::Tribes::AITT_ARCHERS
                                || (DAT_TribesState.tribes[_supportTribeID].tribeType
                                    == AI::Tribes::AITT_CROSSBOWMEN))) {
                            linked = true;
                            break;
                        }
                    }
                }
                if (!linked) {
                    continue;
                }
                DAT_TribesState.tribes[_tribeID].supportTribeID = (short)_supportTribeID;
                DAT_TribesState.tribes[_tribeID].supportTribeUID = DAT_TribesState.tribes[_supportTribeID].uid;
                DAT_TribesState.tribes[_supportTribeID].tribeID = (short)_tribeID;
            }
        }

    }
}
}
