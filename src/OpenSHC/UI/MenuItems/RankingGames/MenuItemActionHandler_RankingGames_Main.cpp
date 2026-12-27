// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../RankingGames.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/CHAR_ARRAY_00eb9ac8.hpp"
#include "OpenSHC/Globals/DAT_00ed2788.hpp"
#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_CurrentMenuID_3.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"
#include "OpenSHC/Globals/DAT_StoredGameMode.hpp"
#include "OpenSHC/Globals/INT_00eb9b60.hpp"
#include "OpenSHC/Globals/INT_00ed3120.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb96d8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9AC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9730
        void RankingGames::MenuItemActionHandler_RankingGames_Main(int button)
        {
            // buttons -10 and -11 scroll the list, which shows 8 rows
            if (button == -10) {
                if (INT_00ed3120 > 0) {
                    --INT_00ed3120;
                }
                return;
            }
            if (button == -11) {
                if (INT_00ed3120 < INT_00eb9b60 - 8) {
                    ++INT_00ed3120;
                }
                return;
            }
            // buttons 0 to 7 are the rows: a row shows that game's end screen
            if (button < 8 && INT_00ed3120 + button < INT_00eb9b60) {
                int const game = INT_ARRAY_00eb96d8[INT_00ed3120 + button];
                DAT_GameSynchronyState.finalResults = DAT_SkMasters2Data.entries[game].results;
                DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER;
                DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER;
                if (DAT_SkMasters2Data.entries[game].aliveArray[1] != 0) {
                    // "win_screen_crusader.tgx"
                    strcpy(CHAR_ARRAY_00eb9ac8, S_WIN_SCREEN_CRUSADER_TGX_005AB024);
                    if (DAT_SkMasters2Data.entries[game].lordType != 0) {
                        // "win_screen_arab.tgx"
                        strcpy(CHAR_ARRAY_00eb9ac8, S_WIN_SCREEN_ARAB_TGX_005AB010);
                    }
                } else {
                    // "lose_screen_crusader.tgx"
                    strcpy(CHAR_ARRAY_00eb9ac8, S_LOSE_SCREEN_CRUSADER_TGX_005AAFF4);
                    if (DAT_SkMasters2Data.entries[game].lordType != 0) {
                        // "lose_screen_arab.tgx"
                        strcpy(CHAR_ARRAY_00eb9ac8, S_LOSE_SCREEN_ARAB_TGX_005AAFDC);
                    }
                }
                DAT_GameCore.skipStoreSKMasters = 1;
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
            }
            // buttons from 40 on delete the game in that row, after asking
            if (button >= 40 && INT_00ed3120 + button - 40 < INT_00eb9b60) {
                DAT_00ed2788 = INT_ARRAY_00eb96d8[INT_00ed3120 + button - 40];
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_DELETE_GAME_RECORD, FALSE);
            }
            // button 11 goes back where the rankings were opened from
            if (button == 11) {
                if (DAT_CurrentMenuID_3 == OpenSHC::UI::Enums::MVT_CRUSADE_MAP) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_MAP, 0);
                } else {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_LOBBY_MENU, 0);
                }
                DAT_GameSynchronyState.currentGameMode = DAT_StoredGameMode;
                return;
            }
            // headers 20 to 29 sort by columns 1 to 10: again on the same column turns the order round
            if (button >= 20 && button <= 29) {
                if (DAT_MissionDefinedData.sortColumn != button - 19) {
                    DAT_MissionDefinedData.sortColumn = button - 19;
                    DAT_MissionDefinedData.descending = TRUE;
                } else {
                    // (!descending: quick_diff 0.9506 -> 0.9354)
                    DAT_MissionDefinedData.descending = 1 - DAT_MissionDefinedData.descending;
                }
                OpenSHC::UI::MenuItems::RankingGames::Skirmish_PrepareLeaderboardView();
                int lastFirstRow = INT_00eb9b60 - 8;
                if (lastFirstRow < 0) {
                    lastFirstRow = 0;
                }
                if (INT_00ed3120 > lastFirstRow) {
                    INT_00ed3120 = lastFirstRow;
                }
            }
            // headers 30 and 31 turn the "Crusader Trail Only" (1) and "Custom Games Only" (2) filters on and off; 0 is
            // "All Games"
            if (button == 30) {
                if (DAT_00ed3124 != 1) {
                    DAT_00ed3124 = 1;
                } else {
                    DAT_00ed3124 = 0;
                }
            } else if (button == 31) {
                if (DAT_00ed3124 != 2) {
                    DAT_00ed3124 = 2;
                } else {
                    DAT_00ed3124 = 0;
                }
            } else {
                return;
            }
            OpenSHC::UI::MenuItems::RankingGames::Skirmish_PrepareLeaderboardView();
            int lastFirstRow = INT_00eb9b60 - 8;
            if (lastFirstRow < 0) {
                lastFirstRow = 0;
            }
            if (INT_00ed3120 > lastFirstRow) {
                INT_00ed3120 = lastFirstRow;
            }
        }

    }
}
}
