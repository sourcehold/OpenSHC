#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A190
        // FUNCTION: STRONGHOLDCRUSADER 0x00479FC0
        void SoundSystem::pauseAudioSample()
        {
            if (!(this->isWaveOutOpen && this->digitalDriver)) {
                return;
            }

            for (int streamIndex = 0; streamIndex < 5; ++streamIndex) {
                if (this->isSampleOrStreamPlaying((SHC_SoundStream)streamIndex)) {
                    this->isStreamPaused[streamIndex] = 1;
                    if (streamIndex == enums::SND_STR_MUSIC) {
                        AIL_stop_sample(this->musicSample);
                    } else {
                        AIL_pause_stream(this->streams[streamIndex], 0);
                    }
                } else {
                    this->isStreamPaused[streamIndex] = 0;
                }
            }

            for (int soundIndex = 1; soundIndex < this->nextSoundIndex; ++soundIndex) {
                if (this->soundSampleSlot[soundIndex] < 0) {
                    continue;
                }
                if (this->getAndUpdateSampleStatus(soundIndex)) {
                    this->isSamplePaused[this->soundSampleSlot[soundIndex]] = 1;
                    AIL_stop_sample(this->sample[this->soundSampleSlot[soundIndex]]);
                }
            }
        }

    }
}
}
