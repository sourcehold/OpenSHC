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
            // one memory variable for the toggle's zero and the reset values: the reset arms take its address, so
            // the zero stays in eax as in the original. Initialised here instead of in the toggle arm, quick_diff
            // drops 0.99 -> 0.47; the min/max pair is one 8-byte local so the reset arms get the original's slots
            int value;
            switch (clickType) {
            case OpenSHC::UI::Enums::SMCT_TOGGLE_SOUND_ACTIVEUnk:
                value = 0;
                if (DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar != value) {
                    DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar
                        = (OpenSHC::WindowsHelper::Enums::BOOLEnum)value;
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
                int range[2];
                value = 90;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    0, 3, &range[1], &range[0], &value);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SFX_VOLUME: {
                int range[2];
                value = 80;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    1, 3, &range[1], &range[0], &value);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SPEECH_VOLUME: {
                int range[2];
                value = 85;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    2, 3, &range[1], &range[0], &value);
                return;
            }
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
