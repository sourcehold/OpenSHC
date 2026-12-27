#include "../SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044BED0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044BCA0
        void SFXState::loadSFX(int param_1)
        {
            if (!DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag) {
                this->loadWavSounds((char*)DAT_SpeechDefinedData.WavFileGroups[0]);
                this->readVolumeFileAndSetupSoundVolumes();
            } else {
                this->loadWavSounds((char*)(DAT_SpeechDefinedData.WavFileGroups[1]));
                this->readVolumeFileAndSetupSoundVolumes();
            }
        }

    }
}
}
