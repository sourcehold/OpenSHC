#include "../DisableWeapon.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DisableWeapon {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABE50
            // FUNCTION: STRONGHOLDCRUSADER 0x004ABCE0
            void MenuModalRenderFunction_DisableWeapon(int x, int y, int width, int height)
            {
                // "Weapons"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 189, x, y, width, height);
            }

        }
    }
}
}
