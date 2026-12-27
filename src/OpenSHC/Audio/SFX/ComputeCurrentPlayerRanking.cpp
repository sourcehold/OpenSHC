#include "../SFX.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044C630
        // FUNCTION: STRONGHOLDCRUSADER 0x0044C400
        int ComputeCurrentPlayerRanking()
        {
            return SFX::ComputePlayerRanking(DAT_GameSynchronyState.currentPlayerSlotID);
        }

    }
}
}
