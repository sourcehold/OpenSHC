#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048DB70
    // FUNCTION: STRONGHOLDCRUSADER 0x0048DA60
    void GameSynchronyState::checkLagAndSyncStatus()
    {
        this->partialHashesReceived[DAT_GameSynchronyState.currentPlayerSlotID] = 1;
        for (int _player = 1; _player < 9; ++_player) {
            if ((this->currentPlayerFullIDArray[_player] != -1) && (this->partialHashesReceived[_player] == 0)) {
                if (this->announcementReceivedBool) {
                    if (timeGetTime() - this->announcementReceiveTime <= 45000) {
                        return;
                    }
                    for (int _laggard = 1; _laggard < 9; ++_laggard) {
                        if ((this->currentPlayerFullIDArray[_laggard] != -1)
                            && (this->partialHashesReceived[_laggard] == 0)) {
                            DAT_GameSynchronyState.DAT_GameCommandParam0 = _laggard;
                            DAT_GameSynchronyState.DAT_GameCommandParam1 = 63;
                            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_LEAVE_GAME);
                            this->partialHashesReceived[_laggard] = 1;
                        }
                    }
                    break;
                }
                if (timeGetTime() - this->announcementReceiveTime <= 60000) {
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_KILL_GAME);
                return;
            }
        }
        int _hash = 0;
        DAT_GameSynchronyState.syncStatus = 1;
        DAT_GameSynchronyState.syncCheckStartTime = DAT_GameSynchronyState.resyncStartTime;
        DAT_GameSynchronyState.announcementReceiveTime = DAT_GameSynchronyState.resyncStartTime;
        DAT_GameSynchronyState.announcementReceivedBool = FALSE;
        // A bug in the original, reproduced on purpose: HashContainerElement is 12 ints wide, so
        // the two domain loops below run 14 domains over a 12-slot-per-player row, and a domain of
        // 12 or 13 reads the next player's first two slots instead of this player's. The desync
        // flag for those two domains therefore compares the wrong values. Redefining HashContainer
        // would not help - the overrun is in the original's loop bound, not in how the field is
        // typed - so the bounds stay exactly as they are and the aliasing stays visible here.
        // Measured: the two loops share this counter because declaring one in each for header
        // costs the match (100.0% -> 97.8%).
        int _player;
        for (int _domain = 0; _domain < 14; ++_domain) {
            this->sharedDesyncFlags[_domain] = 0;
            for (_player = 1; _player < 9; ++_player) {
                if (this->currentPlayerFullIDArray[_player] != -1) {
                    _hash = this->HASH_PartialHashPerPlayer.player[_player].domain[_domain];
                    break;
                }
            }
            for (_player = 1; _player < 9; ++_player) {
                if (this->currentPlayerFullIDArray[_player] != -1
                    && _hash != this->HASH_PartialHashPerPlayer.player[_player].domain[_domain]) {
                    this->sharedDesyncFlags[_domain] = 1;
                }
            }
        }
        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SHARE_SYNC_STATUS);
    }

}
}
