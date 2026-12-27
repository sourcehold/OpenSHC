#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00518500
        // FUNCTION: STRONGHOLDCRUSADER 0x00518180
        void TroopValueState::initializeAttackWaveSlot(int waveIndex, int signpostNumber)
        {
            DAT_TroopValueState.attackInfo.attackWaveStates[waveIndex] = Map::Enums::AWS_GATHERING;
            DAT_TroopValueState.attackInfo.attackWaveTicker[waveIndex] = 0;
            // through a reference: written on the array directly, the store moves into the call set-up
            int& someInt2 = DAT_TroopValueState.attackInfo.attackWaveAges[waveIndex - 1];
            someInt2 = 0;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[waveIndex]), 0,
                &DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[waveIndex]);
            DAT_TroopValueState.attackInfo.aiTickPhase = 0;
            DAT_TroopValueState.attackInfo.troopRecountCounter = TRCT_INTERVAL;
            DAT_TroopValueState.attackInfo.archerPointCountPrev = -1;
            DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount = 0;
            DAT_TroopValueState.attackInfo.buildingDamageEventCount = 0;
            DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount = 0;
            for (int player = 0; player < countof(DAT_TroopValueState.attackInfo.playerInfo); ++player) {
                DAT_TroopValueState.attackInfo.playerInfo[player].minGatePathCost = 0;
                DAT_TroopValueState.attackInfo.playerInfo[player].field_0x3ea8 = 0;
            }
            int randomSignpost = DAT_GameState.pickRandomAccessibleSignpostEntry();
            int activeSignposts = DAT_GameState.countActiveSignposts();
            if (signpostNumber <= activeSignposts && signpostNumber != 0) {
                DAT_TroopValueState.attackInfo.attackWaveSignposts[waveIndex] = signpostNumber - 1;
            } else {
                DAT_TroopValueState.attackInfo.attackWaveSignposts[waveIndex] = randomSignpost;
            }
            DAT_TroopValueState.attackInfo.currentSignpostIndex
                = DAT_TroopValueState.attackInfo.attackWaveSignposts[waveIndex];
        }

    }
}
}
