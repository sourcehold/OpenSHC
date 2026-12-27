#include "../AICState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3D10
    // FUNCTION: STRONGHOLDCRUSADER 0x004D3960
    void AICState::makeOutpostTribesAttack()
    {
        for (int i = 0; i < 1000; i++) {
            int const tribeID = this->tribeIDArray[i];
            if (tribeID == 0)
                continue;
            if (DAT_TribesState.tribes[tribeID].uid != this->tribeUIDArray[i])
                continue;

            this->decideOnTribeAttackLocation(tribeID);
        }
    }
}
}
