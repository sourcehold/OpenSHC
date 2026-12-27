#include "../StartGoods.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace StartGoods {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AB650
            // FUNCTION: STRONGHOLDCRUSADER 0x004AB4E0
            void MenuModalRenderFunction_StartGoods(int x, int y, int width, int height)
            {
                // "Start Goods"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 41, x, y, width, height);
            }

        }
    }
}
}
