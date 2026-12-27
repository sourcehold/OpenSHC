#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A460
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A290
        void SoundSystem::markMusicChangePending() { this->fadeInPendingMusic = 1; }

    }
}
}
