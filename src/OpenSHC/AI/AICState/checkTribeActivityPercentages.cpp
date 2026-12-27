#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD2C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD070
    BOOLEnum AICState::checkTribeActivityPercentages(int tribeID, BOOLEnum ignoreShooting, BOOLEnum includeMoving)
    {
        if (includeMoving && DAT_TribesState.tribes[tribeID].percentageMoving > ATAP_BUSY_ABOVE) {
            return TRUE;
        }
        if (DAT_TribesState.tribes[tribeID].percentageShooting > ATAP_BUSY_ABOVE && ignoreShooting != TRUE) {
            return TRUE;
        }
        return DAT_TribesState.tribes[tribeID].percentageMeleeAttacking > ATAP_BUSY_ABOVE;
    }

}
}
