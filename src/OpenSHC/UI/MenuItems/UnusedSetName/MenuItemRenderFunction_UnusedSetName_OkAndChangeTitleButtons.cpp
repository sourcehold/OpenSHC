#include "../UnusedSetName.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426800
        // FUNCTION: STRONGHOLDCRUSADER 0x00426750
        void UnusedSetName::MenuItemRenderFunction_UnusedSetName_OkAndChangeTitleButtons(int button)
        {
            DAT_ButtonUnknownZero = TRUE;
            // == TRUE: the original tests for 1 and then for 0 (a truthiness test: 100.0% -> 85.4%)
            // "OK" is hidden while a title is set, "Change Your Title, Lord?" while one is typed in
            if ((DAT_GameCore.isNameEntryActive == TRUE && button == 8)
                || (!DAT_GameCore.isNameEntryActive && button == 25)) {
                return;
            }
            DAT_ButtonUnknownZero = FALSE;
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            // one call and position per path, which MSVC merges (position above the if: 100.0% -> 97.7%)
            if (!DAT_ButtonCurrentlyInteracting) {
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                int const textY = DAT_ButtonY + 6;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, button),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 17, FALSE, 0);
                return;
            }
            int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
            int const textY = DAT_ButtonY + 6;
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, button), textX,
                textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
        }

    }
}
}
