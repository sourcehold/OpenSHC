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
        void TroopValueState::initializeAttackWaveSlot(int attackWave, int signpostChoice)
        {
            DAT_TroopValueState::instance.attackInfo.value3Array01[attackWave] = Map::Enums::AWS_GATHERING;
            DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackWave] = 0;
            DAT_TroopValueState::instance.attackInfo.someIntArray2[attackWave - 1] = 0;
            MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                sizeof(DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[attackWave]), 0,
                &DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[attackWave]);
            DAT_TroopValueState::instance.attackInfo.aiTickPhase = 0;
            DAT_TroopValueState::instance.attackInfo.counter = 16;
            DAT_TroopValueState::instance.attackInfo.archerPointCountPrev = -1;
            DAT_TroopValueState::instance.attackInfo.delayedWaveAssignmentCount = 0;
            DAT_TroopValueState::instance.attackInfo.buildingDamageEventCount = 0;
            DAT_TroopValueState::instance.attackInfo.enemyUnitsInsideCastleCount = 0;
            for (int player = 0; player < countof(DAT_TroopValueState::instance.attackInfo.playerInfo); ++player) {
                DAT_TroopValueState::instance.attackInfo.playerInfo[player].field22_0x3ea4 = 0;
                DAT_TroopValueState::instance.attackInfo.playerInfo[player].field_0x3ea8 = 0;
            }
            int randomSignpost = MACRO_CALL_MEMBER(
                Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry, DAT_GameState::ptr)();
            int activeSignposts
                = MACRO_CALL_MEMBER(Game::GameStateStructures_Func::countActiveSignposts, DAT_GameState::ptr)();
            if (signpostChoice <= activeSignposts && signpostChoice) {
                DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray[attackWave] = signpostChoice - 1;
            } else {
                DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray[attackWave] = randomSignpost;
            }
            DAT_TroopValueState::instance.attackInfo.field_0x469d4
                = DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray[attackWave];
        }

    }
}
}
