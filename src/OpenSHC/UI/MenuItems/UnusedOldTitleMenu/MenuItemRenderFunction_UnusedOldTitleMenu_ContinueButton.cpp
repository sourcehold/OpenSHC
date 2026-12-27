#include "../UnusedOldTitleMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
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

        using OpenSHC::Text::TextAlignment;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042DEE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042DEB0
        void UnusedOldTitleMenu::MenuItemRenderFunction_UnusedOldTitleMenu_ContinueButton(int unused)
        {
            if (DAT_ButtonCurrentlyInteracting) {
                DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                DAT_PencilRenderCore.boxColor_0x0 = COL_BLACK.shortValue;
            } else {
                DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_000000;
                DAT_PencilRenderCore.boxColor_0x0 = COL_WHITE.shortValue;
            }
            DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                DAT_ButtonY + DAT_ButtonH, DAT_PencilRenderCore.boxColor_0x0);
            // "Continue"
            DAT_TextManagerObject.renderTextToScreen(s_Continue_005a22d8, DAT_ButtonX, DAT_ButtonY + 6,
                (TextAlignment)DAT_ButtonW, DAT_TextManagerObject.textColor, 17, FALSE, 0);
        }

    }
}
}
