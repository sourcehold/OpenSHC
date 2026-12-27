#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B9D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B800
        void SoundSystem::playSoundOnSfxStream2(char* filename, SoundFlagsAndLoopCount flagsAndLoopCount)
        {
            this->streamTargetVolume[1] = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->playSoundStream(enums::SND_STR_SFX_2, filename, flagsAndLoopCount);
        }
    }

}
}
