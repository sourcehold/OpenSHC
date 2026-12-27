#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00531060
    // FUNCTION: STRONGHOLDCRUSADER 0x00530C40
    BOOLEnum Units::ConsiderHavingABreakNow(int unitID, int nextUnitState)
    {
        // read here and used twice below: read at its use, or with the productivity in a local, it loses the match
        int const owner = DAT_UnitsState.units[unitID].owner;
        if (DAT_UnitsState.units[unitID].destinationNeeded
            != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED) {
            return FALSE;
        }
        if (DAT_GameState.playerDataArray[owner].fearFactorProductivity < 100
            && DAT_UnitsState.units[unitID].av > 100) {
            DAT_UnitsState.units[unitID].target = (100 - DAT_GameState.playerDataArray[owner].fearFactorProductivity)
                * DAT_UnitsState.units[unitID].av / 100;
            if (DAT_UnitsState.units[unitID].banked >= DAT_UnitsState.units[unitID].target) {
                DAT_UnitsState.units[unitID].banked -= DAT_UnitsState.units[unitID].target;
                return FALSE;
            }
            DAT_UnitsState.units[unitID].cachedState.generic = nextUnitState;
            DAT_UnitsState.units[unitID].idle = DAT_UnitsState.units[unitID].banked;
            DAT_UnitsState.units[unitID].isResting = 0;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_TAKING_A_BREAK;
            return TRUE;
        }
        return FALSE;
    }

}
}
