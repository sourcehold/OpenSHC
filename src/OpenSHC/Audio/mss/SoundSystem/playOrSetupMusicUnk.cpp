// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B2F0
        void SoundSystem::playOrSetupMusicUnk(char* filename, int someVolumeUnk)
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            strcpy(this->currentMusicFilename, filename);
            this->currentMusicFileVolume = DAT_SFXState.getSoundVolumeForFilename(filename);
            if (this->musicFadeState == 1) {
                this->streamTargetVolume[0] = 0;
            } else {
                this->streamTargetVolume[0]
                    = (((this->currentMusicFileVolume * someVolumeUnk) / 100) * this->musicVolumePercent) / 100;
            }
            this->playSoundStreamUnk(enums::SND_STR_MUSIC, filename, 0);
            this->streamTargetVolume[0]
                = (((this->currentMusicFileVolume * someVolumeUnk) / 100) * this->musicVolumePercent) / 100;
        }

    }
}
}
