#include "../UnusedCreateTimedMessageEvent.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AB6E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AB570
        void UnusedCreateTimedMessageEvent::MenuModalRenderFunction_UnusedCreateTimedMessageEvent(
            int x, int y, int width, int height)
        {
            // "Message"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 47, x, y, width, height);
            int rightColumnX = x + 690;
            int y1 = y + 265;
            int y2 = y + 444;
            int x2 = rightColumnX + 1;
            int x1 = x + 189;
            DAT_PencilRenderCore.drawLine(x1, y1 - 1, x2, y1 - 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y2 + 1, x2, y2 + 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(rightColumnX - 20, y1 + 20, x2, y1 + 20, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y1, x1, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x2, y1, x2, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(
                rightColumnX - 20, y1, rightColumnX - 20, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(
                rightColumnX - 19, y2 - 20, rightColumnX, y2 - 20, COL_VERY_SOFT_YELLOW.shortValue);
        }

    }
}
}
