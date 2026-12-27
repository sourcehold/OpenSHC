#include "../DebugDataSplitInfo.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataSplitInfo {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAC70
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAB00
            void MenuModalRenderFunction_DebugDataSplitInfo(int x, int y, int width, int height)
            {
                DAT_GameSynchronyState.renderDebugDataSplitInfo(x, y, width, height);
            }

        }
    }
}
}
