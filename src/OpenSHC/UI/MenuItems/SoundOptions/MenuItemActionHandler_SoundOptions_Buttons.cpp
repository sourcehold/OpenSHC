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
                // The original tests and clears the flag with a zero it keeps in eax. A literal 0 or a plain local
                // compiles to two immediates; only a zero that lives in memory stays in a register, and the
                // parameter is such a variable because the reset arms take its address. fixme: this costs one
                // store to the parameter that the original does not have.
                clickType = (SoundMenuClickType)0;
                if (DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar != (int)clickType) {
                    DAT_MenuTextInputState::instance.DAT_SoundActiveMenuVar
                        = (OpenSHC::WindowsHelper::Enums::BOOLEnum)clickType;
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
                // the slider's maximum and minimum, which this handler does not use. One 8-byte local: as two
                // ints the two later arms get their stack slots the other way round. The reset value goes through
                // the parameter's slot, as in the original.
                int range[2];
                clickType = (SoundMenuClickType)90;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    0, 3, &range[1], &range[0], (int*)&clickType);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SFX_VOLUME: {
                int range[2];
                clickType = (SoundMenuClickType)80;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    1, 3, &range[1], &range[0], (int*)&clickType);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SPEECH_VOLUME: {
                int range[2];
                clickType = (SoundMenuClickType)85;
                MACRO_CALL(OpenSHC::UI::MenuItems::SoundOptions_Func::MenuItemActionHandler_SoundOptions_VolumeSlider)(
                    2, 3, &range[1], &range[0], (int*)&clickType);
                return;
            }
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
