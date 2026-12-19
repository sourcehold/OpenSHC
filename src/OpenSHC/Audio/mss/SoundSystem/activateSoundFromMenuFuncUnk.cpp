#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B870
        void SoundSystem::activateSoundFromMenuFuncUnk()
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            this->isSoundEnabled = true;
            this->playSomeMusicUnk(this->currentMusicFilename, this->streamFlagsAndLoopCount[0]);
        }
    }

}
}
