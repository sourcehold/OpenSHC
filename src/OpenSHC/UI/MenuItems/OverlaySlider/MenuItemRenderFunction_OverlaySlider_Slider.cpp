#include "../OverlaySlider.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AA970
        // FUNCTION: STRONGHOLDCRUSADER 0x004AA800
        void OverlaySlider::MenuItemRenderFunction_OverlaySlider_Slider(
            int slider, int thumbYPos, int value, int thumbHeight, BOOL isDragged)
        {
            DAT_PencilRenderCore.drawBlendedBlackBox(
                DAT_ButtonX, DAT_ButtonY, DAT_ButtonX + DAT_ButtonW, DAT_ButtonY + DAT_ButtonH, 12);
            // the slider's title, drawn under the thumb
            if (DAT_MenuModalComposition2.textGroup >= 0) {
                // the title's position in locals, y first, as the original reads it
                int const textY = DAT_ButtonY + 4;
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        (OpenSHC::DE::SHCDE::eTextSections)DAT_MenuModalComposition2.textGroup,
                        DAT_MenuModalComposition2.textIndex),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
            }
            if (!isDragged) {
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + thumbYPos, DAT_ButtonY,
                    DAT_ButtonX + thumbYPos + thumbHeight, DAT_ButtonY + DAT_ButtonH, COL_GREYISH_YELLOW.shortValue);
            } else {
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + thumbYPos, DAT_ButtonY,
                    DAT_ButtonX + thumbYPos + thumbHeight, DAT_ButtonY + DAT_ButtonH, COL_DARK_LIME.shortValue);
            }
            // a thumb as wide as the slider covers the title, so it is drawn again over it
            if (thumbHeight == DAT_ButtonW && DAT_MenuModalComposition2.textGroup >= 0) {
                // the title's position in locals, y first, as the original reads it
                int const textY = DAT_ButtonY + 4;
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        (OpenSHC::DE::SHCDE::eTextSections)DAT_MenuModalComposition2.textGroup,
                        DAT_MenuModalComposition2.textIndex),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
            }
        }

    }
}
}
