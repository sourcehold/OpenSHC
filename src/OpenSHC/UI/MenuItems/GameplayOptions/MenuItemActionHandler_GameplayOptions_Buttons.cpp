#include "../GameplayOptions.func.hpp"

#include "OpenSHC/UI/MenuTextInputState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493EE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00493D80
        void GameplayOptions::MenuItemActionHandler_GameplayOptions_Buttons(int button)
        {
            switch (button) {
            case 33:
                // "Bubble Help"
                DAT_MenuTextInputState.pendingSettingBubbleHelp ^= 1;
                return;
            case 52:
                // "Extreme Scoring"
                DAT_MenuTextInputState.pendingUnusedOption1 = !DAT_MenuTextInputState.pendingUnusedOption1;
                return;
            case 18:
                // "Apply": the pending settings go to the game, then the dialog closes as with "Back"
                DAT_GameCore.gameSpeedLevel = DAT_MenuTextInputState.pendingGameSpeedLevel;
                DAT_GameCore.settingBubbleHelp = DAT_MenuTextInputState.pendingSettingBubbleHelp;
                DAT_GameCore.unusedOption1 = DAT_MenuTextInputState.pendingUnusedOption1;
                // falls through
            case 17:
                // "Back"
                DAT_MenuTextInputState.popModalDialog();
                return;
            }
        }

    }
}
}
