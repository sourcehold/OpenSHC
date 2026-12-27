#include "../UnusedSetName.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/RoundedBoxEdgeRoundingLevel.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426790
        // FUNCTION: STRONGHOLDCRUSADER 0x004266E0
        void UnusedSetName::MenuModalRenderFunction_UnusedSetName(int x, int y, int width, int height)
        {
            // a 400 pixel wide title box in the middle of the dialog
            int const margin = (width - 400) / 2;
            DAT_PencilRenderCore.drawBoxWithRoundedEdges(
                margin + x, y + 10, x - margin + width, y + 60, OpenSHC::UI::Enums::RBERL_STRONG);
            // "Enter Your Title"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 6),
                width / 2 + x, y + 15, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 15, FALSE, 0);
        }

    }
}
}
