#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A250
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A080
        void SoundSystem::resumeAudioSample()
        {
            if (!(this->isWaveOutOpen && this->digitalDriver)) {
                return;
            }

            for (int streamIndex = 0; streamIndex < 5; ++streamIndex) {
                if (!this->isStreamPaused[streamIndex]) {
                    continue;
                }
                this->isStreamPaused[streamIndex] = false;
                if (streamIndex == enums::SND_STR_MUSIC) {
                    AIL_resume_sample(this->musicSample);
                } else {
                    AIL_pause_stream(this->streams[streamIndex], 1);
                }
            }

            for (int soundIndex = 1; soundIndex < this->nextSoundIndex; ++soundIndex) {
                if (this->soundSampleSlot[soundIndex] < 0 || !this->isSamplePaused[soundIndex]) {
                    continue;
                }
                this->isSamplePaused[this->soundSampleSlot[soundIndex]] = false;
                AIL_resume_sample(this->sample[this->soundSampleSlot[soundIndex]]);
            }
        }

    }
}
}
