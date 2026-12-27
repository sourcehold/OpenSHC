#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048F4E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048F3D0
    void GameSynchronyState::advanceSyncStatusAndKickLaggers()
    {
        this->resyncStagePerPlayer[DAT_GameSynchronyState.currentPlayerSlotID] = 2;
        for (int _player = 1; _player < 9; ++_player) {
            if ((this->currentPlayerFullIDArray[_player] != -1) && (this->resyncStagePerPlayer[_player] != 2)) {
                if (this->announcementReceivedBool) {
                    if (timeGetTime() - this->announcementReceiveTime <= 45000) {
                        return;
                    }
                    for (int _laggard = 1; _laggard < 9; ++_laggard) {
                        if ((this->currentPlayerFullIDArray[_laggard] != -1)
                            && (this->resyncStagePerPlayer[_laggard] != 2)) {
                            DAT_GameSynchronyState.DAT_GameCommandParam0 = _laggard;
                            DAT_GameSynchronyState.DAT_GameCommandParam1 = 63;
                            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_LEAVE_GAME);
                            this->resyncStagePerPlayer[_laggard] = 2;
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
        this->queueCommand(Synchrony::GCT_SET_SYNC_STATUS_0);
    }

}
}
