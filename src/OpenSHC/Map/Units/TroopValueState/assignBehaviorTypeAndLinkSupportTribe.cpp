#include "../TroopValueState.func.hpp"

#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00518A10
        void TroopValueState::assignBehaviorTypeAndLinkSupportTribe(int attackWave, int playerID,
            SomeTribeBehaviorType behaviorType, undefined4 updateLimitBase, undefined4 updateLimitStep)
        {
            if (playerID <= 0) {
                playerID = 2;
            }
            for (int _tribeID = 1; _tribeID < countof(DAT_TribesState::instance.tribes); ++_tribeID) {
                if (DAT_TribesState::instance.tribes[_tribeID].owner == playerID) {
                    DAT_TribesState::instance.tribes[_tribeID].tribeID = 0;
                }
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; ++i) {
                int _tribeID = DAT_TroopValueState::instance.attackInfo.tribeIDArray[i];
                // The original stops at the first tribe that is too far along or still linked; it does not skip it.
                if (11 <= DAT_TroopValueState::instance.attackInfo.tribeRelatedArrayValue0UpTo12[i]) {
                    return;
                }
                int _supportTribeID = DAT_TribesState::instance.tribes[_tribeID].supportTribeID;
                if (_supportTribeID
                    && DAT_TribesState::instance.tribes[_tribeID].uid2
                        == DAT_TribesState::instance.tribes[_supportTribeID].uid) {
                    return;
                }
                DAT_TribesState::instance.tribes[_tribeID].someUpdateUpperLimit
                    = ((short)i + 1) * (short)updateLimitStep + (short)updateLimitBase;
                DAT_TribesState::instance.tribes[_tribeID].tribeBehaviorType = behaviorType;
                DAT_TribesState::instance.tribes[_tribeID].attackInfo_someCounter1
                    = DAT_TroopValueState::instance.attackInfo.someCounter1;
                DAT_TribesState::instance.tribes[_tribeID].unknownAttackRelatedUpdateCounter = 0;
                bool found = false;
                for (_supportTribeID = 1; _supportTribeID < countof(DAT_TribesState::instance.tribes);
                    ++_supportTribeID) {
                    if (DAT_TribesState::instance.tribes[_supportTribeID].tribeState != Map::Enums::TS_UNUSED
                        && DAT_TribesState::instance.tribes[_supportTribeID].tribeState != Map::Enums::TS_DISBANDED
                        && DAT_TribesState::instance.tribes[_supportTribeID].owner
                            == DAT_TribesState::instance.tribes[_tribeID].owner
                        && DAT_TribesState::instance.tribes[_supportTribeID].tribeID == 0
                        && (DAT_TribesState::instance.tribes[_supportTribeID].tribeType == AI::Tribes::AITT_CATAPULT
                            || (DAT_TribesState::instance.tribes[_supportTribeID].tribeType
                                == AI::Tribes::AITT_TREBUCHET))) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    for (_supportTribeID = 1; _supportTribeID < countof(DAT_TribesState::instance.tribes);
                        ++_supportTribeID) {
                        if (DAT_TroopValueState::instance.attackInfo.value3Array01[attackWave]
                            == Map::Enums::AWS_DELAYED_TARGET_ASSIGNMENT) {
                            break;
                        }
                        if (DAT_TribesState::instance.tribes[_supportTribeID].tribeState != Map::Enums::TS_UNUSED
                            && DAT_TribesState::instance.tribes[_supportTribeID].tribeState != Map::Enums::TS_DISBANDED
                            && DAT_TribesState::instance.tribes[_supportTribeID].owner
                                == DAT_TribesState::instance.tribes[_tribeID].owner
                            && DAT_TribesState::instance.tribes[_supportTribeID].tribeID == 0
                            && (DAT_TribesState::instance.tribes[_supportTribeID].tribeType == AI::Tribes::AITT_ARCHERS
                                || (DAT_TribesState::instance.tribes[_supportTribeID].tribeType
                                    == AI::Tribes::AITT_CROSSBOWMEN))) {
                            found = true;
                            break;
                        }
                    }
                }
                if (found) {
                    DAT_TribesState::instance.tribes[_tribeID].supportTribeID = _supportTribeID;
                    DAT_TribesState::instance.tribes[_tribeID].uid2
                        = DAT_TribesState::instance.tribes[_supportTribeID].uid;
                    DAT_TribesState::instance.tribes[_supportTribeID].tribeID = _tribeID;
                }
            }
        }

    }
}
}
