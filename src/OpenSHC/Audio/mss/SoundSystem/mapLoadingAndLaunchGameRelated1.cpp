#include "../SoundSystem.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047A130
        void SoundSystem::mapLoadingAndLaunchGameRelated1()
        {
            DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
            DAT_SoundEffectsHelperData1.SEC_Section1079.field_0x4 = SEC_RNG.currentNumber1 % 4;
            SEC_RNG.nextRandomNumber1();
            DAT_SoundEffectsHelperData1.SEC_Section1079.incrementorUpTo4 = SEC_RNG.currentNumber1 % 4 + 1;
            DAT_GameCore.cowPoisonTrackerUnk = 0;
            DAT_GameCore.someSoundMatchTime_1 = DAT_GameCore.mapTimeInTicks;
            DAT_GameCore.battleLevel = 0;
            DAT_GameCore.battleLevel2 = 0;
            DAT_GameCore.field_0x90 = 0;
            DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount = 0;
            DAT_TroopValueState.attackInfo.buildingDamageEventCount = 0;
            DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount = 0;
            DAT_SoundEffectsHelperData1.field_0x3c = 0;
        }

    }
}
}
