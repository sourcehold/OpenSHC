#include "../CrusadeMap.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_SkirmishTrailRelated1.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00ed2bdc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9180
        // FUNCTION: STRONGHOLDCRUSADER 0x004D8DF0
        void CrusadeMap::MenuItemRenderFunction_General_CrusadeMapAndEndscreen(int button)
        {
            if (button == 1000) {
                // the skip-mission button, with the number of skips (chickens) left
                // cleared, then set when hovered (a copy of the hover flag: quick_diff 0.9464 -> 0.8000)
                INT_00ed2bdc = FALSE;
                if (DAT_ButtonCurrentlyInteracting) {
                    INT_00ed2bdc = TRUE;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                DAT_TextManagerObject.renderNumberWithShadow(DAT_SkirmishTrailRelated1, DAT_ButtonX + 53,
                    DAT_ButtonY + 98, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 15, FALSE,
                    0);
                if (!INT_00ed2bdc) {
                    return;
                }
                // hovered: a caption 400 and 583 pixels in from the menu's corner; the count is compared signed
                // y then x, before the test (x first: quick_diff 0.9464 -> 0.8750)
                int const textY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 583;
                int const textX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // one call per caption, merged but for the index (an index local: quick_diff 0.9464 -> 0.8468)
                if (DAT_SkirmishTrailRelated1 > 0) {
                    // "Skip Current Mission"
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_CHEATS, 0), textX,
                        textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    return;
                }
                // "No Chickens Left"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_CHEATS, 1), textX,
                    textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                return;
            }
            if (button == 10 || button == 11 || button == 99) {
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }
        }

    }
}
}
