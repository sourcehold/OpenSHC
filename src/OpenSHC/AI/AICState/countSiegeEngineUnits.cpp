#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFE10
    // FUNCTION: STRONGHOLDCRUSADER 0x004CFBC0
    int AICState::countSiegeEngineUnits(int playerID)
    {
        int count = 0;
        for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE)
                continue;
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].unknownSiegeTentRelated02 != 3)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType == 21)
                continue;

            // One arm per engine type: the arms are still separate blocks when registers are given out, which
            // puts the unit pointer behind the unit type (edx / ecx); the late merge leaves one increment
            if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                count++;
            } else if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                count++;
            } else if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_TOWER) {
                count++;
            } else if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM) {
                count++;
            } else if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA) {
                count++;
            }
        }
        return count;
    }

}
}
