#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x00467810
        void SoundSystem::stopMusicPlayback()
        {
            this->endSoundStream(enums::SND_STR_MUSIC);
            this->musicFadeState = 0;
            this->playingMusicID = 0;
        }

    }
}
}
