#include "../UnusedWinCondition.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Rendering::Colors::BGR24;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAAE0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AA970
        void UnusedWinCondition::MenuItemRenderFunction_UnusedWinCondition_Options(int value)
        {
            // only the dialog's options, as its handler does
            if (value >= (int)DAT_MenuModalComposition1.optionCount) {
                return;
            }
            // set in each branch (a default overridden when hovered: quick_diff 0.9531 -> 0.9449)
            BGR24 color;
            // the black box in each branch, which MSVC merges (one after the if: quick_diff 0.9531 -> 0.8906)
            if (DAT_ButtonCurrentlyInteracting) {
                color = OpenSHC::Rendering::Colors::COL_CCFAFF;
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonY + DAT_ButtonH, COL_GREYISH_YELLOW.shortValue);
                DAT_PencilRenderCore.drawBlendedBlackBox(
                    DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX, DAT_ButtonY + DAT_ButtonH, 12);
            } else {
                color = OpenSHC::Rendering::Colors::COL_C2F0EB;
                DAT_PencilRenderCore.drawBlendedBlackBox(
                    DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX, DAT_ButtonY + DAT_ButtonH, 12);
            }
            // x as a local, y in the call (both as locals: quick_diff 0.9531 -> 0.8906; neither: 0.8281)
            int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    (OpenSHC::DE::SHCDE::eTextSections)DAT_MenuModalComposition1.textGroup,
                    DAT_MenuModalComposition1.textIndex + value),
                textX, DAT_ButtonY + 8, OpenSHC::Text::TTA_CENTER, color, 19, FALSE, 0);
        }

    }
}
}
