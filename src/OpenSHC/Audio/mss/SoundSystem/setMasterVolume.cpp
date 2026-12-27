#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A030
        // FUNCTION: STRONGHOLDCRUSADER 0x00479E60
        void SoundSystem::setMasterVolume(int streamIndex, int volume)
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            if (streamIndex == -1) {
                this->sampleVolume = volume;
                for (int i = 1; i < 32; ++i) {
                    AIL_set_sample_volume(this->sample[i], (this->sampleVolumePercent[i] * volume) / 100);
                }
                return;
            }
            this->streamVolume[streamIndex] = volume;
            if (!this->isStreamActive[streamIndex]) {
                return;
            }
            if (streamIndex == 0) {
                AIL_set_sample_volume(this->musicSample, (this->streamAppliedVolume[0] * volume) / 100);
                return;
            }
            AIL_set_stream_volume(this->streams[streamIndex], (this->streamAppliedVolume[streamIndex] * volume) / 100);
        }

    }
}
}
