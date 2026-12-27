#include "../DebugDataUnitData.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataUnitData {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AABF0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAA80
            void MenuModalRenderFunction_DebugDataUnitData(int x, int y, int width, int height)
            {
                DAT_UnitsState.renderDebugDataUnitData(x, y, width, height);
            }

        }
    }
}
}
