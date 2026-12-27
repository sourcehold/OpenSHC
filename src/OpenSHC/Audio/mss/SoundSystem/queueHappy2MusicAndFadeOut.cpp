#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A4E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A310
        void SoundSystem::queueHappy2MusicAndFadeOut()
        {
            this->setupVolumeAndSoundIDWithMultiplier(DE::SHCDE::MUSIC_TUNE_HAPPY2, 100);

            if (this->playingMusicID != 0 && this->playingMusicID != 0xf) {
                this->fadeOutMusic();
            }
        }
    }

}
}
