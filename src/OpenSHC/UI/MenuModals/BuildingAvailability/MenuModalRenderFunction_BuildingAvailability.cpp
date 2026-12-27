#include "../BuildingAvailability.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABD10
        // FUNCTION: STRONGHOLDCRUSADER 0x004ABBA0
        void BuildingAvailability::MenuModalRenderFunction_BuildingAvailability(int x, int y, int width, int height)
        {
            // "Building Availability"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 171, x, y, width, height);
            int rightColumnX = x + 598;
            int y1 = y + 82;
            int y2 = y + 461;
            int x2 = rightColumnX + 1;
            int x1 = x + 117;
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
