#include "../OptionsMenu.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493D30
        // FUNCTION: STRONGHOLDCRUSADER 0x00493BD0
        void OptionsMenu::MenuItemActionHandler_OptionsMenu_SubOptionsButtons(int button)
        {
            switch (button) {
            case 25:
                DAT_MenuTextInputState.pendingGameSpeedLevel = DAT_GameCore.gameSpeedLevel;
                DAT_MenuTextInputState.pendingSettingBubbleHelp = DAT_GameCore.settingBubbleHelp;
                DAT_MenuTextInputState.pendingUnusedOption1 = DAT_GameCore.unusedOption1;
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_GAMEPLAY_OPTIONS);
                return;
            case 4:
                DAT_MenuTextInputState.menuCurrentlySelectedResolution = DAT_WindowAndDirectDraw.currentGameResolution;
                DAT_MenuTextInputState.pendingZoomedOut = DAT_ViewportRenderState.viewportState.isZoomedOut;
                DAT_MenuTextInputState.menuScrollSpeedSetting = DAT_ScrollingHandler.scrollSpeedSetting_0x38;
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_VIDEO_OPTIONS);
                DAT_MenuTextInputState.menuCursorType = DAT_MouseState.cursorType;
                return;
            case 5:
                DAT_MenuTextInputState.DAT_GenieVoiceActiveMenuVar = DAT_GameCore.genieVoiceActive;
                DAT_MenuTextInputState.DAT_SoundActiveMenuVar = (BOOLEnum)DAT_SoundSystemState.isSoundEnabled;
                DAT_MenuTextInputState.pendingStreamVolume0 = DAT_SoundSystemState.streamVolume[0];
                DAT_MenuTextInputState.pendingStreamVolume1 = DAT_SoundSystemState.streamVolume[1];
                DAT_MenuTextInputState.pendingStreamVolume3 = DAT_SoundSystemState.streamVolume[3];
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_SOUND_OPTIONS);
                return;
            case 45:
                DAT_UserTextHandlerState.allowUserTextInput = FALSE;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_ZERO);
                DAT_UserTextHandlerState.moveCursorToEnd();
                DAT_UserTextHandlerState.allowUserTextInput = TRUE;
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_IDENTITY_OPTIONS);
                return;
            case 6:
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_NETWORK_OPTIONS);
                return;
            case 17:
                DAT_MenuTextInputState.popModalDialog();
                return;
            }
        }

    }
}
}
