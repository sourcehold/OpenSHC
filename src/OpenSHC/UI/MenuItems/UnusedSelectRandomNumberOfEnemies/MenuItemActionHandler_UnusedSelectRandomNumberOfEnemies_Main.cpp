// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../UnusedSelectRandomNumberOfEnemies.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/Menu_LobbyMenu.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0042BA50
        void UnusedSelectRandomNumberOfEnemies::MenuItemActionHandler_UnusedSelectRandomNumberOfEnemies_Main(
            int enemyCount)
        {
            // a single-player skirmish lobby with the player in slot 1 and enemyCount random AI lords after it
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
            _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[1],
                DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_ZERO));
            DAT_GameSynchronyState.currentPlayerSlotID = 0;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
            for (int slot = 0; slot < countof(DAT_GameSynchronyState.isPlayerReady); ++slot) {
                DAT_GameSynchronyState.isPlayerReady[slot] = 1;
            }
            // enemy + 1 written out each time (a slot local: quick_diff 0.9861 -> 0.6207)
            for (int enemy = 1; enemy <= enemyCount; ++enemy) {
                DAT_GameSynchronyState.currentAIArray[enemy + 1]
                    = SEC_RNG.currentNumber1 % DAT_GameCore.numberOfAIsWithAIV + 1;
                SEC_RNG.nextRandomNumber1();
                OpenSHC::UI::MenuItems::LobbyMenu::ResetAiVariationArrayValue(enemy + 1);
                DAT_GameSynchronyState.isPlayerReady[enemy + 1] = 1;
            }
        }

    }
}
}
