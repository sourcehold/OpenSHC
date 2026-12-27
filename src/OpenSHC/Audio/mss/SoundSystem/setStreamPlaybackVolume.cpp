#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // NOTE:
        // Quick test showed usage for SND_STR_MUSIC (0) and SND_STR_SFX_2 (2), but this might be coincidental
        // Test showed usage mostly for fading music out, during gameplay or during menu switches

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479CC0
        // FUNCTION: STRONGHOLDCRUSADER 0x00479AF0
        void SoundSystem::setStreamPlaybackVolume(SHC_SoundStream sndStreamIndex, int volumeParam)
        {
            if (!(this->isWaveOutOpen && this->isStreamActive[sndStreamIndex])) {
                return;
            }

            if (sndStreamIndex == enums::SND_STR_MUSIC) {
                AIL_set_sample_volume(this->musicSample, (this->streamVolume[0] * volumeParam) / 100);
            } else {
                AIL_set_stream_volume(
                    this->streams[sndStreamIndex], (this->streamVolume[sndStreamIndex] * volumeParam) / 100);
            }
            this->streamAppliedVolume[sndStreamIndex] = volumeParam;
        }

    }
}
}
