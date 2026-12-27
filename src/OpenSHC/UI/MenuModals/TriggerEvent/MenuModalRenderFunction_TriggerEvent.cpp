#include "../TriggerEvent.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace TriggerEvent {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC3C0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AC250
            void MenuModalRenderFunction_TriggerEvent(int x, int y, int width, int height)
            {
                // "Events"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 23, x, y, width, height);
            }

        }
    }
}
}
