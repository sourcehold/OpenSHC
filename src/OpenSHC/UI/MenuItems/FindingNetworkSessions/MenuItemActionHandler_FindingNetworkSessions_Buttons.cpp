#include "../FindingNetworkSessions.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DirectPlay/EnumSessionsFlagsEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DPLAY_CurrentSessionGUID.hpp"
#include "OpenSHC/Globals/GUID_APP.hpp"
#include "OpenSHC/Globals/Menu_LobbyMenu.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace FindingNetworkSessions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00490EF0
            // FUNCTION: STRONGHOLDCRUSADER 0x00490D90
            void __cdecl MenuItemActionHandler_FindingNetworkSessions_Buttons(
                FindingNetworkSessions_ButtonParameters param_1)
            {
                switch ((int)param_1) {
                case -2:
                    if (DAT_GameSynchronyState.scrollBarItemOffset < DAT_GameSynchronyState.DPLAY_SessionsCount - 10) {
                        DAT_GameSynchronyState.scrollBarItemOffset += 1;
                    }
                    break;
                case -1:
                    if (DAT_GameSynchronyState.scrollBarItemOffset > 0) {
                        DAT_GameSynchronyState.scrollBarItemOffset -= 1;
                    }
                    break;
                case -10000:
                case 3: {
                    DPSESSIONDESC2 description;
                    OpenSHC::OS::_memset(&description, 0, sizeof(description));
                    description.dwSize = sizeof(description);
                    description.guidApplication = GUID_APP;
                    if (DAT_GameSynchronyState.DPLAYX_4A != NULL) {
                        DAT_GameSynchronyState.DPLAYX_4A->EnumSessions(&description, 0,
                            OpenSHC::Synchrony::EnumSessionsCallback_addSession_async, NULL,
                            OpenSHC::DirectPlay::ESFE_ASYNC_ENUMERATION_STOP);
                    }
                    DAT_GameSynchronyState.disconnectDPlay();
                    DAT_GameSynchronyState.initializeMultiplayerLobby();
                    DAT_MenuModalComposition1.activateModalDialog(
                        OpenSHC::UI::Enums::MMT_CHOOSE_NETWORK_SERVICE_PROVIDER, FALSE);
                    break;
                }
                case OpenSHC::UI::Multiplayer::FNSBP_JOIN:
                    if (DAT_GameSynchronyState.scrollBarIndex == -1) {
                        break;
                    }
                    DAT_GameSynchronyState.fetchSessionGUID(&DPLAY_CurrentSessionGUID);
                    if (DAT_GameSynchronyState.initializeDirectPlayAndCreateOrJoinSession(TRUE) >= 0) {
                        DPSESSIONDESC2 description;
                        OpenSHC::OS::_memset(&description, 0, sizeof(description));
                        description.dwSize = sizeof(description);
                        description.guidApplication = GUID_APP;
                        DAT_GameSynchronyState.DPLAYX_4A->EnumSessions(&description, 0,
                            OpenSHC::Synchrony::EnumSessionsCallback_addSession_async, NULL,
                            OpenSHC::DirectPlay::ESFE_ASYNC_ENUMERATION_STOP);
                        DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                        DAT_GameSynchronyState.field_0x106ee4 = 1;
                        DAT_GameCore.menuTabToSwitchTo.tabType = 0;
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_LOBBY_MENU, 0);
                        OpenSHC::UI::MenuItems::LobbyMenu::InitSkirmishLobbyData();
                        Menu_LobbyMenu.clickHighlightDuration = 0;
                        DAT_GameSynchronyState.waitForMultiplayerHost();
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
                        DAT_MouseState.resetMouseButtonStates();
                    } else {
                        DPSESSIONDESC2 description;
                        OpenSHC::OS::_memset(&description, 0, sizeof(description));
                        description.dwSize = sizeof(description);
                        description.guidApplication = GUID_APP;
                        if (DAT_GameSynchronyState.DPLAYX_4A != NULL) {
                            DAT_GameSynchronyState.DPLAYX_4A->EnumSessions(&description, 0,
                                OpenSHC::Synchrony::EnumSessionsCallback_addSession_async, NULL,
                                OpenSHC::DirectPlay::ESFE_ASYNC_ENUMERATION_STOP);
                        }
                        DAT_GameSynchronyState.disconnectDPlay();
                        DAT_GameSynchronyState.initializeMultiplayerLobby();
                        DAT_MenuModalComposition1.activateModalDialog(
                            OpenSHC::UI::Enums::MMT_CHOOSE_NETWORK_SERVICE_PROVIDER, FALSE);
                        DAT_MouseState.resetMouseButtonStates();
                    }
                    break;
                }
            }

        }
    }
}
}
