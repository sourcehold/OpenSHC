#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479C30
        // FUNCTION: STRONGHOLDCRUSADER 0x00479A60
        BOOLEnum SoundSystem::isSampleOrStreamPlaying(SHC_SoundStream streamIndex)
        {
            if (!(this->isWaveOutOpen && this->isStreamActive[streamIndex])) {
                return false;
            }

            if (streamIndex == enums::SND_STR_MUSIC) {
                if (AIL_sample_status(this->musicSample) == SMP_PLAYING) {
                    return true;
                }
            } else {
                HSTREAM const stream = this->streams[streamIndex];
                if (stream && AIL_stream_status(stream) == SMP_PLAYING) {
                    return true;
                }
            }
            return false;
        }

    }
}
}
