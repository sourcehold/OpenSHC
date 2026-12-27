#include "../SoundSystem.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479B70
        // FUNCTION: STRONGHOLDCRUSADER 0x004799A0
        void SoundSystem::endSoundStream(SHC_SoundStream sndStreamIndex)
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            if (sndStreamIndex == enums::SND_STR_MUSIC) {
                this->isStreamActive[0] = 0;
                DAT_SoundEffectsHelperData1.isMusicFileLocked = true;
                if (this->currentMusicFileHandle != -1) {
                    AIL_end_sample(this->musicSample);
                    OS::_ucrt_close(this->currentMusicFileHandle);
                }
                if (this->nextMusicFileHandle != -1) {
                    OS::_ucrt_close(this->nextMusicFileHandle);
                }
                this->nextMusicFileHandle = -1;
                this->currentMusicFileHandle = -1;
                this->isMusicStopped = 1;
                DAT_SoundEffectsHelperData1.isMusicFileLocked = false;
                this->playingMusicID = 0;
                return;
            }

            if (!this->isStreamActive[sndStreamIndex]) {
                return;
            }

            if (this->streamFlagsAndLoopCount[sndStreamIndex] & FLAG_SOUND_UNINTERRUPTABLE
                && AIL_stream_status(this->streams[sndStreamIndex]) == SMP_PLAYING) {
                return;
            }
            AIL_close_stream(this->streams[sndStreamIndex]);
            this->isStreamActive[sndStreamIndex] = 0;
            this->streams[sndStreamIndex] = 0;
        }

    }
}
}
