#include "../AICState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004CD070
    BOOLEnum AICState::checkTribeActivityPercentages(int tribeID, BOOLEnum ignoreShooting, BOOLEnum includeMoving)
    {
        if (includeMoving && DAT_TribesState.tribes[tribeID].percentageMovingUnk > 10) {
            return TRUE;
        }
        if (DAT_TribesState.tribes[tribeID].percentageShootingUnk > 10 && ignoreShooting != TRUE) {
            return TRUE;
        }
        return DAT_TribesState.tribes[tribeID].percentageAttackingUnk > 10;
    }

}
}
