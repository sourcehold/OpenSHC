// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/ChooseNetworkServiceProvider/ChooseNetworkServiceProviderButtonActions.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/Menu_LobbyMenu.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00490B40
        // FUNCTION: STRONGHOLDCRUSADER 0x004909E0
        void ChooseNetworkServiceProvider::MenuItemActionHandler_ChooseNetworkServiceProvider_Buttons(
            ChooseNetworkServiceProviderButtonActions action)
        {
            // the cases in the original's block order
            switch (action) {
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_NEXT_RECENT_IP_ADDRESS:
                DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(
                    5, DAT_GameSynchronyState.recentIPAddresses[DAT_GameSynchronyState.ipArrayIndex]);
                ++DAT_GameSynchronyState.ipArrayIndex;
                if (DAT_GameSynchronyState.ipArrayIndex >= countof(DAT_GameSynchronyState.recentIPAddresses)) {
                    DAT_GameSynchronyState.ipArrayIndex = 0;
                }
                return;
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_GAMESPY_ARCADE:
                if (DAT_GameSynchronyState.gameSpyArcadeAvailable != 0) {
                    DAT_WindowAndDirectDraw.postWindowCloseMessage = 1;
                    DAT_GameSynchronyState.openOnClose = TRUE;
                }
                return;
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_SCROLL_DOWN:
                if (DAT_GameSynchronyState.scrollBarItemOffset < DAT_GameSynchronyState.scrollBarItemCount - 4) {
                    ++DAT_GameSynchronyState.scrollBarItemOffset;
                }
                return;
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_SCROLL_UP:
                if (DAT_GameSynchronyState.scrollBarItemOffset > 0) {
                    --DAT_GameSynchronyState.scrollBarItemOffset;
                }
                return;
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_JOIN_GAME:
                DAT_GameSynchronyState.isHost = FALSE;
                DAT_GameSynchronyState.kickedAtTime = 0;
                // remember a new address: in the first empty slot, or at the end after dropping the oldest
                if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_GRANARY_OR_MPMENU_TCPIP
                    && strlen(DAT_UserTextHandlerState.getTextArrayPointer(5)) != 0) {
                    OpenSHC::WindowsHelper::Enums::BOOLEnum known = FALSE;
                    for (int entry = 0; entry < countof(DAT_GameSynchronyState.recentIPAddresses); ++entry) {
                        if (OpenSHC::OS::__stricmp(DAT_UserTextHandlerState.getTextArrayPointer(5),
                                DAT_GameSynchronyState.recentIPAddresses[entry])
                            == 0) {
                            known = TRUE;
                            break;
                        }
                    }
                    if (!known) {
                        OpenSHC::WindowsHelper::Enums::BOOLEnum stored = FALSE;
                        for (int slot = 0; slot < countof(DAT_GameSynchronyState.recentIPAddresses); ++slot) {
                            if (strlen(DAT_GameSynchronyState.recentIPAddresses[slot]) == 0) {
                                strcpy(DAT_GameSynchronyState.recentIPAddresses[slot],
                                    DAT_UserTextHandlerState.getTextArrayPointer(5));
                                stored = TRUE;
                                break;
                            }
                        }
                        if (!stored) {
                            // memcpy and memset compile to the original's dword moves
                            for (int row = 0; row < countof(DAT_GameSynchronyState.recentIPAddresses) - 1; ++row) {
                                memcpy(DAT_GameSynchronyState.recentIPAddresses[row],
                                    DAT_GameSynchronyState.recentIPAddresses[row + 1],
                                    sizeof(DAT_GameSynchronyState.recentIPAddresses[row]));
                            }
                            memset(DAT_GameSynchronyState
                                       .recentIPAddresses[countof(DAT_GameSynchronyState.recentIPAddresses) - 1],
                                0,
                                sizeof(DAT_GameSynchronyState
                                        .recentIPAddresses[countof(DAT_GameSynchronyState.recentIPAddresses) - 1]));
                            strcpy(DAT_GameSynchronyState
                                       .recentIPAddresses[countof(DAT_GameSynchronyState.recentIPAddresses) - 1],
                                DAT_UserTextHandlerState.getTextArrayPointer(5));
                        }
                    }
                }
                if (DAT_GameSynchronyState.initializeDirectPlayAndCreateOrJoinSession(FALSE) >= 0) {
                    DAT_GameSynchronyState.isEnumeratingSessions = false;
                    DAT_GameSynchronyState.scrollBarIndex = -1;
                    DAT_GameSynchronyState.scrollBarItemOffset = 0;
                    DAT_GameSynchronyState.restartDPlaySessionEnumeration(FALSE);
                    DAT_MenuModalComposition1.activateModalDialog(
                        OpenSHC::UI::Enums::MMT_FINDING_NETWORK_SESSIONS, FALSE);
                }
                DAT_MouseState.resetMouseButtonStates();
                return;
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_HOST_GAME:
                DAT_GameSynchronyState.isHost = TRUE;
                DAT_GameSynchronyState.kickedAtTime = 0;
                if (DAT_GameSynchronyState.initializeDirectPlayAndCreateOrJoinSession(FALSE) >= 0) {
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                    DAT_GameSynchronyState.field_0x106ee4 = 1;
                    DAT_GameCore.menuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_NONE;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_LOBBY_MENU, 0);
                    OpenSHC::UI::MenuItems::LobbyMenu::InitSkirmishLobbyData();
                    Menu_LobbyMenu.clickHighlightDuration = 0;
                    OpenSHC::OS::_memset(
                        DAT_GameSynchronyState.DAT_PlayerNames, 0, sizeof(DAT_GameSynchronyState.DAT_PlayerNames));
                    strcpy(DAT_GameSynchronyState.DAT_PlayerNames[1], DAT_UserTextHandlerState.getTextArrayPointer(0));
                    DAT_GameSynchronyState.waitForMultiplayerHost();
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
                }
                DAT_MouseState.resetMouseButtonStates();
                return;
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_EXIT:
            case OpenSHC::UI::ChooseNetworkServiceProvider::CNSPBA_EXIT_ICON:
                DAT_GameSynchronyState.disconnectDPlay();
                DAT_GameSynchronyState.kickedAtTime = 0;
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                DAT_MouseState.resetMouseButtonStates();
                return;
            }
        }

    }
}
}
