#include "../SoundOptions.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004927F0
        // FUNCTION: STRONGHOLDCRUSADER 0x00492690
        void SoundOptions::MenuItemRenderFunction_SoundOptions_Buttons(int button)
        {
            if (button == -10) {
                // "Genie Speech"
                // one call per path, which MSVC merges (one call with text and colour locals: 100.0% -> 64.1%)
                if (!DAT_ButtonCurrentlyInteracting) {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    // y before x: that schedules the + 7 as the original does (x first: quick_diff 0.9325 -> 0.8773)
                    int const textY = DAT_ButtonY + 7;
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_MISC, 12),
                        textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                    return;
                }
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                int const textY = DAT_ButtonY + 7;
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_MISC, 12),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                return;
            }
            if (button <= -2 && button != -5) {
                // the other negative buttons: the button alone
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                return;
            }
            if (button >= 0) {
                if (button >= 35 && button <= 37) {
                    // "Music Volume", "FX Volume" and "Speech Volume" are labels, never drawn hovered
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button,
                        DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                    return;
                }
                if (!DAT_ButtonCurrentlyInteracting) {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button,
                        DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE);
                    return;
                }
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button,
                    DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                return;
            }
            // buttons -1 and -5 show the sound and the genie speech setting: text 13 "On" or 14 "Off"
            int setting;
            // a switch, as the binary tests both values (if/else on -5: quick_diff 0.9325 -> 0.9164)
            switch (button) {
            case -1:
                setting = DAT_MenuTextInputState.DAT_SoundActiveMenuVar;
                break;
            case -5:
                setting = DAT_MenuTextInputState.DAT_GenieVoiceActiveMenuVar;
                break;
            default:
                // never taken: only -1 and -5 get here
                return;
            }
            int textIndex;
            // a switch (an if chain: quick_diff 0.9325 -> 0.9018)
            switch (setting) {
            case 1:
                textIndex = 13;
                break;
            case 0:
                textIndex = 14;
                break;
            default:
                // a value other than 0 or 1 shows nothing
                return;
            }
            int const textY = DAT_ButtonY + 7;
            int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, textIndex),
                textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
        }

    }
}
}
