#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047BA40
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B870
        void SoundSystem::enableSound()
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            this->isSoundEnabled = true;
            this->playMusicWithFlags(this->currentMusicFilename, this->streamFlagsAndLoopCount[0]);
        }
    }

}
}
