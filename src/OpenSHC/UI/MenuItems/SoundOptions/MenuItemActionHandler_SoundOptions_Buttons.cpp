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
                if (DAT_MenuTextInputState.DAT_SoundActiveMenuVar) {
                    DAT_MenuTextInputState.DAT_SoundActiveMenuVar = FALSE;
                    DAT_SoundSystemState.deactivateSoundFromMenuFuncUnk();
                    return;
                }
                DAT_MenuTextInputState.DAT_SoundActiveMenuVar = TRUE;
                DAT_SoundSystemState.activateSoundFromMenuFuncUnk();
                return;
            case OpenSHC::UI::Enums::SMCT_TOGGLE_GENIE:
                if (!DAT_MenuTextInputState.DAT_GenieVoiceActiveMenuVar) {
                    DAT_MenuTextInputState.DAT_GenieVoiceActiveMenuVar = TRUE;
                    DAT_GameCore.genieVoiceActive = TRUE;
                } else {
                    DAT_MenuTextInputState.DAT_GenieVoiceActiveMenuVar = FALSE;
                    DAT_GameCore.genieVoiceActive = FALSE;
                }
                return;
            case OpenSHC::UI::Enums::SMCT_SOUND_MENU_RETURNUnk:
                DAT_MenuTextInputState.popModalDialog();
                return;
            case OpenSHC::UI::Enums::SMCT_RESET_MUSIC_VOLUME: {
                int range[2];
                int value = 90;
                OpenSHC::UI::MenuItems::SoundOptions::MenuItemActionHandler_SoundOptions_VolumeSlider(
                    0, 3, &range[1], &range[0], &value);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SFX_VOLUME: {
                int range[2];
                int value = 80;
                OpenSHC::UI::MenuItems::SoundOptions::MenuItemActionHandler_SoundOptions_VolumeSlider(
                    1, 3, &range[1], &range[0], &value);
                return;
            }
            case OpenSHC::UI::Enums::SMCT_RESET_SPEECH_VOLUME: {
                int range[2];
                int value = 85;
                OpenSHC::UI::MenuItems::SoundOptions::MenuItemActionHandler_SoundOptions_VolumeSlider(
                    2, 3, &range[1], &range[0], &value);
                return;
            }
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
