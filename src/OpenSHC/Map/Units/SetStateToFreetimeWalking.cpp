#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00531110
    // FUNCTION: STRONGHOLDCRUSADER 0x00530CF0
    BOOLEnum Units::SetStateToFreetimeWalking(int unitID, int shouldFindNewGoodThing, int substateCount)
    {
        if (DAT_UnitsState.units[unitID].isResting != 1) {
            return FALSE;
        }
        DAT_UnitsState.units[unitID].idle += 1;
        if (!shouldFindNewGoodThing) {
            return FALSE;
        }
        DAT_UnitsState.units[unitID].substate += 1;
        DAT_UnitsState.units[unitID].animationCycleNumber = 0;
        if (DAT_UnitsState.units[unitID].substate >= substateCount) {
            DAT_UnitsState.units[unitID].substate = 0;
        }
        // resting
        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_TAKING_A_BREAK;
        return TRUE;
    }

}
}
