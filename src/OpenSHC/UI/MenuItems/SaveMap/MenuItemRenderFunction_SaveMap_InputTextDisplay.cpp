#include "../SaveMap.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/RoundedBoxEdgeRoundingLevel.hpp"

#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493440
        // FUNCTION: STRONGHOLDCRUSADER 0x004932E0
        void SaveMap::MenuItemRenderFunction_SaveMap_InputTextDisplay(int unused)
        {
            DAT_PencilRenderCore.drawBoxWithRoundedEdges(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                DAT_ButtonY + DAT_ButtonH, OpenSHC::UI::Enums::RBERL_SLIGHT);
            // the cursor: a one-pixel line after the text typed so far
            int const cursorOffset = DAT_UserTextHandlerState.getTextWidthUntilCurrentCursor();
            DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 6 + cursorOffset, DAT_ButtonY + 2,
                DAT_ButtonX + 7 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
            // y, x, then the text, all before the call: x first, or all of them in the call, loses the match
            int const textY = DAT_ButtonY + 7;
            int const textX = DAT_ButtonX + 8;
            TCHAR* const text = DAT_UserTextHandlerState.getCurrentText();
            DAT_TextManagerObject.renderInGameTextWithShadow(
                text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 0, 18, FALSE, 0);
        }

    }
}
}
