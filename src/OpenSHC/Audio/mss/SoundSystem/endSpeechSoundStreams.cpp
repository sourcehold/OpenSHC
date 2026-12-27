#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047AC40
        // FUNCTION: STRONGHOLDCRUSADER 0x0047AA70
        void SoundSystem::endSpeechSoundStreams()
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            this->streamFlagsAndLoopCount[1] = 1;
            this->streamFlagsAndLoopCount[2] = 1;
            this->streamFlagsAndLoopCount[3] &= ~FLAG_SOUND_UNINTERRUPTABLE;
            this->streamFlagsAndLoopCount[4] &= ~FLAG_SOUND_UNINTERRUPTABLE;
            // Strangely only produces matching code if not using "this"
            DAT_SoundSystemState.endSoundStream(enums::SND_STR_SPEECH_1);
            DAT_SoundSystemState.endSoundStream(enums::SND_STR_SPEECH_2);
            for (int i = 1; i < 32; ++i) {
                AIL_end_sample(this->sample[i]);
                this->sampleSoundIndex[i] = 0;
            }
            for (int i = 1; i < this->nextSoundIndex; ++i) {
                this->soundSampleSlot[i] = -1;
            }
        }

    }
}
}
