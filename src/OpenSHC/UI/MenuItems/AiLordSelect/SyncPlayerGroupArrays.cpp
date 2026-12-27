#include "../AiLordSelect.func.hpp"

#include "OpenSHC/Globals/DAT_00df423c.hpp"
#include "OpenSHC/Globals/DAT_00df4240.hpp"
#include "OpenSHC/Globals/DAT_00df4288.hpp"
#include "OpenSHC/Globals/DAT_00df4298.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AEB80
        // FUNCTION: STRONGHOLDCRUSADER 0x004AEA10
        void AiLordSelect::SyncPlayerGroupArrays()
        {
            DAT_00df423c = 0;
            DAT_00df4288 = 0;
            memcpy(DAT_GameSynchronyState.savedPlayerGroupArray, DAT_GameSynchronyState.DAT_PlayerGroupArray,
                sizeof(DAT_GameSynchronyState.savedPlayerGroupArray));
            DAT_00df4240 = 0;
            DAT_00df4298 = 0;
        }

    }
}
}
