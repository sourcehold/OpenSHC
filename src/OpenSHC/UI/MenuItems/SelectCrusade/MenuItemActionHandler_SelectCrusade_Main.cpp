// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SelectCrusade.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/Menu_LobbyMenu.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0042BF00
        void SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(int buttonID)
        {
            if (buttonID == -1) {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 0);
                return;
            }
            if (buttonID != 1 && buttonID != 3 && buttonID != 4) {
                if (buttonID != 2) {
                    return;
                }
                // button 2: custom skirmish
                DAT_GameCore.isSkirmishTrail = FALSE;
                DAT_GameSynchronyState.field_0x106ee4 = 1;
                DAT_GameCore.menuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_NONE;
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_LOBBY_MENU, 0);
                OpenSHC::UI::MenuItems::LobbyMenu::InitSkirmishLobbyData();
                Menu_LobbyMenu.clickHighlightDuration = 0;
                DAT_GameSynchronyState.setupSkirmishLobby();
                DAT_GameSynchronyState.isHost = TRUE;
                DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER;
                DAT_GameSynchronyState.DPLAYX_ReceivedPlayerID = 1;
                DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER;
#ifdef UNICODE
                // fixme: memset takes bytes, but the language versions pass the count of characters, so only the first
                // half of each name is cleared
                for (int i = 0; i < 9; ++i) {
                    OpenSHC::OS::_memset(DAT_GameSynchronyState.DAT_PlayerNames[i], 0,
                        TCHAR_COUNT(sizeof(DAT_GameSynchronyState.DAT_PlayerNames[i])));
                }
#else
                OpenSHC::OS::_memset(
                    DAT_GameSynchronyState.DAT_PlayerNames, 0, sizeof(DAT_GameSynchronyState.DAT_PlayerNames));
#endif
                // the player's name
                _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[1], DAT_UserTextHandlerState.getTextArrayPointer(0));
                DAT_GameSynchronyState.currentPlayerSlotID = 0;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
                for (int slot = 0; slot < countof(DAT_GameSynchronyState.isPlayerReady); ++slot) {
                    DAT_GameSynchronyState.isPlayerReady[slot] = 1;
                }
                return;
            }
            DAT_GameCore.gameSuspended = 0;
            if (buttonID == 4) {
                DAT_GameCore.currentTrailType = OpenSHC::Game::TT_EXTREME;
            } else if (buttonID == 3) {
                DAT_GameCore.currentTrailType = OpenSHC::Game::TT_WARCHEST;
            } else {
                DAT_GameCore.currentTrailType = OpenSHC::Game::TT_FIRST_EDITION;
            }
            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_MAP, 0);
        }

    }
}
}
