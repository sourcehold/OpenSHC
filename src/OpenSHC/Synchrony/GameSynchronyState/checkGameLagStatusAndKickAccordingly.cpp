#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048F5D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048F4C0
    void GameSynchronyState::checkGameLagStatusAndKickAccordingly()
    {
        for (int _slot = 1; _slot < 9; ++_slot) {
            if (DAT_GameSynchronyState.announcementReceivedByPlayer[_slot] == 0) {
                if (this->announcementReceivedBool) {
                    DWORD _now = timeGetTime();
                    if (_now - this->announcementReceiveTime <= 45000) {
                        return;
                    }
                    for (int _player = 1; _player < 9; ++_player) {
                        if (DAT_GameSynchronyState.announcementReceivedByPlayer[_player] == 0) {
                            DAT_GameSynchronyState.DAT_GameCommandParam0 = _player;
                            DAT_GameSynchronyState.DAT_GameCommandParam1 = 63;
                            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_LEAVE_GAME);
                            this->resyncStagePerPlayer[_player] = 2;
                        }
                    }
                    break;
                }
                DWORD _now = timeGetTime();
                if (_now - this->announcementReceiveTime <= 45000) {
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_KILL_GAME);
                return;
            }
        }
        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CLOSE_MODAL_DIALOG_FOR_ALL);
    }

}
}
