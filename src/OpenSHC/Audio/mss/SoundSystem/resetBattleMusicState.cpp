#include "../SoundSystem.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A300
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A130
        void SoundSystem::resetBattleMusicState()
        {
            DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
            DAT_SoundEffectsHelperData1.SEC_Section1079.field_0x4 = SEC_RNG.currentNumber1 % 4;
            SEC_RNG.nextRandomNumber1();
            DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation = SEC_RNG.currentNumber1 % 4 + 1;
            DAT_GameCore.battleIntensityAccumulator = 0;
            DAT_GameCore.lastBattleLevelUpdateTick = DAT_GameCore.mapTimeInTicks;
            DAT_GameCore.battleLevel = 0;
            DAT_GameCore.battleLevel2 = 0;
            DAT_GameCore.jesterSelectCount = 0;
            DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount = 0;
            DAT_TroopValueState.attackInfo.buildingDamageEventCount = 0;
            DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount = 0;
            DAT_SoundEffectsHelperData1.moodTracksPlayed = 0;
        }

    }
}
}
