#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00518180
        void TroopValueState::initializeAttackWaveSlot(int waveIndex, int signpostNumber)
        {
            DAT_TroopValueState.attackInfo.value3Array01[waveIndex] = Map::Enums::AWS_GATHERING;
            DAT_TroopValueState.attackInfo.attackWaveTicker[waveIndex] = 0;
            // through a reference: written on the array directly, the store moves into the call set-up
            int& someInt2 = DAT_TroopValueState.attackInfo.someIntArray2[waveIndex - 1];
            someInt2 = 0;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TroopValueState.attackInfo.someSinglePlayerScore[waveIndex]), 0,
                &DAT_TroopValueState.attackInfo.someSinglePlayerScore[waveIndex]);
            DAT_TroopValueState.attackInfo.aiTickPhase = 0;
            DAT_TroopValueState.attackInfo.counter = 16;
            DAT_TroopValueState.attackInfo.archerPointCountPrev = -1;
            DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount = 0;
            DAT_TroopValueState.attackInfo.buildingDamageEventCount = 0;
            DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount = 0;
            for (int player = 0; player < countof(DAT_TroopValueState.attackInfo.playerInfo); ++player) {
                DAT_TroopValueState.attackInfo.playerInfo[player].field22_0x3ea4 = 0;
                DAT_TroopValueState.attackInfo.playerInfo[player].field_0x3ea8 = 0;
            }
            int randomSignpost = DAT_GameState.pickRandomAccessibleSignpostEntry();
            int activeSignposts = DAT_GameState.countActiveSignposts();
            if (signpostNumber <= activeSignposts && signpostNumber != 0) {
                DAT_TroopValueState.attackInfo.unknownSignpostRelatedArray[waveIndex] = signpostNumber - 1;
            } else {
                DAT_TroopValueState.attackInfo.unknownSignpostRelatedArray[waveIndex] = randomSignpost;
            }
            DAT_TroopValueState.attackInfo.field_0x469d4
                = DAT_TroopValueState.attackInfo.unknownSignpostRelatedArray[waveIndex];
        }

    }
}
}
