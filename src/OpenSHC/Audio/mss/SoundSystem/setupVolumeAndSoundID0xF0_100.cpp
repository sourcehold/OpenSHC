#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047A310
        void SoundSystem::setupVolumeAndSoundID0xF0_100()
        {
            this->setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_HAPPY2, 100);

            if (this->playingMusicID != 0 && this->playingMusicID != 0xf) {
                this->setSomeSoundTime();
            }
        }
    }

}
}
