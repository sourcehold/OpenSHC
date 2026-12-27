#include "../DebugDataZoneDataUnk.func.hpp"

#include "OpenSHC/Map/Units/TroopValueState.func.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataZoneDataUnk {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAC10
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAAA0
            void MenuModalRenderFunction_DebugDataAttackInfo(int x, int y, int width, int height)
            {
                DAT_TroopValueState.renderAttackInfoDebugOverlay(x, y, width, height);
            }

        }
    }
}
}
