#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418970
    // FUNCTION: STRONGHOLDCRUSADER 0x004188C0
    void Buildings::UpdatePlacedSiegeTower()
    {
        int const unitID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitRefID;
        if (unitID == 0
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitRefUID != DAT_UnitsState.units[unitID].uid) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].logicalState = OpenSHC::Map::Buildings::BLS_REMOVE;
        }
    }

}
}
