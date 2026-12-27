#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B9A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B7D0
        void SoundSystem::playSoundOnSfxStream1(char* soundFileName, SoundFlagsAndLoopCount flagsAndLoopCount)
        {
            this->streamTargetVolume[1] = DAT_SFXState.getSoundVolumeForFilename(soundFileName);
            this->playSoundStream(enums::SND_STR_SFX_1, soundFileName, flagsAndLoopCount);
        }
    }

}
}
