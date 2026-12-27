#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00490A80
    // FUNCTION: STRONGHOLDCRUSADER 0x00490920
    void GameSynchronyState::waitForMultiplayerHost()
    {
        this->currentGameMode = Game::GM_MULTIPLAYER;
        DAT_GameCore.solitaryAllBuildingsAreFree = FALSE;
        DAT_GameCore.solitaryAltUDungeon = FALSE;
        if (this->isHost) {
            this->DAT_HostAnnounced = TRUE;
            return;
        }
        this->DAT_HostAnnounced = FALSE;
        this->queueCommand(Synchrony::GCT_MULTIPLAYER_INITIATE_ANNOUNCE_HOST);
        // Wait up to 20 seconds for the host to announce itself.
        this->DAT_TickCount = GetTickCount();
        for (DWORD waited = GetTickCount() - this->DAT_TickCount; waited < 20000 && !this->DAT_HostAnnounced;
            waited = GetTickCount() - this->DAT_TickCount) {
            this->receiveAllTransmittedCommands();
        }
        if (!this->DAT_HostAnnounced) {
            this->disconnectDPlay();
            this->initializeMultiplayerLobby();
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_MP_CONNECTION, 0);
            DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_CHOOSE_NETWORK_SERVICE_PROVIDER, FALSE);
        }
    }

}
}
