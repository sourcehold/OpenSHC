#include "../DebugDataMapData.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"

#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataMapData {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAC90
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAB20
            void MenuModalRenderFunction_DebugDataMapData(int x, int y, int width, int height)
            {
                DAT_WildlifeState.renderDebugDataMapData(x, y, width, height);
            }

        }
    }
}
}
