#include "../DebugDataMousePointing.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataMousePointing {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAC30
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAAC0
            void MenuModalRenderFunction_DebugDataMousePointing(int x, int y, int width, int height)
            {
                DAT_ViewportRenderState.renderDebugDataMousePointing(x, y, width, height);
            }

        }
    }
}
}
