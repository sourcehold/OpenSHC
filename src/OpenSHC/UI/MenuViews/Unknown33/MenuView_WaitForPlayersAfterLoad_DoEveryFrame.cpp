#include "../Unknown33.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_00b960f8.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b960f0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042C0C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042C090
        void Unknown33::MenuView_WaitForPlayersAfterLoad_DoEveryFrame()
        {
            if (!DAT_GameSynchronyState.checkAllPlayersReadyAndCleanupSlots()) {
                return;
            }
            if (DAT_GameSynchronyState.isHost) {
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_HOST_SHARE_LOBBY_STATE);
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_TRIGGER_LOBBY_PLAYER_INFORMATION_REFRESH);
            }
            for (int playerID = 1; playerID < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++playerID) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                    && (DAT_GameCore.mapU4Int0 == 0 || playerID != DAT_GameState.mapAndTime.neutralKeepPlayerID)
                    && DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                    DAT_GameState.destroyPlayerCompletely(playerID);
                }
            }
            OpenSHC::UI::MenuItems::LobbyMenu::SetAIPlayerNickNames();
            DAT_GameSynchronyState.timeSkirmishGameStart = timeGetTime();
            DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_HUNTERSHUT;
            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
            DAT_GameSynchronyState.DAT_TwoIfNotHost = 0;
            for (int i = 0; i < countof(DAT_GameSynchronyState.isPlayerReady); ++i) {
                DAT_GameSynchronyState.isPlayerReady[i] = 0;
            }
            DAT_00b960f8 = 0;
            INT_00b960f0 = 0;
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
            DAT_WindowAndDirectDraw.menuOverlayBltMode = 1;
        }

    }
}
}
