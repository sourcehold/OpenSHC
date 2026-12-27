#include "../AIMessageQueue.func.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C6410
        // FUNCTION: STRONGHOLDCRUSADER 0x004C62A0
        void AIMessageQueue::playNextStoredBinkVideo()
        {
            if (this->messagePlaying_0x0) {
                this->playNextStoredAIMessage();
            }
            this->storedMessages_0x924 = 0;
        }

    }
}
}
