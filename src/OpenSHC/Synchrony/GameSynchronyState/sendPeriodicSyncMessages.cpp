#include "../GameSynchronyState.func.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048C860
    // FUNCTION: STRONGHOLDCRUSADER 0x0048C750
    void GameSynchronyState::sendPeriodicSyncMessages()
    {
        DWORD _now = timeGetTime();
        if (1800 < (int)(_now - this->lastPingTime)) {
            this->lastPingTime = _now;
            this->sendPingPacket();
        }
        if (180 <= (int)(_now - this->lastSyncMessageTime)) {
            this->lastSyncMessageTime = _now;
            this->sendMatchTimeSyncPacket(0);
            if (0 < this->syncRelatedCountdown) {
                --this->syncRelatedCountdown;
            }
        }
    }

}
}
