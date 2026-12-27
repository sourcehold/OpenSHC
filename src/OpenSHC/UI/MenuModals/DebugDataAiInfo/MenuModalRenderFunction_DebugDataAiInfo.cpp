#include "../DebugDataAiInfo.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataAiInfo {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AABD0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAA60
            void MenuModalRenderFunction_DebugDataAiInfo(int x, int y, int width, int height)
            {
                DAT_AICState.renderDebugDataAiInfo(x, y, width, height);
            }

        }
    }
}
}
