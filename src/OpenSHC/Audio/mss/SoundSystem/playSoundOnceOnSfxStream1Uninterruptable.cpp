#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B760
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B590
        void SoundSystem::playSoundOnceOnSfxStream1Uninterruptable(char* filename)
        {
            this->streamTargetVolume[1] = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->playSoundStream(enums::SND_STR_SFX_1, filename, FLAG_SOUND_UNINTERRUPTABLE | 1);
        }

    }
}
}
