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
            DAT_TroopValueState::instance.attackInfo.value3Array01[waveIndex] = Map::Enums::AWS_GATHERING;
            DAT_TroopValueState::instance.attackInfo.attackWaveTicker[waveIndex] = 0;
            // through a reference: written on the array directly, the store moves into the call set-up
            int& someInt2 = DAT_TroopValueState::instance.attackInfo.someIntArray2[waveIndex - 1];
            someInt2 = 0;
            MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                sizeof(DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[waveIndex]), 0,
                &DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore[waveIndex]);
            DAT_TroopValueState::instance.attackInfo.aiTickPhase = 0;
            DAT_TroopValueState::instance.attackInfo.counter = 0x10;
            DAT_TroopValueState::instance.attackInfo.archerPointCountPrev = -1;
            DAT_TroopValueState::instance.attackInfo.delayedWaveAssignmentCount = 0;
            DAT_TroopValueState::instance.attackInfo.buildingDamageEventCount = 0;
            DAT_TroopValueState::instance.attackInfo.enemyUnitsInsideCastleCount = 0;
            for (int _player = 0; _player < countof(DAT_TroopValueState::instance.attackInfo.playerInfo); ++_player) {
                DAT_TroopValueState::instance.attackInfo.playerInfo[_player].field22_0x3ea4 = 0;
                DAT_TroopValueState::instance.attackInfo.playerInfo[_player].field_0x3ea8 = 0;
            }
            int _randomSignpost = MACRO_CALL_MEMBER(
                Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry, DAT_GameState::ptr)();
            int _activeSignposts
                = MACRO_CALL_MEMBER(Game::GameStateStructures_Func::countActiveSignposts, DAT_GameState::ptr)();
            if (signpostNumber <= _activeSignposts && signpostNumber != 0) {
                DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray[waveIndex] = signpostNumber - 1;
            } else {
                DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray[waveIndex] = _randomSignpost;
            }
            DAT_TroopValueState::instance.attackInfo.field_0x469d4
                = DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray[waveIndex];
        }

    }
}
}
