#include "../SoundOptions.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/UI/MenuItems/SoundOptions.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/Enums/SoundMenuClickType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::UI::Enums::SoundMenuClickType;

        // FUNCTION: STRONGHOLDCRUSADER 0x004940B0
        void SoundOptions::MenuItemActionHandler_SoundOptions_Buttons(SoundMenuClickType clickType, ...)
        {
            switch (clickType) {
            case OpenSHC::UI::Enums::SMCT_TOGGLE_SOUND_ACTIVEUnk:
                if (DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar) {
                    DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar = FALSE;
                    MACRO_CALL_MEMBER(OpenSHC::Audio::MSS::SoundSystem_Func::deactivateSoundFromMenuFuncUnk,
                        DAT_SoundSystemState::ptr)();
                    return;
                }
                DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar = TRUE;
                MACRO_CALL_MEMBER(
                    OpenSHC::Audio::MSS::SoundSystem_Func::activateSoundFromMenuFuncUnk, DAT_SoundSystemState::ptr)();
                return;
            case OpenSHC::UI::Enums::SMCT_TOGGLE_GENIE: {
                OpenSHC::WindowsHelper::Enums::BOOLEnum genieVoiceActive = FALSE;
                if (!DAT_MenuTextInputState::instance.DAT_GenieVoiceActiveMenuVar) {
                    genieVoiceActive = TRUE;
                }
                DAT_MenuTextInputState::instance.DAT_GenieVoiceActiveMenuVar = genieVoiceActive;
                DAT_GameCore::instance.genieVoiceActive = genieVoiceActive;
                return;
            }
            case OpenSHC::UI::Enums::SMCT_SOUND_MENU_RETURNUnk:
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::popModalDialog, DAT_MenuTextInputState::ptr)();
                return;
            case OpenSHC::UI::Enums::SMCT_RESET_MUSIC_VOLUME: {
                int maxValue;
                int minValue;
                int currentValue = 90;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    0, 3, &minValue, &maxValue, &currentValue);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SFX_VOLUME: {
                int maxValue;
                int minValue;
                int currentValue = 80;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    1, 3, &minValue, &maxValue, &currentValue);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SPEECH_VOLUME: {
                int maxValue;
                int minValue;
                int currentValue = 85;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    2, 3, &minValue, &maxValue, &currentValue);
                return;
            }
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
