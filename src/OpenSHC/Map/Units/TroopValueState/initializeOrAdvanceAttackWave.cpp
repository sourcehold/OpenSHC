#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

// Map.func.hpp above and this include are unused, but the register allocation here depends on which names the
// translation unit declares: the Ghidra sync that added AITT_DEER..AITT_CAMEL dropped the function from 1.0 to
// 0.52 in quick_diff, and this include brings it back
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0051FF90
        void TroopValueState::initializeOrAdvanceAttackWave(int attackWave)
        {
            if (DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave] == 0) {
                DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave] = 1;
                DAT_TroopValueState::instance.attackInfo.pendingAttackWaveCount++;
                DAT_TroopValueState::instance.attackInfo.someCounter1 = 1;
                DAT_TroopValueState::instance.attackInfo.attackAlarmPlayed = FALSE;
                DAT_TroopValueState::instance.attackInfo.attackWaveRetargetCount = 0;
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::recountAttackTroopValue, this)(TRUE);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::computeAttackWaveTroopComposition, this)();
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::initializeAttackZoneSearch, this)(attackWave);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::recountTotalTroopValue, this)();
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    attackWave, 2, 100000, Map::Units::STBT_0x3fb);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                    Map::Units::STBT_0x3fe, Map::Units::STBT_1, 0, 50);
                DAT_TroopValueState::instance.attackInfo.casDis = MACRO_CALL_MEMBER(
                    Map::WildlifeState_Func::getDistanceFromAttackSignpostToZoneProximity, DAT_WildlifeState::ptr)();
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyTribeBehaviorType, DAT_TribesState::ptr)(
                    attackWave, Map::Units::STBT_3);
            }
            if (DAT_TroopValueState::instance.attackInfo.unknownByteArray02[attackWave]
                >= DAT_TroopValueState::instance.attackInfo.nof_tribes[attackWave] - 5) {
                DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave]++;
                if (DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave]
                    >= DAT_AttackInfoDefinedData::instance
                        .AIAttackWaveAdvanceDelay[DAT_TroopValueState::instance.attackInfo.attacker]) {
                    if (DAT_TroopValueState::instance.attackInfo.attacker == 8) {
                        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::playAttackAlarmSound, this)();
                        DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave] = 10000;
                        DAT_TroopValueState::instance.attackInfo.value3Array01[attackWave]
                            = Map::Enums::AWS_ASSIGNING_TARGETS;
                        DAT_TroopValueState::instance.attackInfo.value10 = 0;
                    } else {
                        DAT_TroopValueState::instance.attackInfo.value3Array01[attackWave] = Map::Enums::AWS_ADVANCING;
                        DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave] = 0;
                    }
                }
            }
        }

    }
}
}
