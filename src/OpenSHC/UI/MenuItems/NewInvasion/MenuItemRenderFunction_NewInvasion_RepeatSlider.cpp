#include "../NewInvasion.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B96F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B9530
        void NewInvasion::MenuItemRenderFunction_NewInvasion_RepeatSlider(
            int unused, int thumbXPos, int sliderValue, int thumbWidth, BOOLEnum isDragged)
        {
            DAT_ButtonCurrentlyInteracting = FALSE;
            // -1: the plain tiled button (the slider's track)
            AlphaAndButtonSurfaceObj.renderBasicButton(-1, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            // the thumb, in another colour while dragged: x and y before the colour; in the call they lose the match
            int const thumbX = thumbXPos + DAT_ButtonX;
            int const buttonY = DAT_ButtonY;
            int color = (ushort)COL_GREYISH_YELLOW.shortValue;
            if (isDragged) {
                color = (ushort)COL_DARK_LIME.shortValue;
            }
            DAT_PencilRenderCore.drawColorBox(
                thumbX + 1, buttonY + 2, thumbX + thumbWidth - 2, buttonY + DAT_ButtonH - 4, color);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(sliderValue, DAT_ButtonW + DAT_ButtonX + 20,
                DAT_ButtonY + 6, Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
            // y before x: x first, or both written in the call, loses the match
            int const labelY = DAT_ButtonY + 6;
            int const labelX = DAT_ButtonX - 150;
            // "Repeat"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SCENARIO, 163), labelX, labelY,
                Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
        }

    }
}
}
