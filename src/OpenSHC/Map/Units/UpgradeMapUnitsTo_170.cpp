#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053BC20
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B800
    void Units::UpgradeMapUnitsTo_170()
    {
        for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
            if (DAT_UnitsState.units[unitID].unitType == Units::UT_S_CATAPULT
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_TREBUCHET
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_MANGONEL
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_TOWER
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_BATTERINGRAM
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_SHIELD
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_BALLISTA
                || DAT_UnitsState.units[unitID].unitType == Units::UT_S_FBALLISTA) {
                for (int i = 0; i < DAT_UnitsState.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                    ++i) {
                    int crewID = DAT_UnitsState.units[unitID].manningEngineerRef[i];
                    if (DAT_UnitsState.units[crewID].uid == DAT_UnitsState.units[unitID].manningEngineerUIDRef[i]
                        && DAT_UnitsState.units[crewID].state.engineer == Units::States::USEN_BUILDING_SIEGE_ENGINE) {
                        DAT_UnitsState.units[crewID].state.engineer = Units::States::USEN_CREWING_SIEGE_ENGINE;
                    }
                }
            }
        }
    }

}
}
