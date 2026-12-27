#include "../HistoricMissionSelect.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/BOOL_CurrentMenuClickState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/INT_00b96100.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426BA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00426B80
        void HistoricMissionSelect::MenuItemActionHandler_HistoricMissionSelect_General(int button)
        {
            if (DAT_MenuTextInputState.currentModalDialog == OpenSHC::UI::Enums::MMT_NO_MENU
                && DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                // a sparse switch; the original lays its arms out default, 20, 18, 13
                switch (button) {
                default: {
                    BOOL_CurrentMenuClickState = FALSE;
                    DAT_GameCore.missionNumber1to20 = INT_00b96100 - button - 1;
                    DWORD const clickTime = timeGetTime();
                    if (DAT_GameCore.missionNumber1to20 != DAT_MenuTextInputState.lastClickedListIndex
                        || (int)(clickTime - DAT_MenuTextInputState.lastListClickTime) >= 500) {
                        DAT_MenuTextInputState.lastClickedListIndex = DAT_GameCore.missionNumber1to20;
                        DAT_MenuTextInputState.lastListClickTime = clickTime;
                        return;
                    }
                    // the original shares this tail with case 13; writing it out twice adds 9 instructions
                    goto startMission;
                }
                case 20:
                    ++DAT_GameState.mapAndTime.difficulty;
                    // >= 4, not > 3 (> 3: quick_diff 0.9111 -> 0.8667)
                    if (DAT_GameState.mapAndTime.difficulty >= 4) {
                        DAT_GameState.mapAndTime.difficulty = 0;
                    }
                    return;
                case 18:
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_HISTORIC_CAMPAIGN_SELECT, 0);
                    return;
                case 13:
                startMission:
                    --DAT_GameCore.missionNumber1to20;
                    DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_CAMPAIGN_MISSION;
                    DAT_GameCore.isMissionSelectedFromMenu = 1;
                    DAT_GameCore.incrementMissionProgress();
                    return;
                }
            }
        }

    }
}
}
