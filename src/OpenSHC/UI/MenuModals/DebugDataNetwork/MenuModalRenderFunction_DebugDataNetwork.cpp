#include "../DebugDataNetwork.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataNetwork {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAC50
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAAE0
            void MenuModalRenderFunction_DebugDataNetwork(int x, int y, int width, int height)
            {
                DAT_GameSynchronyState.renderDebugDataNetwork(x, y, width, height);
            }

        }
    }
}
}
