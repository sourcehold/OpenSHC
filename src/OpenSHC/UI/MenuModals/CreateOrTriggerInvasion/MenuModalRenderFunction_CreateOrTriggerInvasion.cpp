#include "../CreateOrTriggerInvasion.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace CreateOrTriggerInvasion {

            // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004AC8B0
            // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004AC8B0
            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AB6B0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AB540
            void MenuModalRenderFunction_CreateOrTriggerInvasion(int x, int y, int width, int height)
            {
                // "Invasion"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 46, x, y, width, height);
            }

        }
    }
}
}
