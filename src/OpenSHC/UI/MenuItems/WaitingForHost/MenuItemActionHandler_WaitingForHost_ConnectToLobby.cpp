#include "../WaitingForHost.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DirectPlay/EnumSessionsFlagsEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/wstring-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DPLAY_CurrentSessionGUID.hpp"
#include "OpenSHC/Globals/GUID_APP.hpp"
#include "OpenSHC/Globals/Menu_LobbyMenu.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace WaitingForHost {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491630
            // FUNCTION: STRONGHOLDCRUSADER 0x004914D0
            void __cdecl MenuItemActionHandler_WaitingForHost_ConnectToLobby()
            {
                DAT_GameSynchronyState.scrollBarItemOffset = 0;
                if (DAT_GameSynchronyState.multiplayerJoinStep == 0) {
                    if (DAT_GameSynchronyState.initializeDirectPlayAndCreateOrJoinSession(FALSE) >= 0) {
                        DAT_GameSynchronyState.multiplayerJoinStep = 1;
                        DAT_GameSynchronyState.isEnumeratingSessions = false;
                        DAT_GameSynchronyState.scrollBarIndex = -1;
                        DAT_GameSynchronyState.restartDPlaySessionEnumeration(FALSE);
                    }
                }
                if (DAT_GameSynchronyState.multiplayerJoinStep != 1) {
                    return;
                }
                DAT_GameSynchronyState.restartDPlaySessionEnumeration(TRUE);
                for (int i = 0; i < DAT_GameSynchronyState.DPLAY_SessionsCount; ++i) {
                    // The wide string literal is the session name "Crusader"
                    if (OpenSHC::OS::__wcsicmp(u_Crusader_005a6f40, DAT_GameSynchronyState.DPLAY_SessionNames[i])
                        != 0) {
                        continue;
                    }
                    DPLAY_CurrentSessionGUID = *DAT_GameSynchronyState.DPLAY_SessionGUIDs[i];
                    if (DAT_GameSynchronyState.initializeDirectPlayAndCreateOrJoinSession(TRUE) < 0) {
                        continue;
                    }
                    DPSESSIONDESC2 description;
                    OpenSHC::OS::_memset(&description, 0, sizeof(description));
                    description.dwSize = sizeof(description);
                    description.guidApplication = GUID_APP;
                    DAT_GameSynchronyState.DPLAYX_4A->EnumSessions(&description, 0,
                        OpenSHC::Synchrony::EnumSessionsCallback_addSession_async, NULL,
                        OpenSHC::DirectPlay::ESFE_ASYNC_ENUMERATION_STOP);
                    DAT_GameSynchronyState.field_0x106ee4 = 1;
                    DAT_GameCore.menuTabToSwitchTo.tabType = 0;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_LOBBY_MENU, 0);
                    OpenSHC::UI::MenuItems::LobbyMenu::InitSkirmishLobbyData();
                    Menu_LobbyMenu.clickHighlightDuration = 0;
                    DAT_GameSynchronyState.waitForMultiplayerHost();
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
                    DAT_GameSynchronyState.multiplayerJoinStep = 2;
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                }
            }

        }
    }
}
}
