#include "../UnusedSiegeAttackingForceUnk.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace UnusedSiegeAttackingForceUnk {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AB680
            // FUNCTION: STRONGHOLDCRUSADER 0x004AB510
            void MenuModalRenderFunction_UnusedSiegeAttackingForce(int x, int y, int width, int height)
            {
                // "Attacking Force"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 164, x, y, width, height);
            }

        }
    }
}
}
