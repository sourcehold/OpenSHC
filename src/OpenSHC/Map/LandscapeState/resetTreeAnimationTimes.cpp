#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_00ed31a0.hpp"
#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2470
    // FUNCTION: STRONGHOLDCRUSADER 0x004F20E0
    void LandscapeState::resetTreeAnimationTimes()
    {
        DAT_00ed31a0 = timeGetTime();
        for (DAT_CurrentTreeID = 1; DAT_CurrentTreeID < countof(this->trees); DAT_CurrentTreeID++) {
            OpenSHC::Map::Trees::TreeStateEnumShort const state = this->trees[DAT_CurrentTreeID].state;
            if (state != OpenSHC::Map::Trees::TSE_UNUSED && state != OpenSHC::Map::Trees::TSE_TO_BE_REMOVED) {
                this->trees[DAT_CurrentTreeID].lastAnimationAdvanceTime = DAT_00ed31a0;
            }
        }
    }

}
}
