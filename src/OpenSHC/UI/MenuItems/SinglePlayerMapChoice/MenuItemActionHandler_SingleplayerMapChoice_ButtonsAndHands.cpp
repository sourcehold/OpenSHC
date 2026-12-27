#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_00b960f4.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SH1_SiegeAdvancedMode.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"
#include "OpenSHC/Globals/INT_00b95b74.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042D670
        // FUNCTION: STRONGHOLDCRUSADER 0x0042D640
        void SinglePlayerMapChoice::MenuItemActionHandler_SingleplayerMapChoice_ButtonsAndHands(int button)
        {
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
                return;
            }
            DAT_StopHandlingMenuItems = 0;
            // the cases in the original's block order
            switch (button) {
            case -1000:
            case 2:
                // back
                if (DAT_MapMissionType == 0) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAIN_MENU, 10000);
                } else {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CUSTOM_SCENARIOS, 10000);
                }
                DWORD_00b95b1c = timeGetTime();
                DAT_00b960dc = 1;
                DAT_MouseState.resetMouseButtonStates();
                return;
            case -101: {
                // map description scroll down
                int const limit = INT_00b95b74 - 204;
                if (DAT_00b960f4 >= limit) {
                    return;
                }
                DAT_00b960f4 += 14;
                if (DAT_00b960f4 > limit) {
                    DAT_00b960f4 = limit;
                }
                return;
            }
            case -1100:
            case 65: {
                // start the game
                // the offset through a pointer: that way the relative selection is read first, for the match
                OpenSHC::Synchrony::GameSynchronyState* const sync = &DAT_GameSynchronyState;
                if (sync->DAT_MapSelectionScrollOffset + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected < 0) {
                    return;
                }
                if (DAT_MapMissionType == 0 || DAT_MapMissionType == 3) {
                    DAT_GameState.mapAndTime.difficulty = 1;
                }
                OpenSHC::UI::Actions::LaunchSinglePlayerMapGame(0);
                return;
            }
            case 66:
                // castle builder and landscape mode
                if (DAT_MapMissionType != 0) {
                    DAT_GameSynchronyState.reparseMaps = TRUE;
                    DAT_GameSynchronyState.currentPlayerSlotID = 1;
                    DAT_MapMissionType = 0;
                }
                return;
            case 67:
                // mission type 1
                if (DAT_MapMissionType != 1) {
                    DAT_GameSynchronyState.reparseMaps = TRUE;
                    DAT_GameSynchronyState.currentPlayerSlotID = 1;
                    DAT_MapMissionType = 1;
                }
                return;
            case 68:
                // siege mode
                if (DAT_MapMissionType != 2) {
                    DAT_GameSynchronyState.reparseMaps = TRUE;
                    DAT_MapMissionType = 2;
                }
                return;
            case 76:
                // mission type 3
                if (DAT_MapMissionType != 3) {
                    DAT_GameSynchronyState.reparseMaps = TRUE;
                    DAT_GameSynchronyState.currentPlayerSlotID = 1;
                    DAT_MapMissionType = 3;
                }
                return;
            case 69:
                // difficulty
                if (DAT_GameCore.mapU4Int1_2 == 0 && DAT_MapMissionType != 0) {
                    ++DAT_GameState.mapAndTime.difficulty;
                    if (DAT_GameState.mapAndTime.difficulty >= 4) {
                        DAT_GameState.mapAndTime.difficulty = 0;
                    }
                    OpenSHC::UI::MenuItems::SinglePlayerMapChoice::LoadSiegeArmyForDifficulty(
                        DAT_GameState.mapAndTime.difficulty);
                }
                return;
            case 74:
                // advanced siege, for the defender
                if (DAT_GameCore.mapU4Int1_2 == 0 && DAT_MapMissionType == 2
                    && DAT_GameSynchronyState.currentPlayerSlotID == 2) {
                    DAT_SH1_SiegeAdvancedMode ^= 1;
                }
                return;
            case 77:
                // "Attacking" or "Defending"
                if (DAT_MapMissionType == 2 && DAT_GameCore.mapU4Int1_2 == 0) {
                    if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                        DAT_GameSynchronyState.currentPlayerSlotID = 2;
                        return;
                    }
                    DAT_GameSynchronyState.currentPlayerSlotID = 1;
                    DAT_SH1_SiegeAdvancedMode = 0;
                }
                return;
            case -10:
                // map list scroll up
                if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset > 0) {
                    --DAT_GameSynchronyState.DAT_MapSelectionScrollOffset;
                    OpenSHC::UI::MenuItems::SinglePlayerMapChoice::MenuItemActionHandler_SingleplayerMapChoice_MapTable(
                        DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
                }
                return;
            case -11:
                // map list scroll down
                if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                    < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 13) {
                    ++DAT_GameSynchronyState.DAT_MapSelectionScrollOffset;
                    OpenSHC::UI::MenuItems::SinglePlayerMapChoice::MenuItemActionHandler_SingleplayerMapChoice_MapTable(
                        DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
                }
                return;
            case -100:
                // map description scroll up
                DAT_00b960f4 -= 14;
                if (DAT_00b960f4 < 0) {
                    DAT_00b960f4 = 0;
                }
                return;
            }
        }

    }
}
}
