#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B790
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B5C0
        void SoundSystem::playSoundOnceOnSfxStream2(char* filename)
        {
            this->streamTargetVolume[1] = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->playSoundStream(enums::SND_STR_SFX_2, filename, 1);
        }

    }
}
}
