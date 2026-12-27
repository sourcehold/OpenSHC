#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A100
        // FUNCTION: STRONGHOLDCRUSADER 0x00479F30
        void SoundSystem::disableSound()
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            for (int i = 0; i < 5; ++i) {
                this->streamFlagsAndLoopCount[i] &= ~FLAG_SOUND_UNINTERRUPTABLE;
                this->endSoundStream((SHC_SoundStream)i);
            }

            for (int i = 1; i < 32; ++i) {
                AIL_end_sample(this->sample[i]);
                this->sampleSoundIndex[i] = 0;
            }

            for (int i = 1; i < this->nextSoundIndex; ++i) {
                this->soundSampleSlot[i] = -1;
            }
            this->isSoundEnabled = 0;
        }

    }
}
}
