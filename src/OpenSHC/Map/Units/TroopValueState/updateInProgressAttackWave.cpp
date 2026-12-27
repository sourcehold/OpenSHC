#include "../TroopValueState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005207D0
        // FUNCTION: STRONGHOLDCRUSADER 0x00520450
        void TroopValueState::updateInProgressAttackWave(int attackID)
        {
            // The original reads the wave's player here, before any of the calls below.
            int const playerID = (char)DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackID];
            BOOLEnum hasWaveGathered = this->haveAttackTribesArrived(attackID, (int)(50));
            if (hasWaveGathered && !DAT_TroopValueState.attackInfo.attackAlarmPlayed) {
                this->playAttackAlarmSound();
            }
            if (!DAT_TroopValueState.attackInfo.attackAlarmPlayed) {
                return;
            }
            if (DAT_TroopValueState.attackInfo.attackWaveTicker[attackID] == 0) {
                DAT_TroopValueState.attackInfo.attackStageCounter++;
                this->aiRecomputeAttacksAndScanAttackPoints(TRUE, attackID);
                if (0 < DAT_TroopValueState.attackInfo.tentPoints) {
                    this->placeSiegeTentsAndAssignEngineers(attackID, TRUE);
                    this->placeTunnelForEveryTunneler(attackID);
                } else {
                    this->placeSiegeTentsAndAssignEngineers(attackID, FALSE);
                }
                int tribeSizeSumLimit = DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].town3;
                if (tribeSizeSumLimit) {
                    this->sortAttackInfoTribeIDArrayBasedOn(attackID, 2, tribeSizeSumLimit, Map::Units::STBT_0x3f5);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f5, Map::Units::STBT_1, 0, 20);
                }
                if (DAT_TroopValueState.attackInfo.people3) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        attackID, 2, DAT_TroopValueState.attackInfo.people3, Map::Units::STBT_0x3fb);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fb, Map::Units::STBT_1, 5, 30);
                }
            }
            DAT_TroopValueState.attackInfo.attackWaveTicker[attackID]++;
            if (DAT_TroopValueState.attackInfo.attackWaveTicker[attackID]
                >= DAT_AttackInfoDefinedData.AttackWaveDurationPerAttacker[DAT_TroopValueState.attackInfo.attacker]) {
                BOOLEnum isMission39 = DAT_GameCore.missionNumber1to20 == 39;
                DAT_TroopValueState.attackInfo.attackWaveTicker[attackID] = 10000;
                DAT_TroopValueState.attackInfo.attackWaveStates[attackID] = Map::Enums::AWS_ASSIGNING_TARGETS;
                DAT_TroopValueState.attackInfo.value10 = 0;
                if ((isMission39) && (DAT_TroopValueState.attackInfo.attacker == 4)) {
                    /*
                      "we are the macemen"
                     */
                    DAT_SFXState.playWAVSFX("Mace_s4.wav");
                }
            }
        }

    }
}
}
