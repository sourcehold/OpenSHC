#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D0B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047CEE0
        void ChooseNetworkServiceProvider::MenuItemRenderFunction_ChooseNetworkServiceProvider_InputLabels(int textID)
        {
            // the label's height, so that its last line ends 3 pixels above the button's bottom edge
            int const textHeight = DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, textID),
                0, 0, 400, 0, 0, 1);
            int const textY = DAT_ButtonY + DAT_ButtonH - textHeight - 3;
            DAT_TextManagerObject.renderMultilineText(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                          OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, textID),
                DAT_ButtonX, textY, 400, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
        }

    }
}
}
