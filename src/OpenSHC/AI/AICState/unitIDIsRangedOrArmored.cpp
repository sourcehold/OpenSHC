#include "../AICState.func.hpp"

#include "OpenSHC/Game/Skirmish/SkirmishDefinedData.hpp"

#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Game::Skirmish::SkirmishDefinedData;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCB20
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC8D0
    BOOLEnum AICState::unitIDIsRangedOrArmored(int unitID)
    {
        int const unitType = DAT_UnitsState.units[unitID].unitType;

        for (int i = 0; i < 7; i++) {
            if (DAT_SkirmishDefinedData.RangedAndArmoredUnits[i] == unitType) {
                return TRUE;
            }
        }

        return FALSE;
    }
}
}
