#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479EC0
        // FUNCTION: STRONGHOLDCRUSADER 0x00479CF0
        void SoundSystem::setupSampleForNextSound(int soundIndex, int sampleVolumePercentage, int samplePan)
        {
            if (!this->isWaveOutOpen || (this->soundSampleSlot[soundIndex] < 0)) {
                return;
            }

            this->sampleVolumePercent[this->soundSampleSlot[soundIndex]] = sampleVolumePercentage;
            AIL_set_sample_volume(
                this->sample[this->soundSampleSlot[soundIndex]], (this->sampleVolume * sampleVolumePercentage) / 100);
            AIL_set_sample_pan(this->sample[this->soundSampleSlot[soundIndex]], samplePan);
            AIL_set_sample_loop_count(this->sample[this->soundSampleSlot[soundIndex]], 1);
        }

    }
}
}
