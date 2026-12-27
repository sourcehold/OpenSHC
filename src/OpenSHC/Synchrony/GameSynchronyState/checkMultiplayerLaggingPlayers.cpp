#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004905E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00490480
    void GameSynchronyState::checkMultiplayerLaggingPlayers()
    {
        // the original reads some fields through the global instance rather than this, so they stay that way
        this->currentGameModeCopy_SEC_Section1106 = this->currentGameMode;
        if ((this->currentGameMode == Game::GM_SOLITARY)
            || (this->currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER)) {
            this->commandDelay = 0;
            return;
        }
        if (this->isAnnouncementPending) {
            this->queueCommand(Synchrony::GCT_SHARE_ANNOUNCEMENT_WITH_HOST);
            this->isAnnouncementPending = FALSE;
        }
        if ((!this->syncStatus) && (!this->isSaveInProgress)) {
            if (DAT_GameCore.getAreWeInAInGameMenu()) {
                // Only when every other player in the game has reported in.
                BOOLEnum allReported = TRUE;
                for (int player = 0; player < 9; ++player) {
                    if (this->currentPlayerFullIDArray[player] != -1
                        && player != DAT_GameSynchronyState.currentPlayerSlotID
                        && this->connectionLagInfoArray[player].checkFor0 == 0) {
                        allReported = FALSE;
                    }
                }
                if (allReported) {
                    DWORD const now = timeGetTime();
                    for (int player = 0; player < 9; ++player) {
                        if (this->currentPlayerFullIDArray[player] != -1
                            && player != DAT_GameSynchronyState.currentPlayerSlotID
                            && this->connectionLagInfoArray[player].time != 0) {
                            if (15000 < (int)(now - this->connectionLagInfoArray[player].time) && this->isHost
                                && this->laggingPlayerID == 0) {
                                this->DAT_GameCommandParam0 = player;
                                this->laggingPlayerID = player;
                                this->queueCommand(Synchrony::GCT_NOTIFY_LAGGING_PLAYER);
                            }
                            if (60000 < (int)(now - this->connectionLagInfoArray[player].time)) {
                                this->leaveReason = 62;
                                this->removePlayerFromLobby(player);
                            }
                        }
                    }
                }
            }
            DWORD const currentTime = timeGetTime();
            if (1800 < (int)(currentTime - this->lastPingTime)) {
                this->lastPingTime = currentTime;
                this->sendPingPacket();
            }
            if (180 <= (int)(currentTime - this->lastSyncMessageTime)) {
                this->lastSyncMessageTime = currentTime;
                this->sendMatchTimeSyncPacket(0);
                if (0 < this->syncRelatedCountdown) {
                    --this->syncRelatedCountdown;
                }
            }
            return;
        }
        for (int player = 0; player < 9; ++player) {
            this->connectionLagInfoArray[player].time = 0;
        }
    }

}
}
