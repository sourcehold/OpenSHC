#include "../Units.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00549F50
    // FUNCTION: STRONGHOLDCRUSADER 0x00549B30
    BOOLEnum Units::SetRestingForUnit(int unitID)
    {
        DAT_UnitsState.units[unitID].idle += 1;
        BOOLEnum restedEnough = FALSE;
        if (DAT_UnitsState.units[unitID].idle > DAT_UnitsState.units[unitID].target) {
            restedEnough = TRUE;
        }
        if (DAT_UnitsState.units[unitID].destinationNeeded
            != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
            DAT_UnitsState.units[unitID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            int const buildingID
                = DAT_BuildingsState.pickARandomPositiveFearFactorBuilding(DAT_UnitsState.units[unitID].owner);
            if (buildingID != 0) {
                DAT_UnitsState.setDestinationForUnit(unitID, DAT_BuildingsState.buildings[buildingID].buildingEntryX,
                    DAT_BuildingsState.buildings[buildingID].buildingEntryY, 0);
            } else {
                // No positive fear factor building available, resume normal state
                DAT_UnitsState.units[unitID].state.generic = DAT_UnitsState.units[unitID].cachedState.generic;
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
            }
        }
        if (DAT_UnitsState.hasUnitReachedDestination(unitID)) {
            if (restedEnough) {
                // idle against target again, as the original tests it twice
                if (DAT_UnitsState.units[unitID].idle > DAT_UnitsState.units[unitID].target) {
                    DAT_UnitsState.units[unitID].banked
                        = DAT_UnitsState.units[unitID].idle - DAT_UnitsState.units[unitID].target;
                }
                DAT_UnitsState.units[unitID].isResting = 0;
                DAT_UnitsState.units[unitID].state.generic = DAT_UnitsState.units[unitID].cachedState.generic;
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                return TRUE;
            }
            if (DAT_UnitsState.units[unitID].unitTypeSpecificRestingState > 0
                && DAT_UnitsState.units[unitID].isResting == 0) {
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].state.generic = DAT_UnitsState.units[unitID].unitTypeSpecificRestingState;
                DAT_UnitsState.units[unitID].isResting = 1;
                return FALSE;
            }
            DAT_UnitsState.units[unitID].destinationNeeded = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.units[unitID].isResting = 0;
        }
        return TRUE;
    }

}
}
