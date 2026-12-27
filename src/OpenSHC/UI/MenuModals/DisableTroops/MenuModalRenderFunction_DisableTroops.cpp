#include "../DisableTroops.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DisableTroops {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABE20
            // FUNCTION: STRONGHOLDCRUSADER 0x004ABCB0
            void MenuModalRenderFunction_DisableTroops(int x, int y, int width, int height)
            {
                // "Troops"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 188, x, y, width, height);
            }

        }
    }
}
}
