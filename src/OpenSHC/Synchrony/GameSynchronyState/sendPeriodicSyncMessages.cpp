#include "../GameSynchronyState.func.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x0048C750
    void GameSynchronyState::sendPeriodicSyncMessages()
    {
        DWORD _now = timeGetTime();
        if (1800 < (int)(_now - this->lastPingTime)) {
            this->lastPingTime = _now;
            this->sendSyncPacket126();
        }
        if (180 <= (int)(_now - this->lastSyncMessageTime)) {
            this->lastSyncMessageTime = _now;
            this->sendSomeMultiplayerSyncMessageWithType(0);
            if (0 < this->syncRelatedCountdown) {
                --this->syncRelatedCountdown;
            }
        }
    }

}
}
