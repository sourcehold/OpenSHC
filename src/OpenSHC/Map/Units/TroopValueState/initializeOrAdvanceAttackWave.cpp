#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051FF90
        void TroopValueState::initializeOrAdvanceAttackWave(int param_1)
        {
            if (DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1] == 0) {
                DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1] = 1;
                DAT_TroopValueState::instance.attackInfo.pendingAttackWaveCount
                    = DAT_TroopValueState::instance.attackInfo.pendingAttackWaveCount + 1;
                DAT_TroopValueState::instance.attackInfo.someCounter1 = 1;
                DAT_TroopValueState::instance.attackInfo.attackAlarmPlayed = FALSE;
                DAT_TroopValueState::instance.attackInfo.attackWaveRetargetCount = 0;
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::recountAttackTroopValue, this)(TRUE);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::computeAttackWaveTroopComposition, this)();
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::initializeAttackZoneSearch, this)(param_1);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::recountTotalTroopValue, this)();
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    param_1, 2, 100000, Map::Units::STBT_0x3fb);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                    Map::Units::STBT_0x3fe, Map::Units::STBT_1, 0, 0x32);
                DAT_TroopValueState::instance.attackInfo.casDis = MACRO_CALL_MEMBER(
                    Map::WildlifeState_Func::getDistanceFromAttackSignpostToZoneProximity, DAT_WildlifeState::ptr)();
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyTribeBehaviorType, DAT_TribesState::ptr)(
                    param_1, Map::Units::STBT_3);
            }
            if ((int)(char)DAT_TroopValueState::instance.attackInfo.unknownByteArray02[param_1]
                >= (char)DAT_TroopValueState::instance.attackInfo.nof_tribes[param_1] - 5) {
                DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1]
                    = DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1] + 1;
                if (DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1]
                    >= DAT_AttackInfoDefinedData::instance
                        .AIAttackWaveAdvanceDelay[DAT_TroopValueState::instance.attackInfo.attacker]) {
                    if (DAT_TroopValueState::instance.attackInfo.attacker == 8) {
                        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::playAttackAlarmSound, this)();
                        DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1] = 10000;
                        DAT_TroopValueState::instance.attackInfo.value3Array01[param_1]
                            = Map::Enums::AWS_ASSIGNING_TARGETS;
                        DAT_TroopValueState::instance.attackInfo.value10 = 0;
                    } else {
                        DAT_TroopValueState::instance.attackInfo.value3Array01[param_1] = Map::Enums::AWS_ADVANCING;
                        DAT_TroopValueState::instance.attackInfo.attackWaveTicker[param_1] = 0;
                    }
                }
            }
        }

    }
}
}
