#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B800
        void SoundSystem::playSoundOnSfxSoundStream2(char* filename, SoundFlagsAndLoopCount flagsAndLoopCount)
        {
            this->streamFileVolumeNextUnk_0x48[1] = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->playSoundStreamUnk(enums::SND_STR_SFX_2Unk, filename, flagsAndLoopCount);
        }
    }

}
}
