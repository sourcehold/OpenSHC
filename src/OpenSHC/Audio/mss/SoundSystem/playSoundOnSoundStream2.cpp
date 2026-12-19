#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B5C0
        void SoundSystem::playSoundOnSoundStream2(char* filename)
        {
            this->streamFileVolumeNextUnk_0x48[1] = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->playSoundStreamUnk(enums::SND_STR_SFX_2Unk, filename, 1);
        }

    }
}
}
