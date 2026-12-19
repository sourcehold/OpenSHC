// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B760
        void SoundSystem::playSomeMusicUnk(char* filename, SoundFlagsAndLoopCount flagsAndLoop)
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            strcpy(this->currentMusicFilename, filename);
            int const _volume = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->currentMusicFileVolume = _volume;
            this->streamTargetVolume[0] = (this->musicVolumePercent * _volume) / 100;
            this->playSoundStreamUnk(enums::SND_STR_MUSIC, filename, flagsAndLoop);
        }
    }

}
}
