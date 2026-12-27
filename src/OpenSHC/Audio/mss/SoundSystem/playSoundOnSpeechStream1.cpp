#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047BA00
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B830
        void SoundSystem::playSoundOnSpeechStream1(char* filename, SoundFlagsAndLoopCount flagsAndLoopCount)
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            int const volume = DAT_SFXState.getSoundVolumeForFilename(filename);
            this->streamTargetVolume[3] = volume;
            this->streamTargetVolume[4] = volume;
            this->playSoundStream(enums::SND_STR_SPEECH_1, filename, flagsAndLoopCount);
            DAT_SoundSystemState.lastUsedSpeechStream = 3;
        }
    }

}
}
