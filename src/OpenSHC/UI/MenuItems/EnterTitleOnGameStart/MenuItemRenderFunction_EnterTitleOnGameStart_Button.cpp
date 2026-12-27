#include "../EnterTitleOnGameStart.func.hpp"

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
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491DB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00491C50
        void EnterTitleOnGameStart::MenuItemRenderFunction_EnterTitleOnGameStart_Button(int textIndex)
        {
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            // the position in each path, which MSVC hoists the way the original does (above the if: 100.0% -> 97.7%)
            if (!DAT_ButtonCurrentlyInteracting) {
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                int const textY = DAT_ButtonY + 7;
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, textIndex),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                return;
            }
            int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
            int const textY = DAT_ButtonY + 7;
            DAT_TextManagerObject.renderInGameTextWithShadow(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, textIndex),
                textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 18, FALSE, 0);
        }

    }
}
}
