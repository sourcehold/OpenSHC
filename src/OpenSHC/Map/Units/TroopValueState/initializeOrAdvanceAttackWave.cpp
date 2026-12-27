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
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00520310
        // FUNCTION: STRONGHOLDCRUSADER 0x0051FF90
        void TroopValueState::initializeOrAdvanceAttackWave(int attackWave)
        {
            if (DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave] == 0) {
                DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave] = 1;
                DAT_TroopValueState.attackInfo.pendingAttackWaveCount++;
                DAT_TroopValueState.attackInfo.attackStageCounter = 1;
                DAT_TroopValueState.attackInfo.attackAlarmPlayed = FALSE;
                DAT_TroopValueState.attackInfo.attackWaveRetargetCount = 0;
                this->recountAttackTroopValue(TRUE);
                this->computeAttackWaveTroopComposition();
                this->initializeAttackZoneSearch(attackWave);
                this->recountTotalTroopValue();
                this->sortAttackInfoTribeIDArrayBasedOn(attackWave, 2, 100000, Map::Units::STBT_0x3fb);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fe, Map::Units::STBT_1, 0, 50);
                DAT_TroopValueState.attackInfo.casDis
                    = DAT_WildlifeState.getDistanceFromAttackSignpostToZoneProximity();
                DAT_TribesState.applyTribeBehaviorType(attackWave, Map::Units::STBT_3);
            }
            if (DAT_TroopValueState.attackInfo.idleTribeCounts[attackWave]
                >= DAT_TroopValueState.attackInfo.nof_tribes[attackWave] - AWTM_GATHER_STRAGGLERS) {
                DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave]++;
                if (DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave]
                    >= DAT_AttackInfoDefinedData.AIAttackWaveAdvanceDelay[DAT_TroopValueState.attackInfo.attacker]) {
                    if (DAT_TroopValueState.attackInfo.attacker == 8) {
                        this->playAttackAlarmSound();
                        DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave] = 10000;
                        DAT_TroopValueState.attackInfo.attackWaveStates[attackWave] = Map::Enums::AWS_ASSIGNING_TARGETS;
                        DAT_TroopValueState.attackInfo.value10 = 0;
                    } else {
                        DAT_TroopValueState.attackInfo.attackWaveStates[attackWave] = Map::Enums::AWS_ADVANCING;
                        DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave] = 0;
                    }
                }
            }
        }

    }
}
}
