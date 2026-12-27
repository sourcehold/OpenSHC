#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/string-literals.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479FC0
        // FUNCTION: STRONGHOLDCRUSADER 0x00479DF0
        void SoundSystem::playSound(int soundIndex)
        {
            if (!this->isWaveOutOpen || !this->isSoundEnabled || this->soundSampleSlot[soundIndex] < 0) {
                return;
            }

            AIL_set_named_sample_file(this->sample[this->soundSampleSlot[soundIndex]], s__wav_005a6cc4,
                this->soundFileData[soundIndex], this->soundFileSizes[soundIndex], 0);
            AIL_start_sample(this->sample[this->soundSampleSlot[soundIndex]]);
        }

    }
}
}
