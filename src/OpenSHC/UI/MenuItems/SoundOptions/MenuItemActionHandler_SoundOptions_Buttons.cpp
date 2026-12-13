#include "../SoundOptions.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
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
            // constants in the genie arm and one 8-byte min/max local per reset arm (a shared local adds a store)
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
            case OpenSHC::UI::Enums::SMCT_TOGGLE_GENIE:
                if (!DAT_MenuTextInputState::instance.DAT_GenieVoiceActiveMenuVar) {
                    DAT_MenuTextInputState::instance.DAT_GenieVoiceActiveMenuVar = TRUE;
                    DAT_GameCore::instance.genieVoiceActive = TRUE;
                } else {
                    DAT_MenuTextInputState::instance.DAT_GenieVoiceActiveMenuVar = FALSE;
                    DAT_GameCore::instance.genieVoiceActive = FALSE;
                }
                return;
            case OpenSHC::UI::Enums::SMCT_SOUND_MENU_RETURNUnk:
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::popModalDialog, DAT_MenuTextInputState::ptr)();
                return;
            case OpenSHC::UI::Enums::SMCT_RESET_MUSIC_VOLUME: {
                int range[2];
                int value = 90;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    0, 3, &range[1], &range[0], &value);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SFX_VOLUME: {
                int range[2];
                int value = 80;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    1, 3, &range[1], &range[0], &value);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SPEECH_VOLUME: {
                int range[2];
                int value = 85;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    2, 3, &range[1], &range[0], &value);
                return;
            }
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
