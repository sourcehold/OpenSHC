#include "../UnusedChooseMessageBox.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AB5D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AB460
        void UnusedChooseMessageBox::MenuModalRenderFunction_UnusedChooseMessageBox(int x, int y, int width, int height)
        {
            // "Select Message"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 40, x, y, width, height);
            DAT_PencilRenderCore.dimBox(x + 25, y + 100, x + 595, y + 370);
        }

    }
}
}
